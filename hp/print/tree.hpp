#pragma once

#include "hp/colors/color.hpp"

#include <concepts>
#include <iomanip>
#include <iostream>
#include <string>
#include <string_view>
#include <type_traits>
#include <utility>
#include <vector>

namespace hp {

    struct TreeNode {
        std::string label;
        std::string value;
        hp::Color valueColor = hp::WHITE;
        std::vector<std::pair<std::string, std::string>> children;
    };

    inline void print_section(std::string_view name, hp::Color color = hp::CYAN) {
        std::cout << '\n'
                  << getColorCode(hp::YELLOW) << "[HelpMake] "
                  << getColorCode(color) << name
                  << getColorCode(hp::RESET) << '\n';
    }

    inline void print_segments() {}
    template <typename... Rest>
    void print_segments(hp::Color c, std::string_view text, Rest &&...rest) {
        std::cout << getColorCode(c) << text;
        print_segments(std::forward<Rest>(rest)...);
    }

    inline void print_branch(std::string_view msg, bool isLast = false, hp::Color color = hp::RESET) {
        std::cout << getColorCode(hp::BRIGHT_BLACK)
                  << "  " << (isLast ? "└─ " : "├─ ")
                  << getColorCode(color) << msg
                  << getColorCode(hp::RESET) << '\n';
    }

    inline void print_branch_line(bool isLast) {
        std::cout << getColorCode(hp::BRIGHT_BLACK)
                  << "  " << (isLast ? "└─ " : "├─ ")
                  << getColorCode(hp::RESET) << '\n';
    }

    template <typename... Args>
    void print_branch_line(bool isLast, Args &&...args) {
        std::cout << getColorCode(hp::BRIGHT_BLACK)
                  << "  " << (isLast ? "└─ " : "├─ ");
        hp::print_segments(std::forward<Args>(args)...);
        std::cout << getColorCode(hp::RESET) << '\n';
    }

    template <typename... Args>
        requires(sizeof...(Args) > 0) && (std::convertible_to<Args, std::string_view> && ...)
    void pretty_print(std::string_view title, hp::Color color, Args &&...args) {
        if (!title.empty()) {
            hp::printlnCl(color, title);
        }

        constexpr std::size_t total = sizeof...(Args);
        std::size_t i = 0;

        auto print_item = [&](std::string_view item) {
            print_branch(item, (i == total - 1), color);
            ++i;
        };

        (print_item(std::forward<Args>(args)), ...);
        std::cout << '\n';
    }

    template <typename... Args>
        requires(sizeof...(Args) > 0) && (std::convertible_to<Args, std::string_view> && ...)
    void pretty_print(std::string_view title, Args &&...args) {
        pretty_print(title, hp::BRIGHT_WHITE, std::forward<Args>(args)...);
    }

    template <typename Container, typename Formatter>
        requires std::is_convertible_v<std::invoke_result_t<Formatter, typename Container::value_type>, std::string>
    std::string format_tree(std::string_view title, const Container &items, hp::Color color, std::size_t padding, Formatter formatter) {
        if (items.empty()) {
            return {};
        }

        std::string res;
        const std::string dim = getColorCode(hp::BRIGHT_BLACK);
        const std::string col = getColorCode(color);
        const std::string reset = getColorCode(hp::RESET);

        if (!title.empty()) {
            res += col;
            res.append(title);
            res += reset + "\n\n";
        }

        std::size_t i = 0;
        const std::size_t total = items.size();

        for (const auto &item : items) {
            const bool isLast = (i == total - 1);
            res += std::string(padding, ' ');
            res += dim + (isLast ? "└─ " : "├─ ") + reset;
            res += col + formatter(item) + reset + '\n';
            ++i;
        }

        return res;
    }

    template <typename Container>
    std::string format_tree(std::string_view title, const Container &items, hp::Color color) {
        return format_tree(title, items, color, 0, [](const auto &item) { return std::string(item); });
    }

    template <typename Container, typename Formatter>
        requires std::is_convertible_v<std::invoke_result_t<Formatter, typename Container::value_type>, std::string>
    void print_tree(std::string_view title, const Container &items, hp::Color color, Formatter formatter) {
        if (items.empty()) {
            return;
        }

        if (!title.empty()) {
            hp::printlnCl(color, title);
        }

        std::size_t i = 0;
        const std::size_t total = items.size();

        for (const auto &item : items) {
            print_branch(formatter(item), (i == total - 1), color);
            ++i;
        }
        std::cout << '\n';
    }

    template <typename Container, typename Formatter>
        requires std::is_void_v<std::invoke_result_t<Formatter, typename Container::value_type>>
    void print_tree(std::string_view title, const Container &items, Formatter formatter) {
        if (items.empty()) {
            return;
        }

        if (!title.empty()) {
            std::cout << title << '\n';
        }

        std::size_t i = 0;
        const std::size_t total = items.size();

        for (const auto &item : items) {
            const bool isLast = (i == total - 1);
            std::cout << getColorCode(hp::BRIGHT_BLACK)
                      << "  " << (isLast ? "└─ " : "├─ ")
                      << getColorCode(hp::RESET);
            formatter(item);
            std::cout << getColorCode(hp::RESET) << '\n';
            ++i;
        }
        std::cout << '\n';
    }

    template <typename Container>
    void print_tree(std::string_view title, const Container &items, hp::Color color) {
        print_tree(title, items, color, [](const auto &s) { return std::string(s); });
    }

    inline void printTree(const std::vector<TreeNode> &nodes, const std::string &prefix = "") {
        const std::string dim = getColorCode(hp::BRIGHT_BLACK);
        const std::string reset = getColorCode(hp::RESET);

        for (std::size_t i = 0; i < nodes.size(); ++i) {
            const bool isLast = (i == nodes.size() - 1);
            const auto &node = nodes[i];
            const std::string branch = isLast ? "└─ " : "├─ ";

            if (node.children.empty()) {
                std::cout << prefix << dim << branch
                          << std::left << std::setw(13) << (node.label + ":")
                          << getColorCode(node.valueColor) << node.value
                          << reset << '\n';
            } else {
                std::cout << prefix << dim << branch
                          << getColorCode(hp::CYAN) << node.label
                          << dim << "  (" << node.children.size() << ")"
                          << reset << '\n';

                const std::string childPrefix = prefix + dim + (isLast ? "   " : "│  ") + reset;
                for (std::size_t j = 0; j < node.children.size(); ++j) {
                    const bool childLast = (j == node.children.size() - 1);
                    const std::string childBranch = childLast ? "└─ " : "├─ ";
                    const auto &[k, v] = node.children[j];

                    std::cout << childPrefix << dim << childBranch;
                    if (!k.empty()) {
                        std::cout << std::left << std::setw(13) << (k + ":");
                    }
                    std::cout << getColorCode(hp::WHITE) << v << reset << '\n';
                }
            }
        }
    }

} // namespace hp
