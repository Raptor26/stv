/// @file moving_average.hpp
/// @author Mickle Isaev (mrraptor26@gmail.com)
///
/// SPDX-License-Identifier: MIT.
/// See LICENSE file in the project root for full license information.

///
/// NAME
///     moving_average
///
/// DESCRIPTION
///     moving_average provides a simple moving average filter implementation
///     for signal processing. The library includes configurable window sizes,
///     thread safety options, and runtime reconfiguration capabilities.
///
///     Main components:
///     - moving_average_setup: Configuration structure with window
///       width and mutex settings
///     - moving_average_base: Base template class implementing core filtering
///       logic with configurable buffer size
///     - container_size_wrapper: Storage wrapper that combines buffer array
///     with filter
///       implementation
///
///     The filter supports:
///     - Integer and floating-point value types
///     - Custom mutex types for thread safety
///     - External mutex references via mutex_ext_tag
///     - Runtime window width changes
///     - Batch processing of multiple samples
///
///     All implementations require proper buffer initialization. Concurrent
///     access must be synchronized when using non-thread-safe mutex types.
///
/// EXAMPLE
///     Basic usage example:
///     ```cpp
///     #include "moving_average.hpp"
///     #include <iostream>
///
///     int main() {
///         using namespace stv;
///
///         // Define setup parameters with window width of 5
///         using SetupParams = moving_average_setup<double>;
///         using FilterBase = moving_average_base<SetupParams>;
///
///         // Create filter with maximum buffer size of 20
///         moving_average<FilterBase, 20> filter{
///             SetupParams{.window_width = 5U}
///         };
///
///         // Test data with noise
///         double noisy_data[] = {1.0, 1.1, 0.9, 1.05, 0.95,
///                                1.02, 0.98, 1.01, 0.99, 1.0};
///
///         std::cout << "Original -> filt:\n";
///         for (double sample : noisy_data) {
///             double filtered = filter.filt(sample);
///             std::cout << sample << " -> " << filtered << "\n";
///         }
///
///         // Check if buffer is full (after 5 samples)
///         std::cout << "Buffer full: " << filter.full() << "\n";
///
///         return 0;
///     }
///     ```
///     Output will show smoothing effect after the buffer fills.
///
///     Thread-safe usage with custom mutex:
///     ```cpp
///     #include "moving_average.hpp"
///     #include <mutex>
///
///     // Use std::recursive_mutex for thread safety
///     using ThreadSafeSetup = moving_average_setup<float,
///         std::recursive_mutex>;
///     using ThreadSafeFilter = moving_average_base<ThreadSafeSetup>;
///
///     moving_average<ThreadSafeFilter, 10> thread_safe_filter{
///         ThreadSafeSetup{.window_width = 3U}
///     };
///     ```
///
///     External mutex usage:
///     ```cpp
///     struct CustomMutex {
///         void lock() { /* implementation */ }
///         void unlock() { /* implementation */ }
///     };
///
///     CustomMutex custom_mutex;
///     using ExtMutexSetup = moving_average_setup<float,
///         CustomMutex, mutex_ext_tag>;
///     using ExtFilter = moving_average_base<ExtMutexSetup>;
///
///     moving_average<ExtFilter, 15> ext_filter{
///         ExtMutexSetup{.window_width = 4U, .mutex = &custom_mutex}
///     };
///     ```
///
///     Array initialization with identical filters (e.g. for 3 axes):
///     ```cpp
///     #include "moving_average.hpp"
///     #include <array>
///
///     constexpr std::uint16_t moving_average_max_window_width{20U};
///     using moving_average_setup_type =
///         moving_average_setup<float>;
///     using moving_average_type =
///         moving_average<moving_average_base<moving_average_setup_type>,
///                        moving_average_max_window_width>;
///
///     // Each filter is created with the same setup parameters, including
///     // types with no default constructor.
///     std::array<moving_average_type, 3U> moving_average_ = [] {
///         const auto make_filter = [] {
///             return moving_average_type{moving_average_setup_type{
///                 .window_width = moving_average_max_window_width}};
///         };
///         return std::array{make_filter(), make_filter(), make_filter()};
///     }();
///     ```
///
///     See test cases in the test suite for comprehensive usage examples and
///     validation tests.

#ifndef STVF_MOVING_AVERAGE_HPP
#define STVF_MOVING_AVERAGE_HPP

