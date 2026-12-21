#include "hp/help.hpp"
#include "hp/print/tree.hpp"
#include "hp/type/flat_map.hpp"
#include "hp/type/type_id.hpp"

#include <limits>
#include <string>
#include <string_view>
#include <vector>

#define HP_KW
#include "hp/other/keywords.hpp"

enum class Role {
    Admin,
    Player,
    Guest
};

struct User {
    std::string username;
    int level;
    double rating;
    Role role;
    std::vector<std::string> tags;
};

void dispatch_command(std::string_view cmd) {
    switch (hp::id_of(cmd)) {
        case hp::id_of("start"):
            hp::printlnCl(hp::GREEN, "  -> Starting engine...");
            break;
        case hp::id_of("stop"):
            hp::printlnCl(hp::RED, "  -> Stopping engine...");
            break;
        case hp::id_of("status"):
            hp::printlnCl(hp::CYAN, "  -> All systems operational.");
            break;
        default:
            hp::printlnCl(hp::YELLOW, "  -> Unknown command: {}", cmd);
            break;
    }
}

template <typename T>
void inspect_type_id() {
    switch (hp::id_of<T>()) {
        case hp::id_of<int>():
            hp::println("  -> Matched type: int");
            break;
        case hp::id_of<std::string>():
            hp::println("  -> Matched type: std::string");
            break;
        case hp::id_of<User>():
            hp::println("  -> Matched type: User");
            break;
        default:
            hp::println("  -> Unhandled type");
            break;
    }
}

int main() {
    using namespace hp::literals;

    hp::enableUTF8();

    hp::print_section("1. Formatting, Colors & Trees");
    hp::println("Formatted: {:<10} | {:^8} | {:.2f}", "Left", "Center", 3.14159);
    hp::printlnCl(hp::BRIGHT_CYAN, "Colored output works with ANSI codes!");

    std::vector<hp::TreeNode> nodes = {
        {"Project", "Help_Library", hp::GREEN, {}},
        {"Modules", "", hp::WHITE, {{"Math", "Safe Flows, Calculator"}, {"Reflection", "JSON Serializer, Meta Inspection, id_of"}, {"Containers", "vector, flat_map, inplace_vector"}}}};
    hp::printTree(nodes);

    hp::print_section("2. Compile-Time Switch with hp::id_of");
    dispatch_command("start");
    dispatch_command("status");
    dispatch_command("unknown");

    inspect_type_id<int>();
    inspect_type_id<User>();

    hp::print_section("3. Safe Math & Calculator");
    int max_int = std::numeric_limits<int>::max();

    if (auto safe_sum = hp::safe::Try::check::Add(max_int, 10); !safe_sum) {
        hp::printlnCl(hp::YELLOW, "Caught integer overflow on {} + 10!", max_int);
    }

    double calc_res = hp::calcAdvanced<double>("10 + 5 * 2 - 4");
    hp::println("calcAdvanced(\"10 + 5 * 2 - 4\") = {}", calc_res);

    hp::print_section("4. C++26 Reflection & JSON Serializer");
    User alice{"Alice", 42, 98.5, Role::Admin, {"cpp26", "reflection"}};

    hp::println("Type: {} ({} members)", hp::meta::type_name<User>(), hp::meta::member_count<User>());
    hp::meta::for_each_member(alice, [](auto member) {
        hp::println("  - {} ({}): {}", member.identifier, member.type_name, member.value);
    });

    std::string json_str = hp::ser::to_json_pretty(alice);
    hp::println("Serialized JSON:\n{}", json_str);

    User restored = hp::ser::from_json<User>(json_str);
    if (hp::meta::equals(alice, restored)) {
        hp::printlnCl(hp::GREEN, "Round-trip JSON serialization verified!");
    }

    hp::print_section("5. Containers & Flat Map");
    std::vector<int> raw_nums = {10, 20, 30, 20, 40, 10};
    hp::remove::duplicates(raw_nums);

    hp::vector<int> nums(raw_nums);
    hp::println("Unique vector: {} (sum = {})", nums, hp::sumAll(nums));

    hp::flat_map<std::string, int> scores = {{"Alice", 100}, {"Bob", 85}};
    scores.insert_or_assign("Charlie", 92);
    scores.for_each([](const std::string &k, int v) {
        hp::println("  {} -> {}", k, v);
    });

    hp::print_section("6. Strings & Parser");
    auto parts = hp::parse::split_smart(R"(alpha, "beta, gamma", [1, 2, 3])");
    hp::println("Smart split count: {} -> {}", parts.size(), parts);

    auto [cfg_key, cfg_val] = hp::parse::key_value<std::string, int>("max_connections = 128");
    hp::println("Parsed config: {} = {}", cfg_key, cfg_val);

    std::vector<std::string> commands = {"build", "test", "deploy", "clean"};
    if (auto suggestion = hp::parse::suggest("biuld", commands)) {
        hp::println("Typo check for 'biuld' -> Did you mean '{}'?", *suggestion);
    }

    hp::print_section("7. Custom Keywords & Static Box");
    if (30 in nums) {
        hp::println("30 is in nums! 2^10 = {}", 2 pow 10);
    }

    int count = 0;
    3 times[&] {
        ++count;
    };
    hp::println("3 times lambda ran {} times", count);

    hp::Field(38, " All core tests completed! ", hp::GREEN, hp::DOUBLE, true);

    return 0;
}
