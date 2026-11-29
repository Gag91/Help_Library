// #include "hp/help.hpp"
#include <array>
#include <optional>

#define HP_KW
#include "hp/other/keywords.hpp"

using std::array;
using std::nullopt;
using std::optional;

static_assert(3.5 as int == 3);
static_assert(-9.9 as int == -9);
static_assert(42 as double == 42.0);
static_assert(10 as long + 5 == 15L);
static_assert(300 as unsigned char == 44);
static_assert(7 as unsigned long long == 7ULL);
static_assert(65 as char == 'A');
static_assert(1 as bool == true);
static_assert(0 as bool == false);

constexpr array<int, 5> nums = {10, 20, 30, 40, 50};
static_assert(10 in nums);
static_assert(30 in nums);
static_assert(50 in nums);
static_assert(!(99 in nums));
static_assert(10 + 10 in nums);
static_assert(20 in nums == true);
static_assert(99 not_in nums);
static_assert(0 not_in nums);
static_assert(!(20 not_in nums));
static_assert((5 + 5) not_in nums == false);

static_assert(3 pow 0 == 1);
static_assert(3 pow 1 == 3);
static_assert(3 pow 5 == 243);
static_assert(2 pow 10 == 1024);
static_assert(10 pow 3 == 1000);
static_assert((-2)pow 3 == -8);
static_assert((-2)pow 4 == 16);
static_assert(2.5 pow 2 == 6.25);
static_assert(1 + 3 pow 5 == 244);
static_assert(2 pow 3 * 2 == 16);

static_assert(42 same_as int);
static_assert(3.14 same_as double);
static_assert(3.14f same_as float);
static_assert(!(42 same_as float));
static_assert(!(42 same_as long));
static_assert(7ULL same_as unsigned long long);
static_assert('a' same_as char);
static_assert(true same_as bool);

static_assert(3 in(1 to 5));
static_assert(1 in(1 to 5));
static_assert(5 in(1 to 5));
static_assert(0 not_in(1 to 5));
static_assert(6 not_in(1 to 5));
static_assert(0 in(0 until 5));
static_assert(4 in(0 until 5));
static_assert(5 not_in(0 until 5));
static_assert(1 not_in(5 to 1));
static_assert(5 not_in(5 until 5));

constexpr auto add_one = [](int x) { return x + 1; };
constexpr auto square = [](int x) { return x * x; };

constexpr optional<int> some_val = 42;
constexpr optional<int> no_val = nullopt;

constexpr int test_times() {
    int total = 0;
    5 times[&] {
        total += 2;
    };
    0 times[&] {
        total += 100;
    };
    return total;
}
static_assert(test_times() == 10);

constexpr int test_unless(int x) {
    unless(x > 10) {
        return 1;
    }
    else {
        return 2;
    }
}
static_assert(test_unless(5) == 1);
static_assert(test_unless(10) == 1);
static_assert(test_unless(20) == 2);

constexpr int test_repeat() {
    int x = 0;
    [&] { return x == 5; } repeat_until[&] {
        ++x;
    };
    return x;
}
static_assert(test_repeat() == 5);

int main() {}