#include "gsl/gsl"
#include "stv/concepts.hpp"
#include "stv/mutex_guard.hpp"
#include "stv/utils.hpp"
#include "stv/wrappers.hpp"
#include <algorithm>
#include <array>
#include <cassert>
#include <concepts>
#include <cstdint>
#include <variant>

namespace stv {

struct zero_window_width {
};

struct max_window_width_limit_error {
};

/// @brief Параметры фильтра скользящего среднего.
template<typename T, typename TMutexOrPtr = stv::empty_mutex>
class moving_average_setup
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
    using value_type = T;
    using mutex_type = TMutexOrPtr;

    static constexpr std::uint16_t default_window_width{1};

    /// @brief Ширина окна фильтра.
    ///
    /// @note Значение должно быть положительным и не превышать максимальную
    /// ширину окна.
    std::uint16_t window_width{default_window_width};

    /// @brief Если указан внешний мьютекс, то mutex будет указателем на тип
    /// TMutex, в противном случае тип будет пустым.
    mutex_condition_type mutex{};

    /// @brief Оператор сравнения на равенство.
    /// @param[in] other Другой объект параметров.
    /// @return true, если параметры равны, иначе false.
    auto operator==(
        const moving_average_setup &other) const -> bool
    { return (this->window_width == other.window_width); }

    /// @brief Оператор сравнения на неравенство.
    /// @param[in] other Другой объект параметров.
    /// @return true, если параметры не равны, иначе false.
    auto operator!=(
        const moving_average_setup &other) const -> bool
    { return !(*this == other); }

    /// @brief Возвращает true если window_width находится в допустимом
    /// диапазоне.
    ///
    /// @param max_window_width Максимально допустима ширина окна, которую
    /// задает вызывающий код.
    ///
    /// @return true если window_width находится в допустимом диапазоне, false
    /// в противном случае.
    [[nodiscard]] auto is_valid(
        std::size_t max_window_width) const
    {
        auto is_valid{true};
        if(window_width == 0)
        {
            is_valid = false;
        }

        if(window_width > max_window_width)
        {
            is_valid = false;
        }

        return is_valid;
    }
};

/// @brief Базовый класс, представляющий интерфейсы для фильтрации значений с
/// помощью скользящего среднего без указания максимальной ширины окна в списке
/// параметров шаблона. В качестве дополнительной функции moving_average_base
/// предлагает изменение фактической ширины окна во время выполнения.
template<typename TSetup>
class moving_average_base
{
  public:
    using value_type     = typename TSetup::value_type;
    using mutex_type     = typename TSetup::mutex_type;
    using setup_type     = TSetup;
    using container_type = gsl::span<value_type>;

#ifdef UNIT_TEST_ENABLE
  public:
#else
  private:
#endif

    /// @brief Представление ввода и вывода в память для хранения отсчетов.
    ///
    /// @note Это поле сделано защищенным для тестирования защищенных
    /// операторов перемещения и копирования.
    container_type buffer_; /// NOLINT(readability-identifier-naming)

    /// @brief Используется для обеспечения атомарности обновления данных в
    /// многопоточном приложении.
    mutable mutex_type mutex_; /// NOLINT(readability-identifier-naming)

  private:
    /// @brief Накопленная сумма значений в буфере.
    value_type sum_{};

    /// @brief Счетчик, указывающий текущую позицию в буфере.
    std::uint32_t cnt_{};

    /// @brief Флаг, указывающий, был ли буфер заполнен хотя бы один раз.
    /// Может быть сброшен в set_bigger_window_width().
    bool is_buffer_full_{false};

    /// @brief Фактические параметры фильтра скользящего среднего.
    setup_type setup_actual_;

    /// @brief Параметры по умолчанию фильтра скользящего среднего.
    ///
    /// @note Используются невалидные параметры которые вернут ошибку при вызове
    /// is_valid().
    setup_type setup_default_;

    /// @brief Обратное значение текущей ширины окна для более быстрых операций
    /// деления.
    ///
    /// @note Если T является целочисленным типом, то используется прямое
    /// значение вместо обратного.
    value_type window_width_inv_{};

  public:
    /// @brief Деструктор.
    ///
    /// @note Этот деструктор виртуальный, чтобы обеспечить правильную очистку
    /// объектов производного класса при удалении через указатель базового
    /// класса.
    virtual ~moving_average_base() = default;

