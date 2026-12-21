#include <cassert>
#include <concepts>
#include <cstdint>
#include <iostream>
#include <limits>
#include <string>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <vector>

#include "hp/type/type_id.hpp"

struct CustomTypeA {};
struct CustomTypeB {};

struct PolymorphicBase {
    virtual ~PolymorphicBase() = default;
};
struct PolymorphicDerivedA : PolymorphicBase {};
struct PolymorphicDerivedB : PolymorphicBase {};

template <typename T>
struct TemplateType {};

namespace ns1 {
    struct SameName {};
} // namespace ns1
namespace ns2 {
    struct SameName {};
} // namespace ns2

enum class ScopedEnum { A,
                        B };
enum UnscopedEnum { U_A,
                    U_B };

using FnPtrA = int (*)(int);
using FnPtrB = void (*)(int);

struct CustomPrintable {
    int x;
    int y;
};

struct NonStringable {};

void test_fundamental_and_cvref_types() {
    assert(hp::id_of<void>() != hp::id_of<int>());
    assert(hp::id_of<bool>() != hp::id_of<char>());
    assert(hp::id_of<char>() != hp::id_of<signed char>());
    assert(hp::id_of<char>() != hp::id_of<unsigned char>());
    assert(hp::id_of<int8_t>() != hp::id_of<uint8_t>());
    assert(hp::id_of<int16_t>() != hp::id_of<int32_t>());
    assert(hp::id_of<int32_t>() != hp::id_of<int64_t>());
    assert(hp::id_of<float>() != hp::id_of<double>());
    assert(hp::id_of<double>() != hp::id_of<long double>());

    assert(hp::id_of<int>() == hp::id_of<int>());
    assert(hp::id_of<int>() == hp::id_of<const int>());
    assert(hp::id_of<int>() == hp::id_of<volatile int>());
    assert(hp::id_of<int>() == hp::id_of<const volatile int>());
    assert(hp::id_of<int>() == hp::id_of<int &>());
    assert(hp::id_of<int>() == hp::id_of<const int &>());
    assert(hp::id_of<int>() == hp::id_of<int &&>());
    assert(hp::id_of<int>() == hp::id_of<const int &&>());

    assert(hp::id_of<int>() != hp::id_of<int *>());
    assert(hp::id_of<int *>() != hp::id_of<const int *>());
    assert(hp::id_of<int *>() != hp::id_of<int **>());
    assert(hp::id_of<const int *>() != hp::id_of<const int **>());

    assert(hp::id_of<int[5]>() != hp::id_of<int[10]>());
    assert(hp::id_of<int[5]>() != hp::id_of<int *>());
    assert(hp::id_of<int[5]>() == hp::id_of<const int[5]>());
}

void test_user_defined_and_compound_types() {
    assert(hp::id_of<CustomTypeA>() == hp::id_of<CustomTypeA>());
    assert(hp::id_of<CustomTypeA>() != hp::id_of<CustomTypeB>());
    assert(hp::id_of<ns1::SameName>() != hp::id_of<ns2::SameName>());

    assert(hp::id_of<ScopedEnum>() != hp::id_of<UnscopedEnum>());
    assert(hp::id_of<ScopedEnum>() != hp::id_of<int>());

    assert(hp::id_of<TemplateType<int>>() != hp::id_of<TemplateType<double>>());
    assert(hp::id_of<TemplateType<int>>() == hp::id_of<TemplateType<int>>());
    assert(hp::id_of<std::vector<int>>() != hp::id_of<std::vector<long>>());
    assert((hp::id_of<std::tuple<int, char>>() != hp::id_of<std::tuple<char, int>>()));

    assert(hp::id_of<FnPtrA>() != hp::id_of<FnPtrB>());
    assert(hp::id_of<int(int)>() != hp::id_of<void(int)>());

    auto lambda1 = []() {};
    auto lambda2 = []() {};
    assert(hp::id_of<decltype(lambda1)>() == hp::id_of<decltype(lambda1)>());
    assert(hp::id_of<decltype(lambda1)>() != hp::id_of<decltype(lambda2)>());

    assert(hp::id_of<PolymorphicBase>() != hp::id_of<PolymorphicDerivedA>());
    assert(hp::id_of<PolymorphicDerivedA>() != hp::id_of<PolymorphicDerivedB>());
}

void test_value_ids() {
    using namespace std::string_view_literals;

    assert(hp::id_of(0) == hp::id_of(0));
    assert(hp::id_of(-1) == hp::id_of(-1));
    assert(hp::id_of(0) != hp::id_of(1));
    assert(hp::id_of(-1) != hp::id_of(1));
    assert(hp::id_of(std::numeric_limits<int>::min()) != hp::id_of(std::numeric_limits<int>::max()));
    assert(hp::id_of(std::numeric_limits<uint64_t>::max()) != hp::id_of(0ULL));

    assert(hp::id_of(std::string_view{"alpha"}) == hp::id_of(std::string{"alpha"}));
    assert(hp::id_of("alpha"sv) != hp::id_of("beta"sv));
    assert(hp::id_of("alpha"sv) != hp::id_of("Alpha"sv));
    assert(hp::id_of("alpha"sv) != hp::id_of("alpha "sv));
    assert(hp::id_of("alpha"sv) != hp::id_of(" alpha"sv));

    assert(hp::id_of(""sv) == hp::id_of(""sv));
    assert(hp::id_of(""sv) != hp::id_of("\0"sv));
    assert(hp::id_of("\0"sv) != hp::id_of("\0\0"sv));
    assert(hp::id_of("\0a"sv) != hp::id_of("a\0"sv));

    assert(hp::id_of(CustomPrintable{10, 20}) == hp::id_of(CustomPrintable{10, 20}));
    assert(hp::id_of(CustomPrintable{10, 20}) != hp::id_of(CustomPrintable{20, 10}));
    assert(hp::id_of(CustomPrintable{1, 23}) != hp::id_of(CustomPrintable{12, 3}));

    std::string long_str_a(4096, 'x');
    std::string long_str_b = long_str_a;
    long_str_b[2048] = 'y';
    assert(hp::id_of(long_str_a) != hp::id_of(long_str_b));

    constexpr std::size_t ct_a = hp::id_of("constexpr_value"sv);
    constexpr std::size_t ct_b = hp::id_of("constexpr_value"sv);
    constexpr std::size_t ct_c = hp::id_of("other_value"sv);
    static_assert(ct_a == ct_b);
    static_assert(ct_a != ct_c);
    assert(ct_a == hp::id_of(std::string{"constexpr_value"}));
}

void test_collision_resistance() {
    std::vector<std::size_t> hashes;
    hashes.reserve(1000);
    for (int i = 0; i < 1000; ++i) {
        hashes.push_back(hp::id_of(i));
    }
    for (std::size_t i = 0; i < hashes.size(); ++i) {
        for (std::size_t j = i + 1; j < hashes.size(); ++j) {
            assert(hashes[i] != hashes[j]);
        }
    }
}

int main() {
    test_fundamental_and_cvref_types();
    test_user_defined_and_compound_types();
    test_value_ids();
    test_collision_resistance();
    auto l = []() {};
    auto la = []() {};
    static_assert(hp::id_of<decltype(l)>() == hp::id_of<decltype(la)>());
    std::cout << "All id_of tests passed.\n";
    return 0;
}
