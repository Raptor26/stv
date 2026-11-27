/// @file status_led.hpp
/// @author Mickle Isaev (mrraptor26@gmail.com)
///
/// SPDX-License-Identifier: MIT.
/// See LICENSE file in the project root for full license information.
///
/// NAME
///     stv::status_led
///
/// SYNOPSIS
///     status_led<TSetup>
///     status_led_setup<TRuntime, TMutexOrPtr>
///     status_led_state
///     led_api
///     led_default_api
///
/// DESCRIPTION
///     status_led управляет одним светодиодом состояния устройства через
///     абстракцию led_api. Реализует конечный автомат индикации с
///     поддержкой следующих состояний:
///     - enabled:  светодиод включен постоянно;
///     - disabled: светодиод выключен постоянно;
///     - normal:   мигает с периодом 1000 мс (скважность 50 %);
///     - error:    мигает с периодом 100 мс (скважность 50 %);
///     - blinker:  одиночная вспышка 50 мс каждые 950 мс (паттерн
///                 проблескового маячка гражданской авиации).
///
///     Мигание реализовано парой deadline-таймеров (duty/period) на
///     монотонном счетчике stv::runtime: таймер duty задает время
///     включенного состояния, таймер period — полный период цикла.
///
///     Переключение состояний выполняется через set_state(). Метод run()
///     должен вызываться периодически (обычно 50-100 мс) из главного цикла
///     или callback-таймера для обновления состояния светодиода.
///
/// CONSTRUCTOR
///     status_led(const status_led_setup &setup)
///         Конструирует контроллер. При nullptr указателе на светодиод
///         используется внутренняя заглушка led_default_api. Корректно
///         инициализированный экземпляр сразу входит в состояние normal.
///
/// OPERATOR
///     explicit operator bool() const
///         Возвращает true, если передан реальный светодиод (не заглушка)
///         и оба deadline-таймера валидны (runtime ненулевой).
///
/// METHODS
///     void set_state(status_led_state state)
///         Переключает режим индикации. Повторная установка того же
///         состояния — no-op без сброса фазы мигания. Значение вне
///         допустимого диапазона игнорируется (assert в отладочной сборке).
///
///     [[nodiscard]] auto get_state() const -> status_led_state
///         Возвращает текущий режим индикации.
///
///     void run()
///         Обновляет состояние светодиода в соответствии с текущим
///         режимом. Должен вызываться периодически.
///
/// EXAMPLE
///     ```cpp
///     #include <stv/runtime.hpp>
///     #include <stv/status_led.hpp>
///
///     // Собственная реализация управления светодиодом.
///     // Время жизни экземпляра должно превышать время жизни
///     // status_led.
///     class my_led : public stv::led_api {
///       public:
///         void enable() const override  { /* Включить GPIO */ }
///         void disable() const override { /* Выключить GPIO */ }
///         void toggle() const override  { /* Инвертировать GPIO */ }
///     };
///
///     int main() {
///         using runtime_type = stv::runtime<
///             stv::runtime_setup<stv::runtime_counter_type>>;
///
///         my_led led;
///         runtime_type runtime{
///             stv::runtime_setup<stv::runtime_counter_type>{
///                 .increment_period = stv::runtime_counter_type{1ms}}};
///
///         stv::status_led_setup<runtime_type> setup;
///         setup.led     = &led;
///         setup.runtime = &runtime;
///
///         stv::status_led blinker{setup};
///         assert(blinker);
///
///         blinker.set_state(stv::status_led_state::normal);
///
///         while (true) {
///             // Достаточно вызывать с периодом 50-100 мс.
///             blinker.run();
///         }
///
///         return 0;
///     }
///     ```
///
///     См. test_status_led.cpp для автоматизированных тестов.
///
/// NOTES
///     По умолчанию реализация не является потокобезопасной. Для защиты
///     конкурентного доступа можно передать тип мьютекса вторым шаблонным
///     параметром status_led_setup (встроенная синхронизация), либо указатель
///     на мьютекс — тогда используется внешняя синхронизация. Операции
///     чтения/изменения состояния (set_state()/get_state()) и перезапуск
///     цикла мигания защищены блокировкой stv::lock_guard. Мьютекс должен
///     допускать вложенный захват (stv::critical, std::recursive_mutex),
///     если тот же мьютекс используется и для синхронизации runtime: чтение
///     счетчика времени выполняется из методов status_led. Deadline-таймеры
///     внутри класса создаются без собственной синхронизации.
///
/// SEE ALSO
///     stv::deadline_timer, stv::runtime, karavan::tablet_blinker