    /// @brief Защищенный конструктор перемещения по умолчанию.
    /// @note Член "правила 5" в С++.
    moving_average_base(moving_average_base &&other) = default;

    /// @brief Защищенный оператор присваивания перемещения по умолчанию.
    /// @note Член "правила 5" в С++.
    auto operator=(moving_average_base &&other)
        -> moving_average_base & = default;

    /// @brief Защищенный оператор присваивания копирования по умолчанию.
    /// @note Член "правила 5" в С++.
    auto operator=(const moving_average_base &other)
        -> moving_average_base & = default;

    /// @brief Защищенный конструктор копирования по умолчанию.
    /// @note Член "правила 5" в С++.
    moving_average_base(const moving_average_base &other) = default;

    /// @brief Проверяет, находится ли фильтр в корректном состоянии.
    ///
    /// @return true, если параметры по умолчанию и фактические параметры
    /// валидны, а внешний мьютекс (если используется) не равен nullptr;
    /// иначе false.
    ///
    /// @note Позволяет использовать объект фильтра в условных выражениях.
    explicit operator bool() const noexcept(
        noexcept(setup_default_.is_valid(buffer_.size()))
        && noexcept(setup_actual_.is_valid(buffer_.size())))
    {
        const auto is_mutex_ptr_valid = [this] -> bool {
            if constexpr(std::is_pointer_v<decltype(mutex_)>)
            {
                return mutex_ != nullptr;
            }
            else
            {
                static_cast<void>(this);
                return true;
            }
        }();

        return stv::all_true(setup_default_.is_valid(buffer_.size()),
                             setup_actual_.is_valid(buffer_.size()),
                             is_mutex_ptr_valid);
    }

    /// @brief Установить параметры фильтра скользящего среднего во время
    /// выполнения.
    ///
    /// @note Корректирует внутренний буфер и сумму на основе новой ширины
    /// окна.
    ///
    /// @param[in] params Параметры фильтра.
    template<typename U>
    auto setup(
        U &&params, bool is_isr = false)
        noexcept(
            noexcept(params.is_valid(buffer_.size()))
            && noexcept(
                change_window_width_and_update_counter(params.window_width))
            && noexcept(UpdateWindowWithInverse()))
    {
        const auto success{params.is_valid(buffer_.size())};

        if(success)
        {
            const stv::lock_guard critical{get_mutex_ref(), is_isr};

            change_window_width_and_update_counter(params.window_width);

            setup_actual_ = std::forward<U>(params);

            // Обновить обратную ширину окна для оптимизации времени
            // вычислений.
            UpdateWindowWithInverse();
        }

        return success;
    }

    /// @brief Получить конфигурацию фильтра по умолчанию.
    ///
    /// @return Значения по умолчанию для параметров фильтра.
    [[nodiscard]] auto get_default_setup() const noexcept -> setup_type
    { return setup_default_; }

    /// @brief Получить фактические параметры настройки фильтра.
    [[nodiscard]] auto get_setup(
        bool is_isr = false) const
    {
        const stv::lock_guard critical{get_mutex_ref(), is_isr};
        return setup_actual_;
    }

    /// @brief Сбросить коэффициенты фильтра в значения "по умолчанию".
    void reset(
        bool is_isr = false)
    {
        const stv::lock_guard critical{get_mutex_ref(), is_isr};

        // Строка ниже гарантировано завершиться успешно т.к. setup_default_
        // устанавливается в конструкторе и содержит достоверные значения.
        const auto error = setup(setup_default_);
        (void)error;
    }

    /// @brief Возвращает статус буфера.
    /// @return true - если буфер заполнен и filt() возвращает среднее
    /// арифметическое значение, false - если буфер еще не заполнен и
    /// filt() возвращает исходное значение.
    [[nodiscard]] auto full(
        bool is_isr = false) const noexcept
    {
        const stv::lock_guard critical{get_mutex_ref(), is_isr};
        return is_buffer_full_;
    }

    /// @brief Очищает все значения буфера скользящего среднего.
    void clear(
        bool is_isr = false)
        noexcept(
            true)
    {
        const stv::lock_guard critical{get_mutex_ref(), is_isr};
        cnt_            = 0;
        is_buffer_full_ = false;
    }

