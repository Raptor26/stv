/// @file test_status_led.cpp
/// @author Mickle Isaev (mrraptor26@gmail.com)
///
/// SPDX-License-Identifier: MIT.
/// See LICENSE file in the project root for full license information.

#include <catch2/catch_test_macros.hpp>
#include <chrono>
#include <cstdint>
#include <mutex>

#include "stv/runtime.hpp"
#include "stv/status_led.hpp"

// NOLINTBEGIN(*-magic-numbers)

namespace {

using runtime_setup_type = stv::runtime_setup<stv::runtime_counter_type>;
using runtime_type       = stv::runtime<runtime_setup_type>;
using setup_type         = stv::status_led_setup<runtime_type>;
using status_led_type    = stv::status_led<setup_type>;

/// @brief Имитация светодиода со счетчиками вызовов методов.
class fake_led final: public stv::led_api
{
  public:
    mutable std::uint32_t enable_cnt{0U};
    mutable std::uint32_t disable_cnt{0U};
    mutable std::uint32_t toggle_cnt{0U};

    void                  enable() const override { ++enable_cnt; }

    void                  disable() const override { ++disable_cnt; }

    void                  toggle() const override { ++toggle_cnt; }
};

/// @brief Продвигает системное время на указанное количество миллисекунд.
void advance_ms(
    runtime_type &runtime, const std::uint32_t milliseconds)
{
    for(std::uint32_t i = 0U; i < milliseconds; ++i)
    {
        runtime.inc();
    }
}

auto make_runtime() -> runtime_type
{
    return runtime_type{runtime_setup_type{
        .increment_period =
            stv::runtime_counter_type{std::chrono::milliseconds{1}},
    }};
}

} // namespace

TEST_CASE(
    "status_led initialization", "[stv]")
{
    fake_led     led;
    runtime_type runtime{make_runtime()};

    SECTION("Default setup is invalid")
    {
        const status_led_type blinker{setup_type{}};
        REQUIRE_FALSE(blinker);
    }

    SECTION("Without runtime is invalid")
    {
        const status_led_type blinker{setup_type{.led = &led}};
        REQUIRE_FALSE(blinker);
    }

    SECTION("Without led is invalid")
    {
        const status_led_type blinker{setup_type{.runtime = &runtime}};
        REQUIRE_FALSE(blinker);
    }

    SECTION("Valid setup starts in normal state")
    {
        const status_led_type blinker{
            setup_type{.led = &led, .runtime = &runtime}};
        REQUIRE(blinker);
        REQUIRE(blinker.get_state() == stv::status_led_state::normal);
        // Вход в состояние зажигает светодиод.
        REQUIRE(led.enable_cnt == 1U);
        REQUIRE(led.disable_cnt == 0U);
        REQUIRE(led.toggle_cnt == 0U);
    }
}

TEST_CASE(
    "status_led invalid instance does not crash", "[stv]")
{
    const fake_led led;
    runtime_type   runtime{make_runtime()};

    // LED не передан: используется внутренняя заглушка, экземпляр невалиден.
    status_led_type blinker{setup_type{.runtime = &runtime}};
    REQUIRE_FALSE(blinker);

    blinker.run();
    blinker.set_state(stv::status_led_state::error);
    REQUIRE(blinker.get_state() == stv::status_led_state::error);
    advance_ms(runtime, 50U);
    blinker.run();

    // Реальный светодиод заглушкой не затрагивается.
    REQUIRE(led.enable_cnt == 0U);
    REQUIRE(led.disable_cnt == 0U);
}

TEST_CASE(
    "status_led normal mode", "[stv]")
{
    fake_led        led;
    runtime_type    runtime{make_runtime()};
    status_led_type blinker{setup_type{.led = &led, .runtime = &runtime}};
    REQUIRE(blinker);

    // До истечения duty (500 мс) ничего не происходит.
    advance_ms(runtime, 499U);
    blinker.run();
    REQUIRE(led.disable_cnt == 0U);

    // Duty истек: светодиод выключен.
    advance_ms(runtime, 1U);
    blinker.run();
    REQUIRE(led.disable_cnt == 1U);

    // Period (1000 мс) истек: светодиод включен, цикл перезапущен.
    advance_ms(runtime, 500U);
    blinker.run();
    REQUIRE(led.enable_cnt == 2U);

    // Следующий цикл: duty снова гасит светодиод.
    advance_ms(runtime, 500U);
    blinker.run();
    REQUIRE(led.disable_cnt == 2U);

    REQUIRE(led.toggle_cnt == 0U);
    REQUIRE(blinker.get_state() == stv::status_led_state::normal);
}

TEST_CASE(
    "status_led error mode", "[stv]")
{
    fake_led        led;
    runtime_type    runtime{make_runtime()};
    status_led_type blinker{setup_type{.led = &led, .runtime = &runtime}};
    REQUIRE(blinker);

    blinker.set_state(stv::status_led_state::error);
    REQUIRE(blinker.get_state() == stv::status_led_state::error);
    // Вход в состояние зажигает светодиод.
    REQUIRE(led.enable_cnt == 2U);

    // Duty error (50 мс) истек: светодиод выключен.
    advance_ms(runtime, 49U);
    blinker.run();
    REQUIRE(led.disable_cnt == 0U);
    advance_ms(runtime, 1U);
    blinker.run();
    REQUIRE(led.disable_cnt == 1U);

    // Period error (100 мс) истек: светодиод включен, цикл перезапущен.
    advance_ms(runtime, 50U);
    blinker.run();
    REQUIRE(led.enable_cnt == 3U);

    // Следующий цикл.
    advance_ms(runtime, 50U);
    blinker.run();
    REQUIRE(led.disable_cnt == 2U);

    REQUIRE(led.toggle_cnt == 0U);
}

