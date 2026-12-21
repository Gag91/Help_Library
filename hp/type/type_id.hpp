#pragma once

#include <meta>
#include <string_view>

namespace hp {
    template <typename T>
    consteval std::size_t type_id() {
        std::string_view name = std::meta::display_string_of(^^T);
        std::size_t res = 0;

        for (char c : name) {
            res ^= static_cast<unsigned char>(c);
            res *= 241229;
        }
        return res;
    }
} // namespace hp