    /// @brief Получить арифметическое среднее из буфера.
    ///
    /// @param[in] new_sample Новый отсчет для добавления в буфер.
    ///
    /// @note Если буфер содержит меньше значений, чем было задано при вызове
    /// setup(), filt() вернет new_sample.
    ///
    /// @return Среднее значение, если в буфере достаточно элементов.
    [[nodiscard]] auto filt(
        value_type new_sample, bool is_isr = false)
        noexcept(
            noexcept(full()))
    {
        const stv::lock_guard critical{get_mutex_ref(), is_isr};

        // NOLINTNEXTLINE(*-avoid-unchecked-container-access)
        sum_ += new_sample - buffer_[cnt_];
        // NOLINTNEXTLINE(*-avoid-unchecked-container-access)
        buffer_[cnt_] = new_sample;
        auto filtered = new_sample;

        if(!full(is_isr))
        {
            if((cnt_ + 1) == setup_actual_.window_width)
            {
                is_buffer_full_ = true;
            }
        }

        if(full(is_isr))
        {
            // ... вычислить среднее.
            if constexpr(std::is_integral_v<value_type>)
            {
                filtered = sum_ / window_width_inv_;
            }
            else
            {
                filtered = sum_ * window_width_inv_;
            }
        }

        cnt_ = (cnt_ + 1) % setup_actual_.window_width;

        return filtered;
    }

    /// @brief Обрабатывает несколько отсчетов последовательно.
    ///
    /// @tparam TSamples Типы передаваемых отсчетов.
    /// @param[in] samples Отсчеты для фильтрации.
    ///
    /// @return Результат фильтрации последнего отсчета.
    ///
    /// @note Каждый отсчет последовательно передается в
    /// filt(value_type, bool).
    template<typename... TSamples>
    auto filt(
        TSamples... samples)
    {
        value_type filtered;

        ((filtered = filt(std::forward<TSamples>(samples))), ...);

        return filtered;
    }

    /// @brief Обрабатывает диапазон отсчетов.
    ///
    /// @tparam TInputIt Тип итератора входного диапазона.
    /// @param[in] cbegin Итератор на начало диапазона.
    /// @param[in] cend Итератор на конец диапазона.
    /// @param[in] is_isr Флаг вызова из контекста прерывания.
    ///
    /// @return Результат фильтрации последнего элемента диапазона.
    ///
    /// @note Если диапазон пуст, возвращается value-инициализированное
    /// значение.
    template<typename TInputIt>
    auto filt(
        TInputIt cbegin, TInputIt cend, bool is_isr = false)
    {
        value_type filtered;
        std::for_each(cbegin, cend,
                      [&](const auto &item) { filtered = filt(item, is_isr); });
        return filtered;
    }

    /// @brief Возвращает итератор на начало внутреннего буфера.
    /// @return Итератор на первый элемент буфера.
    [[nodiscard]] auto begin_storage() { return buffer_.begin(); }

    /// @brief Возвращает константный итератор на начало внутреннего буфера.
    /// @return Константный итератор на первый элемент буфера.
    [[nodiscard]] auto begin_storage() const { return buffer_.begin(); }

    /// @brief Возвращает итератор на конец внутреннего буфера.
    /// @return Итератор, следующий за последним элементом буфера.
    [[nodiscard]] auto end_storage() { return buffer_.end(); }

    /// @brief Возвращает константный итератор на конец внутреннего буфера.
    /// @return Константный итератор, следующий за последним элементом буфера.
    [[nodiscard]] auto end_storage() const { return buffer_.end(); }

    /// @brief Возвращает указатель на данные внутреннего буфера.
    /// @return Указатель на первый элемент буфера.
    ///
    /// @note Используется в основном для тестирования и диагностики.
    [[nodiscard]] auto data_storage() { return buffer_.data(); }

  protected:
    /// @brief Защищенный конструктор для предотвращения прямого создания
    /// экземпляра.
    ///
    /// @param[in] attr Атрибуты конфигурации фильтра.
    ///
    /// @param[in] buffer_span Span, просматривающий предварительно выделенный
    /// массив для хранения отсчетов.
    moving_average_base(
        const setup_type &attr, container_type buffer_span):
        buffer_{buffer_span},
        setup_actual_(static_cast<bool>(attr.is_valid(buffer_.size()))
                          ? attr
                          : setup_type{.window_width = 0U}),
        setup_default_{setup_actual_}
    {
        UpdateWindowWithInverse();

        if constexpr(std::is_pointer_v<decltype(mutex_)>)
        {
            mutex_ = attr.mutex;
        }
    }