#ifndef STATUS_LED_HPP
#define STATUS_LED_HPP

#include "stv/deadline_timer.hpp"
#include "stv/mutex_guard.hpp"
#include "stv/runtime.hpp"
#include "stv/utils.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <chrono>
#include <concepts>
#include <functional>
#include <type_traits>
#include <variant>

namespace stv {

/// @brief Абстрактный интерфейс низкоуровневого управления светодиодом
/// (включение, выключение, переключение).
class led_api: public stv::non_movable_non_copyable
{
  public:
    virtual ~led_api() = default;

    virtual void enable() const  = 0;
    virtual void disable() const = 0;
    virtual void toggle() const  = 0;

  protected:
    led_api() = default;
};

/// @brief Реализация заглушки (Null Object) для led_api.
/// @details
/// Используется, когда пользователь не предоставил реальный указатель на
/// интерфейс светодиода. Все методы — no-op, что позволяет избежать
/// проверок на nullptr внутри status_led.
class led_default_api final: public led_api
{
  public:
    void enable() const override {}

    void disable() const override {}

    void toggle() const override {}
};

/// @brief Режимы световой индикации светодиода состояния.
enum class status_led_state {
    /// @brief Светодиод включен постоянно.
    enabled,

    /// @brief Светодиод выключен постоянно.
    disabled,

    /// @brief Мигание с периодом 1000 мс (скважность 50 %): нормальный
    /// режим работы устройства.
    normal,

    /// @brief Мигание с периодом 100 мс (скважность 50 %): индикация
    /// ошибки.
    error,

    /// @brief Одиночная вспышка 50 мс каждые 950 мс: паттерн
    /// проблескового маячка гражданской авиации.
    blinker,

    /// @brief Поле-граница, должно быть последним в перечислении.
    /// @details
    /// Используется для проверки допустимости значения в set_state() и для
    /// определения размера таблицы обработчиков состояний внутри
    /// status_led.
    max,
};

/// @brief Структура инициализации для конструктора класса status_led.
/// @tparam TRuntime Тип runtime, предоставляющий монотонный счетчик времени.
/// @tparam TMutexOrPtr Тип мьютекса для синхронизации. По умолчанию
/// stv::empty_mutex (без синхронизации).
/// @details
/// Содержит указатели на внешние зависимости: интерфейс светодиода и
/// runtime. Если передан указатель на мьютекс, используется внешняя
/// синхронизация; иначе мьютекс встроенный или отсутствует.
template<typename TRuntime, typename TMutexOrPtr = stv::empty_mutex>
class status_led_setup
{
    // Определяем базовый тип мьютекса.
    using mutex_base_type = std::remove_pointer_t<TMutexOrPtr>;

    // Если передан указатель на мьютекс, то считаем что пользователь хочет
    // использовать внешний мьютекс.
    static constexpr bool is_external_mutex = std::is_pointer_v<TMutexOrPtr>;

    // Тип для хранения мьютекса. Либо указатель на мьютекс, либо пустой тип.
    using mutex_condition_type =
        std::conditional_t<is_external_mutex, mutex_base_type *,
                           std::monostate>;

  public:
    using runtime_type = TRuntime;
    using value_type   = runtime_type::value_type;
    using counter_type = value_type;
    using mutex_type   = TMutexOrPtr;

    static_assert(std::unsigned_integral<typename value_type::rep>,
                  "TRuntime must be std::chrono::duration with unsigned rep");

    /// @brief Указатель на интерфейс светодиода. Если nullptr — используется
    /// внутренняя заглушка, а operator bool() возвращает false.
    led_api *led{nullptr};

    /// @brief Указатель на runtime с монотонным счетчиком времени.
    runtime_type *runtime{nullptr};

    /// @brief Указатель на внешний мьютекс или std::monostate.
    mutex_condition_type mutex{};
};

/// @brief Контроллер светодиода состояния устройства.
/// @tparam TSetup Тип конфигурации, обычно status_led_setup<TRuntime,
/// TMutex>.
/// @details
/// Управляет одним светодиодом через абстракцию led_api. Реализует конечный
/// автомат индикации, где каждому состоянию status_led_state соответствует
/// свой паттерн мигания.
///
/// Для корректной работы необходимо периодически вызывать метод run() из
/// главного цикла или callback-таймера (типичный период 50-100 мс).
///
/// Поддерживает многопоточную среду: при использовании мьютекса публичные
/// методы защищены блокировкой stv::lock_guard.
template<typename TSetup>
class status_led: public stv::non_movable_non_copyable
{
    using setup_type   = TSetup;
    using runtime_type = typename setup_type::runtime_type;
    using counter_type = typename setup_type::counter_type;
    using mutex_type   = typename setup_type::mutex_type;