TEST_CASE(
    "status_led blinker mode", "[stv]")
{
    fake_led        led;
    runtime_type    runtime{make_runtime()};
    status_led_type blinker{setup_type{.led = &led, .runtime = &runtime}};
    REQUIRE(blinker);

    blinker.set_state(stv::status_led_state::blinker);
    REQUIRE(blinker.get_state() == stv::status_led_state::blinker);
    // Вход в состояние зажигает светодиод (начало вспышки).
    REQUIRE(led.enable_cnt == 2U);

    // Вспышка blinker (50 мс) истекла: светодиод выключен.
    advance_ms(runtime, 50U);
    blinker.run();
    REQUIRE(led.disable_cnt == 1U);

    // Внутри длинной паузы повторный вызов disable идемпотентен.
    advance_ms(runtime, 899U);
    blinker.run();
    REQUIRE(led.disable_cnt == 2U);

    // Period blinker (950 мс) истек: новая вспышка.
    advance_ms(runtime, 1U);
    blinker.run();
    REQUIRE(led.enable_cnt == 3U);

    REQUIRE(led.toggle_cnt == 0U);
}

TEST_CASE(
    "status_led static states", "[stv]")
{
    fake_led        led;
    runtime_type    runtime{make_runtime()};
    status_led_type blinker{setup_type{.led = &led, .runtime = &runtime}};
    REQUIRE(blinker);

    blinker.set_state(stv::status_led_state::enabled);
    REQUIRE(blinker.get_state() == stv::status_led_state::enabled);
    REQUIRE(led.enable_cnt == 2U);

    // Таймеры остановлены: run() ничего не меняет.
    advance_ms(runtime, 5000U);
    blinker.run();
    blinker.run();
    blinker.run();
    REQUIRE(led.enable_cnt == 2U);
    REQUIRE(led.disable_cnt == 0U);

    blinker.set_state(stv::status_led_state::disabled);
    REQUIRE(blinker.get_state() == stv::status_led_state::disabled);
    REQUIRE(led.disable_cnt == 1U);

    advance_ms(runtime, 5000U);
    blinker.run();
    blinker.run();
    blinker.run();
    REQUIRE(led.enable_cnt == 2U);
    REQUIRE(led.disable_cnt == 1U);
}

TEST_CASE(
    "status_led set_state edge cases", "[stv]")
{
    fake_led        led;
    runtime_type    runtime{make_runtime()};
    status_led_type blinker{setup_type{.led = &led, .runtime = &runtime}};
    REQUIRE(blinker);

    // Повторная установка того же состояния: no-op без сброса фазы мигания.
    blinker.set_state(stv::status_led_state::normal);
    REQUIRE(led.enable_cnt == 1U);
    advance_ms(runtime, 500U);
    blinker.run();
    REQUIRE(led.disable_cnt == 1U);

    // Невалидное значение: состояние не меняется, мигание продолжается.
    // В отладочной сборке set_state() содержит assert на допустимость
    // значения, поэтому проверка no-op выполняется только с NDEBUG.
#ifdef NDEBUG
    blinker.set_state(
        static_cast<stv::status_led_state>(stv::status_led_state::max));
    REQUIRE(blinker.get_state() == stv::status_led_state::normal);
    advance_ms(runtime, 500U);
    blinker.run();
    REQUIRE(led.enable_cnt == 2U);
#endif
}

TEST_CASE(
    "status_led mutex variants", "[stv]")
{
    fake_led     led;
    runtime_type runtime{make_runtime()};

    SECTION("Embedded mutex")
    {
        using setup_with_mutex =
            stv::status_led_setup<runtime_type, std::recursive_mutex>;
        using blinker_with_mutex = stv::status_led<setup_with_mutex>;

        blinker_with_mutex blinker_led{
            setup_with_mutex{.led = &led, .runtime = &runtime}};
        REQUIRE(blinker_led);
        blinker_led.set_state(stv::status_led_state::error);
        advance_ms(runtime, 50U);
        blinker_led.run();
        REQUIRE(led.disable_cnt == 1U);
    }

    SECTION("External mutex pointer")
    {
        using setup_with_ext_mutex =
            stv::status_led_setup<runtime_type, std::recursive_mutex *>;
        using blinker_with_ext_mutex = stv::status_led<setup_with_ext_mutex>;

        // NOLINTNEXTLINE(misc-const-correctness)
        std::recursive_mutex   mutex;
        blinker_with_ext_mutex blinker_led{setup_with_ext_mutex{
            .led     = &led,
            .runtime = &runtime,
            .mutex   = &mutex,
        }};
        REQUIRE(blinker_led);
        blinker_led.set_state(stv::status_led_state::error);
        advance_ms(runtime, 50U);
        blinker_led.run();
        REQUIRE(led.disable_cnt == 1U);
    }
}

// NOLINTEND(*-magic-numbers)