  private:
    /// @brief Изменить ширину окна и обновить счетчик, если новая ширина
    /// отличается от ширины из setup_actual.
    ///
    /// @param[in] new_width Новая ширина окна.
    void change_window_width_and_update_counter(
        decltype(cnt_) new_width)
        noexcept(
            noexcept(set_smaller_window_width(new_width))
            && noexcept(set_bigger_window_width(new_width)))
    {
        if(new_width < setup_actual_.window_width)
        {
            set_smaller_window_width(new_width);
        }
        else if(new_width > setup_actual_.window_width)
        {
            set_bigger_window_width(new_width);
        }
    }

    /// @brief Уменьшить ширину окна и удалить старейшие элементы из текущего
    /// <cnt_>.
    ///
    /// @param[in] new_width Новая меньшая ширина окна фильтра.
    ///
    /// @note Этот метод
    void set_smaller_window_width(
        decltype(cnt_) new_width) noexcept
    {
        const auto old_width      = setup_actual_.window_width;
        const auto size_decrement = old_width - new_width;

        // Уменьшить накопленную сумму.
        for(std::size_t i = 0; i < size_decrement; ++i)
        {
            // Вычислить индекс элемента, который должен быть удален из
            // суммы.
            const auto idx = (cnt_ + i) % old_width;
            // NOLINTNEXTLINE(*-avoid-unchecked-container-access)
            sum_ -= buffer_[idx];
        }

        // Обновить буфер, оставляя только последние элементы.

        // Вычислить максимальный индекс элемента старого буфера. Индекс должен
        // быть больше нуля
        const auto old_max_element_idx = old_width - 1;

        // Добавить old_width к текущему счетчику, чтобы иметь возможность
        // итерироваться справа налево. Счетчик должен быть больше нуля.
        const auto last_element_idx =
            cnt_ + static_cast<decltype(cnt_)>(old_max_element_idx);

        for(std::size_t i = 0, new_max_element_idx = new_width - 1;
            i < new_width; ++i)
        {
            // Вычислить индекс элемента, который должен остаться в буфере.
            // Начать с последнего элемента, который должен остаться.
            const auto idx = ((last_element_idx - i) % old_width);

            // Обновить буфер
            // NOLINTNEXTLINE(*-avoid-unchecked-container-access)
            buffer_[new_max_element_idx - i] = buffer_[idx];
        }

        // Установить все элементы за пределами new_width в 0.
        std::fill(buffer_.begin()
                      + static_cast<container_type::difference_type>(new_width),
                  buffer_.end(), static_cast<value_type>(0));

        // Обновить счетчик и проверить, что он не становится отрицательным.
        if(cnt_ < size_decrement)
        {
            cnt_ = 0;
        }
        else
        {
            cnt_ -= size_decrement;
        }
    }

    /// @brief Увеличить ширину окна и обновить счетчик соответствующим
    /// образом.
    ///
    /// @note Счетчик обновляется только если буфер уже полон.
    ///
    /// @param[in] new_width Новая большая ширина окна фильтра.
    void set_bigger_window_width(
        decltype(cnt_) new_width) noexcept
    {
        if(full())
        {
            cnt_ = (cnt_ + (new_width - setup_actual_.window_width) + 1)
                   % new_width;

            is_buffer_full_ = false;
        }
    }

    /// @brief Обновить обратное значение ширины окна. Это значение
    /// используется для более быстрого вычисления в filt().
    auto UpdateWindowWithInverse() noexcept -> void
    {
        if(setup_actual_.window_width > 0)
        {
            if constexpr(std::is_integral_v<value_type>)
            {
                window_width_inv_ = setup_actual_.window_width;
            }
            else
            {
                window_width_inv_ =
                    static_cast<value_type>(1)
                    / static_cast<value_type>(setup_actual_.window_width);
            }
        }
    }

    auto get_mutex_ref() const -> std::remove_pointer_t<mutex_type> &
    {
        if constexpr(std::is_pointer_v<decltype(mutex_)>)
        {
            assert(mutex_ != nullptr);
            return *mutex_;
        }
        else
        {
            return mutex_;
        }
    }
};

template<stv::filterable_concept TBase, std::size_t MAX_WINDOW_WIDTH = 20>
using moving_average = stv::container_size_wrapper<TBase, MAX_WINDOW_WIDTH>;

} // namespace stv
#endif /* STVF_MOVING_AVERAGE_HPP */