    /// @brief Тип указателя на метод-обработчик состояния индикации.
    using state_handler_t = void (status_led::*)();

    /// @brief Количество состояний индикации.
    static constexpr std::size_t k_states_count =
        static_cast<std::size_t>(status_led_state::max);

    /// @brief Пара обработчиков одного состояния индикации.
    struct state_dispatch_entry {
        /// @brief Обработчик входа в состояние: настраивает таймеры и
        /// начальное состояние светодиода.
        state_handler_t set_state;

        /// @brief Обработчик периодического обновления состояния.
        state_handler_t run_state;
    };

    /// @brief Таблица диспетчеризации состояний индикации с маркерами
    /// заполнения.
    /// @details Маркеры позволяют проверить при компиляции, что для каждого
    /// состояния заданы обе функции-обработчика: значение указателя-на-метод
    /// нельзя прочитать в константном выражении (не поддерживается GCC),
    /// поэтому вместо сравнения указателей с nullptr проверяются маркеры
    /// (см. static_assert после k_dispatch).
    struct state_dispatch_table {
        /// @brief Пары обработчиков (вход в состояние и обновление),
        /// индексированные по значению status_led_state.
        std::array<state_dispatch_entry, k_states_count> entries;

        /// @brief Маркер заполнения элемента: true — обработчики заданы.
        std::array<bool, k_states_count> is_entry_assigned;
    };

    /// @brief Объект-заглушка интерфейса светодиода по умолчанию.
    inline static led_default_api led_default{};

    led_api                      &led_;

    /// @brief Содержит true, если при вызове конструктора был передан
    /// ненулевой указатель на интерфейс светодиода.
    const bool is_led_valid_;

    // #########################################################################
    // Таймеры
    // #########################################################################

    using deadline_setup = stv::deadline_timer_setup<runtime_type>;

    /// @brief Таймер скважности: время включенного состояния светодиода.
    stv::deadline_timer<deadline_setup> duty_;

    /// @brief Таймер полного периода мигания.
    stv::deadline_timer<deadline_setup> period_;

    /// @brief Значение скважности, используемое текущим мигающим
    /// состоянием.
    counter_type current_duty_{normal_duty};

    /// @brief Значение полного периода, используемое текущим мигающим
    /// состоянием.
    counter_type current_period_{normal_period};
    // -------------------------------------------------------------------------

    status_led_state state_{status_led_state::disabled};

    /// @brief Используется для обеспечения атомарности обновления данных в
    /// многопоточном приложении.
    mutable mutex_type mutex_;

    // NOLINTBEGIN(*-magic-numbers)

    /// @brief Скважность и период состояния normal.
    static constexpr counter_type normal_duty{std::chrono::milliseconds{500}};
    static constexpr counter_type normal_period{std::chrono::seconds{1}};

    /// @brief Скважность и период состояния error.
    static constexpr counter_type error_duty{std::chrono::milliseconds{50}};
    static constexpr counter_type error_period{std::chrono::milliseconds{100}};

    /// @brief Скважность (вспышка) и период состояния blinker.
    static constexpr counter_type blinker_duty{std::chrono::milliseconds{50}};
    static constexpr counter_type blinker_period{
        std::chrono::milliseconds{950},
    };

    // NOLINTEND(*-magic-numbers)

    auto get_mutex_ref() const -> std::remove_pointer_t<mutex_type> &
    {
        if constexpr(std::is_pointer_v<decltype(mutex_)>)
        {
            assert(mutex_);
            return *mutex_;
        }
        else
        {
            return mutex_;
        }
    }

    /// @brief Статическое состояние: светодиод включен, таймеры остановлены.
    void enabled_state() {}

    /// @brief Вход в состояние enabled.
    void set_enabled_state()
    {
        duty_.stop();
        period_.stop();

        led_.enable();
    }

    // -------------------------------------------------------------------------

    /// @brief Статическое состояние: светодиод выключен, таймеры
    /// остановлены.
    void disabled_state() {}

    /// @brief Вход в состояние disabled.
    void set_disabled_state()
    {
        duty_.stop();
        period_.stop();

        led_.disable();
    }

    // -------------------------------------------------------------------------

