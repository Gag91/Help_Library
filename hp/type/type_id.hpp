#pragma once

#include "hp/meta/types.hpp"
#include "hp/string/string.hpp"

#include <meta>
#include <string_view>

namespace hp {
    namespace detail {
        constexpr std::size_t hash_bytes(std::string_view sv) noexcept {
            std::size_t res = 0;
            for (char c : sv) {
                res ^= static_cast<unsigned char>(c);
                res *= 241229;
            }
            return res;
        }
    } // namespace detail

    template <typename T>
    consteval std::size_t id_of() noexcept {
        return detail::hash_bytes(hp::type_of<std::remove_cvref_t<T>>());
    }

    template <typename T>
        requires requires(const T &t) {
            hp::str::to_string(t);
        }
    constexpr std::size_t id_of(const T &val) {
        if constexpr (std::convertible_to<const T &, std::string_view>) {
            return detail::hash_bytes(std::string_view(val));
        } else {
            return detail::hash_bytes(hp::str::to_string(val));
        }
    }

} // namespace hp
