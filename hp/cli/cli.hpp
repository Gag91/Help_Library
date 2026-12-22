#pragma once

#include <concepts>
#include <cstddef>
#include <functional>
#include <initializer_list>
#include <span>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace hp {

    using Args = std::span<const std::string_view>;
    using Handler = std::function<int(Args)>;

    template <class Fn>
    concept Callback =
        std::invocable<std::decay_t<Fn> &, Args> ||
        std::invocable<std::decay_t<Fn> &>;

    template <Callback Fn>
    Handler wrap_handler(Fn &&fn) {
        using F = std::decay_t<Fn>;
        return [f = F(std::forward<Fn>(fn))](Args rest) {
            auto call = [&](auto &&...args) -> int {
                using R = std::invoke_result_t<F &, decltype(args)...>;
                if constexpr (std::convertible_to<R, int>) {
                    return static_cast<int>(std::invoke(f, std::forward<decltype(args)>(args)...));
                } else {
                    static_cast<void>(std::invoke(f, std::forward<decltype(args)>(args)...));
                    return 0;
                }
            };

            if constexpr (std::invocable<F &, Args>) {
                return call(rest);
            } else {
                return call();
            }
        };
    }

    class Cli {
      private:
        std::vector<std::pair<std::string, Handler>> arguments;
        Handler on_empty;
        Handler on_unknown;

      public:
        Cli() = default;

        template <Callback Fn>
        int set_callback(std::string_view arg, Fn &&func) {
            arguments.emplace_back(std::string(arg), wrap_handler(std::forward<Fn>(func)));
            return 0;
        }

        template <Callback Fn>
        int set_callback(std::initializer_list<std::string_view> names, Fn &&func) {
            Handler wrapped = wrap_handler(std::forward<Fn>(func));
            for (std::string_view name : names) {
                arguments.emplace_back(std::string(name), wrapped);
            }
            return 0;
        }

        template <Callback Fn>
        void set_empty(Fn &&func) {
            on_empty = wrap_handler(std::forward<Fn>(func));
        }

        template <Callback Fn>
        void set_unknown(Fn &&func) {
            on_unknown = wrap_handler(std::forward<Fn>(func));
        }

        int run(Args all) const {
            if (all.empty()) {
                return on_empty ? on_empty(all) : 1;
            }

            for (std::size_t i = 0; i < all.size(); ++i) {
                for (const auto &[arg, func] : arguments) {
                    if (arg == all[i]) {
                        return func(all.subspan(i + 1));
                    }
                }
            }

            return on_unknown ? on_unknown(all) : 1;
        }

        int run(int argc, char **argv) const {
            std::vector<std::string_view> all(argv + 1, argv + argc);
            return run(Args(all));
        }
    };

} // namespace hp