    /// @brief Обновление мигающего состояния по паре таймеров duty/period.
    /// @details
    /// По истечении полного периода цикл перезапускается: светодиод
    /// включается, оба таймера запускаются заново. По истечении только
    /// скважности светодиод гасится. Между истечением duty и period
    /// disable() вызывается на каждом run(); повторные записи в GPIO
    /// безвредны (аналогично arming_delay_state() в karavan::tablet_blinker).
    void blink_state()
    {
        if(duty_.is_elapsed() && period_.is_elapsed())
        {
            const auto lock = stv::lock_guard{get_mutex_ref()};
            duty_.set_delay(current_duty_);
            period_.set_delay(current_period_);
            led_.enable();
        }
        else if(duty_.is_elapsed() && !period_.is_elapsed())
        {
            led_.disable();
        }
    }

    /// @brief Вход в мигающее состояние с заданной скважностью и периодом.
    /// @details Зажигает светодиод и запускает оба таймера: светодиод горит
    /// от входа в состояние до истечения duty.
    // NOLINTBEGIN(bugprone-easily-swappable-parameters)
    void start_blink_state(
        const counter_type &duty, const counter_type &period)
    // NOLINTEND(bugprone-easily-swappable-parameters)
    {
        current_duty_   = duty;
        current_period_ = period;

        assert(duty_.can_set_delay(duty));
        assert(period_.can_set_delay(period));
        duty_.set_delay(duty);
        period_.set_delay(period);

        led_.enable();
    }

    /// @brief Вход в состояние normal.
    void set_normal_state() { start_blink_state(normal_duty, normal_period); }

    /// @brief Вход в состояние error.
    void set_error_state() { start_blink_state(error_duty, error_period); }

    /// @brief Вход в состояние blinker.
    void set_blinker_state()
    { start_blink_state(blinker_duty, blinker_period); }

    /// @brief Формирует таблицу диспетчеризации состояний индикации.
    /// @details Индексация выполняется по значению перечисления
    /// status_led_state (а не по порядку следования элементов).
    /// @note Определён после объявления всех обработчиков состояний.
    [[nodiscard]] static consteval auto make_state_dispatch()
        -> state_dispatch_table
    {
        using enum status_led_state;

        // Таблица собирается через constexpr-локаль, чтобы static_assert
        // проверки полноты можно было разместить рядом с её заполнением.
        constexpr auto dispatch = [] {
            state_dispatch_table table{};

            // Присваивание обработчиков через лямбду: маркер заполнения
            // устанавливается тем же вызовом, что и запись обработчиков,
            // поэтому список состояний остаётся единственным.
            const auto assign_entry = [&table](status_led_state     state,
                                               state_dispatch_entry entry) {
                const auto idx        = static_cast<std::size_t>(state);
                table.entries.at(idx) = entry;
                table.is_entry_assigned.at(idx) = true;
            };

            assign_entry(enabled,
                         {
                             .set_state = &status_led::set_enabled_state,
                             .run_state = &status_led::enabled_state,
                         });
            assign_entry(disabled,
                         {
                             .set_state = &status_led::set_disabled_state,
                             .run_state = &status_led::disabled_state,
                         });
            assign_entry(normal, {
                                     .set_state = &status_led::set_normal_state,
                                     .run_state = &status_led::blink_state,
                                 });
            assign_entry(error, {
                                    .set_state = &status_led::set_error_state,
                                    .run_state = &status_led::blink_state,
                                });
            assign_entry(blinker,
                         {
                             .set_state = &status_led::set_blinker_state,
                             .run_state = &status_led::blink_state,
                         });

            return table;
        }();

        // Компиляционная проверка полноты таблицы диспетчеризации.
        // Гарантирует, что для каждого состояния status_led_state заданы обе
        // функции-обработчика (вход в состояние и обновление): пропущенное
        // состояние оставило бы в таблице nullptr, и std::invoke() в
        // set_state()/run() привёл бы к неопределённому поведению. Проверка
        // выполняется через маркеры, т.к. значение указателя-на-метод нельзя
        // прочитать в константном выражении (не поддерживается GCC).
        static_assert(
            std::ranges::all_of(dispatch.is_entry_assigned, std::identity{}),
            "The state dispatch table contains a state "
            "without a handler");

        // Компиляционная проверка соответствия размера таблицы диспетчеризации
        // количеству состояний: индексация выполняется по значению
        // status_led_state, поэтому таблица должна содержать ровно по одному
        // элементу на каждое состояние.
        static_assert(dispatch.entries.size()
                          == dispatch.is_entry_assigned.size(),
                      "The state dispatch table size "
                      "does not match the number of states");

        return dispatch;
    }

    /// @brief Таблица диспетчеризации состояний индикации с маркерами
    /// заполнения.
    static constexpr auto k_dispatch = make_state_dispatch();

