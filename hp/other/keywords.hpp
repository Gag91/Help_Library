#ifndef HP_KEYWORDS_HPP
#define HP_KEYWORDS_HPP

#include <algorithm>
#include <array>
#include <cstddef>
#include <iterator>
#include <ranges>
#include <type_traits>
#include <utility>

namespace hp {

    struct as_impl {
        template <typename T>
        struct proxy {
            T &&val;

            template <typename U>
            constexpr U operator->*(U *dummy) const
                noexcept(noexcept(static_cast<U>(std::forward<T>(val)))) {
                delete dummy;
                return static_cast<U>(std::forward<T>(val));
            }
        };

        template <typename T>
        friend constexpr proxy<T> operator->*(T &&val, as_impl) noexcept {
            return {std::forward<T>(val)};
        }
    };

    struct in_impl {
        template <typename T>
        struct proxy {
            T val;

            template <typename Container>
            constexpr bool operator->*(const Container &c) const {
                if constexpr (requires { c.contains(val); }) {
                    return c.contains(val);
                } else {
                    return std::find(std::begin(c), std::end(c), val) != std::end(c);
                }
            }
        };

        template <typename T>
        friend constexpr proxy<std::decay_t<T>> operator->*(T &&val, in_impl) noexcept {
            return {std::forward<T>(val)};
        }
    };

    struct not_in_impl {
        template <typename T>
        struct proxy {
            T val;

            template <typename Container>
            constexpr bool operator->*(const Container &c) const {
                return !(std::move(val)->*in_impl{}->*c);
            }
        };

        template <typename T>
        friend constexpr proxy<std::decay_t<T>> operator->*(T &&val, not_in_impl) noexcept {
            return {std::forward<T>(val)};
        }
    };

    struct pow_impl {
        template <typename Base>
        struct proxy {
            Base base;

            template <typename Exp>
            constexpr auto operator->*(Exp exp) const noexcept {
                static_assert(std::is_integral_v<Exp>, "Exponent must be an integral type");
                using ResultType = std::conditional_t<std::is_integral_v<Base>, long long, Base>;

                ResultType result = 1;
                ResultType b = static_cast<ResultType>(base);

                while (exp > 0) {
                    if (exp % 2 == 1) {
                        result *= b;
                    }
                    b *= b;
                    exp /= 2;
                }
                return result;
            }
        };

        template <typename Base>
        friend constexpr proxy<Base> operator->*(Base base, pow_impl) noexcept {
            return {base};
        }
    };

    struct times_impl {
        struct proxy {
            std::size_t count;

            template <typename Func>
            constexpr void operator->*(Func &&f) const noexcept(noexcept(f())) {
                for (std::size_t i = 0; i < count; ++i) {
                    f();
                }
            }
        };

        friend constexpr proxy operator->*(std::size_t count, times_impl) noexcept {
            return {count};
        }
    };

    struct same_as_impl {
        template <typename T>
        struct proxy {
            template <typename U>
            constexpr bool operator->*(U *dummy) const noexcept {
                delete dummy;
                return std::is_same_v<std::remove_cvref_t<T>, U>;
            }
        };

        template <typename T>
        friend constexpr proxy<T> operator->*(T &&, same_as_impl) noexcept {
            return {};
        }
    };

    struct to_impl {
        template <typename T>
        struct proxy {
            T start_val;

            template <typename U>
            constexpr auto operator->*(U end_val) const noexcept {
                using Common = std::common_type_t<T, U>;
                Common s = static_cast<Common>(start_val);
                Common e = static_cast<Common>(end_val);
                return std::ranges::views::iota(s, s <= e ? static_cast<Common>(e + 1) : s);
            }
        };

        template <typename T>
        friend constexpr proxy<T> operator->*(T start_val, to_impl) noexcept {
            return {start_val};
        }
    };

    struct until_impl {
        template <typename T>
        struct proxy {
            T start_val;

            template <typename U>
            constexpr auto operator->*(U end_val) const noexcept {
                using Common = std::common_type_t<T, U>;
                Common s = static_cast<Common>(start_val);
                Common e = static_cast<Common>(end_val);
                return std::views::iota(s, s < e ? e : s);
            }
        };

        template <typename T>
        friend constexpr proxy<T> operator->*(T start_val, until_impl) noexcept {
            return {start_val};
        }
    };

    struct repeat_until_impl {
        template <typename Predicate>
        struct proxy {
            Predicate cond;

            template <typename Func>
            constexpr void operator->*(Func &&f) const noexcept(noexcept(cond()) && noexcept(f())) {
                do {
                    f();
                } while (!cond());
            }
        };

        template <typename Predicate>
        friend constexpr proxy<Predicate> operator->*(Predicate &&cond, repeat_until_impl) noexcept {
            return {std::forward<Predicate>(cond)};
        }
    };

} // namespace hp
#endif

#ifdef HP_KW
#define as ->*hp::as_impl{}->*new
#define same_as ->*hp::same_as_impl{}->*new
#define in ->*hp::in_impl{}->*
#define not_in ->*hp::not_in_impl{}->*
#define pow ->*hp::pow_impl{}->*
#define times ->*hp::times_impl{}->*
#define to ->*hp::to_impl{}->*
#define until ->*hp::until_impl{}->*
#define unless(...) if (!(__VA_ARGS__))
#define repeat_until ->*hp::repeat_until_impl{}->*
#endif