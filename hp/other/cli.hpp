#pragma once

#include <algorithm>
#include <ranges>
#include <string_view>
#include <vector>

namespace hp::cli {

    inline std::vector<std::string_view> get_params(int argc, char *argv[]) {
        if (argc > 1)
            return {argv, argv + argc};
        return {};
    }

    inline std::string_view get_program_name(char *argv[]) {
        return argv[0];
    }

    template <std::ranges::range Range, std::convertible_to<std::string_view>... Args>
    bool has_any_flags(Range &&range, Args... args) {
        return (... || std::ranges::any_of(range, [arg = args](std::string_view value) { return value == std::string_view(arg); }));
    }

    template <std::ranges::input_range Range, std::convertible_to<std::string_view>... Args>
        requires std::convertible_to<std::ranges::range_reference_t<Range>, std::string_view>
    auto get_flags(Range &&range, const Args &...args) {
        using Out = std::remove_cvref_t<Range>;
        Out res{};

        for (const auto &e : range) {
            const std::string_view sv{e};

            if ((... || (sv == std::string_view{args}))) {
                if constexpr (requires { res.push_back(e); }) {
                    res.push_back(e);
                } else if constexpr (requires { res.insert(e); }) {
                    res.insert(e);
                }
            }
        }

        return res;
    }

} // namespace hp::cli