    /// @brief Таблица диспетчеризации состояний индикации.
    /// @details Содержит пару обработчиков (вход в состояние и периодическое
    /// обновление) для каждого значения status_led_state.
    static constexpr const auto &k_state_dispatch = k_dispatch.entries;

    // -------------------------------------------------------------------------

  public:
    /// @brief Конструирует экземпляр контроллера индикации.
    /// @param[in] setup Структура инициализации с указателями на зависимости.
    /// @details
    /// Если указатель на светодиод равен nullptr, используется внутренняя
    /// заглушка led_default_api. Корректно инициализированный экземпляр
    /// (operator bool() == true) сразу входит в состояние normal.
    ///
    /// @code
    /// stv::status_led_setup<runtime_type> setup;
    /// setup.led     = &led_impl;
    /// setup.runtime = &runtime;
    ///
    /// stv::status_led blinker{setup};
    /// assert(blinker);
    /// @endcode
    explicit status_led(
        const setup_type &setup):
        led_{(setup.led != nullptr) ? *setup.led : led_default},
        is_led_valid_{setup.led != nullptr},
        duty_{
            deadline_setup{
                .runtime                   = setup.runtime,
                .is_elapsed_if_not_started = true,
            },
        },
        period_{
            deadline_setup{
                .runtime                   = setup.runtime,
                .is_elapsed_if_not_started = true,
            },
        }
    {
        if constexpr(std::is_pointer_v<decltype(mutex_)>)
        {
            mutex_ = setup.mutex;
        }

        if(*this)
        {
            set_state(status_led_state::normal);
        }
    }

    /// @brief Проверяет корректность инициализации экземпляра.
    /// @return true если передан реальный светодиод (не заглушка) и оба
    /// таймера валидны (runtime ненулевой).
    ///
    /// @code
    /// stv::status_led blinker{setup};
    /// if (blinker) {
    ///     // Экземпляр готов к работе
    /// }
    /// @endcode
    explicit operator bool() const
    {
        return stv::all_true(is_led_valid_, static_cast<bool>(duty_),
                             static_cast<bool>(period_));
    }

    /// @brief Возвращает текущий режим индикации.
    /// @return Текущее состояние из перечисления status_led_state.
    /// @note При использовании мьютекса операция защищена блокировкой.
    [[nodiscard]] auto get_state() const -> status_led_state
    {
        const auto lock = stv::lock_guard{get_mutex_ref()};
        return state_;
    }

    /// @brief Переключает режим световой индикации.
    /// @param[in] new_state Новый режим индикации.
    /// @details
    /// При смене состояния выполняется соответствующий обработчик входа,
    /// который настраивает таймеры и начальное состояние светодиода.
    /// Повторная установка того же состояния — no-op без сброса фазы
    /// мигания. Если передано значение вне допустимого диапазона
    /// (status_led_state::max или больше), состояние не изменяется.
    ///
    /// @code
    /// blinker.set_state(stv::status_led_state::error);
    /// blinker.set_state(stv::status_led_state::blinker);
    /// @endcode
    void set_state(
        status_led_state new_state)
    {
        if(new_state == get_state())
        {
            return;
        }

        const auto idx = static_cast<std::size_t>(new_state);
        if(idx >= k_states_count)
        {
            // Значение вне допустимого диапазона: состояние не меняем.
            assert(idx < k_states_count);
            return;
        }

        const auto lock = stv::lock_guard{get_mutex_ref()};
        state_          = new_state;

        // Вызов обработчика входа в состояние, который соответствует
        // установленному состоянию.
        std::invoke(k_state_dispatch.at(idx).set_state, *this);
    }

    /// @brief Обновляет состояние светодиода в соответствии с текущим
    /// режимом.
    /// @details
    /// Должен вызываться периодически из главного цикла или callback-таймера
    /// (типичный период 50-100 мс). Внутри метода выполняется dispatch по
    /// таблице обработчиков состояний.
    ///
    /// @code
    /// // run() вызывается автоматически таймером каждые 50 мс.
    /// blinker.run();
    /// @endcode
    void run()
    {
        const auto idx = static_cast<std::size_t>(state_);

        // Значение состояния задается через set_state() внутри которого уже
        // присутствует проверка значения индекса на допустимый диапазон.
        assert(idx < k_state_dispatch.size());

        // Вызов обработчика обновления состояния, который соответствует
        // установленному состоянию.
        std::invoke(k_state_dispatch.at(idx).run_state, *this);
    }
};

} // namespace stv

#endif /* STATUS_LED_HPP */
