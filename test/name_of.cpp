#include "hp/meta/meta.hpp"

struct Empty {};

struct Point {
    int x = 0;
    int y = 0;
};

struct Nested {
    Point origin{};
    int scale = 1;
};

struct Widget {
    int value = 0;
    int compute(float) const {
        return value;
    }
};

struct WithPadding {
    int a : 4;
    int : 4;
    int b : 8;
    int : 0;
    int c : 4;
};

struct WithRefsAndPtrs {
    int *ptr = nullptr;
    const int &ref;
};

struct WithArray {
    int items[3]{};
};

struct WithStatic {
    static inline int count = 0;
    int id = 0;
};

enum class Color { Red,
                   Green,
                   Blue };
enum class SmallEnum : unsigned char { Zero = 0,
                                       One = 1 };
enum LegacyFlag { FlagA,
                  FlagB };
union Data {
    int i;
    float f;
};

using IntAlias = int;
using WidgetAlias = Widget;
using ConstIntRefAlias = const int &;
using FnAlias = int(float, double);

template <typename T, int N>
struct Box {
    T data[N]{};
};

template <typename T>
struct Wrapper {
    T inner{};
};

template <typename A, typename B, typename C>
struct Triple {
    A a{};
    B b{};
    C c{};
};

namespace demo {
    inline int global_var = 42;
    inline constexpr double pi = 3.14;
    int helper(double);
    void nothrow_helper(int) noexcept;

    using ScopedAlias = int;

    namespace inner {
        struct Deep {
            bool ok = true;
        };
        using DeepAlias = Deep;
        namespace alias = demo;
    } // namespace inner

    template <typename T>
    concept Numeric = true;
} // namespace demo

// nullptr_t and meta::info
static_assert(hp::meta::name_of(^^decltype(nullptr)) == "std::nullptr_t");
static_assert(hp::meta::name_of(^^const decltype(nullptr)) == "const std::nullptr_t");
static_assert(hp::meta::name_of(^^volatile decltype(nullptr)) == "volatile std::nullptr_t");
static_assert(hp::meta::name_of(^^const volatile decltype(nullptr) &) == "const volatile std::nullptr_t&");
static_assert(hp::meta::name_of(^^decltype(nullptr) *) == "std::nullptr_t*");
static_assert(hp::meta::name_of(^^decltype(nullptr) &&) == "std::nullptr_t&&");
static_assert(hp::meta::name_of(^^decltype(^^::)) == "std::meta::info");
static_assert(hp::meta::name_of(^^const decltype(^^::)) == "const std::meta::info");
static_assert(hp::meta::name_of(^^const decltype(^^::) &) == "const std::meta::info&");
static_assert(hp::meta::name_of(^^decltype(^^::) *) == "std::meta::info*");
static_assert(hp::meta::name_of(^^decltype(^^::) &&) == "std::meta::info&&");
static_assert(hp::meta::name_of(^^decltype (^^::)[4]) == "std::meta::info[4]");

// Fundamental types
static_assert(hp::meta::name_of(^^void) == "void");
static_assert(hp::meta::name_of(^^bool) == "bool");
static_assert(hp::meta::name_of(^^char) == "char");
static_assert(hp::meta::name_of(^^signed char) == "signed char");
static_assert(hp::meta::name_of(^^unsigned char) == "unsigned char");
static_assert(hp::meta::name_of(^^wchar_t) == "wchar_t");
static_assert(hp::meta::name_of(^^char8_t) == "char8_t");
static_assert(hp::meta::name_of(^^char16_t) == "char16_t");
static_assert(hp::meta::name_of(^^char32_t) == "char32_t");
static_assert(hp::meta::name_of(^^short) == "short");
static_assert(hp::meta::name_of(^^unsigned short) == "unsigned short");
static_assert(hp::meta::name_of(^^int) == "int");
static_assert(hp::meta::name_of(^^unsigned int) == "unsigned int");
static_assert(hp::meta::name_of(^^long) == "long");
static_assert(hp::meta::name_of(^^unsigned long) == "unsigned long");
static_assert(hp::meta::name_of(^^long long) == "long long");
static_assert(hp::meta::name_of(^^unsigned long long) == "unsigned long long");
static_assert(hp::meta::name_of(^^float) == "float");
static_assert(hp::meta::name_of(^^double) == "double");
static_assert(hp::meta::name_of(^^long double) == "long double");

// 128-bit integers
#ifdef __SIZEOF_INT128__
static_assert(hp::meta::name_of(^^__int128) == "__int128");
static_assert(hp::meta::name_of(^^unsigned __int128) == "unsigned __int128");
static_assert(hp::meta::name_of(^^const __int128 &) == "const __int128&");
static_assert(hp::meta::name_of(^^volatile unsigned __int128 *) == "volatile unsigned __int128*");
static_assert(hp::meta::name_of(^^__int128[3]) == "__int128[3]");
static_assert(hp::meta::name_of(^^unsigned __int128 &&) == "unsigned __int128&&");
#endif

// Extended floats
#ifdef __STDCPP_FLOAT16_T__
static_assert(hp::meta::name_of(^^decltype(0.0f16)) == "std::float16_t");
static_assert(hp::meta::name_of(^^const decltype(0.0f16) &) == "const std::float16_t&");
#endif
#ifdef __STDCPP_FLOAT32_T__
static_assert(hp::meta::name_of(^^decltype(0.0f32)) == "std::float32_t");
static_assert(hp::meta::name_of(^^const decltype(0.0f32) *) == "const std::float32_t*");
#endif
#ifdef __STDCPP_FLOAT64_T__
static_assert(hp::meta::name_of(^^decltype(0.0f64)) == "std::float64_t");
static_assert(hp::meta::name_of(^^volatile decltype(0.0f64)) == "volatile std::float64_t");
#endif
#ifdef __STDCPP_FLOAT128_T__
static_assert(hp::meta::name_of(^^decltype(0.0f128)) == "std::float128_t");
static_assert(hp::meta::name_of(^^const decltype(0.0f128) &) == "const std::float128_t&");
#endif
#ifdef __STDCPP_BFLOAT16_T__
static_assert(hp::meta::name_of(^^decltype(0.0bf16)) == "std::bfloat16_t");
static_assert(hp::meta::name_of(^^decltype(0.0bf16)[2]) == "std::bfloat16_t[2]");
#endif

// Top-level cv-qualifiers
static_assert(hp::meta::name_of(^^const void) == "const void");
static_assert(hp::meta::name_of(^^volatile bool) == "volatile bool");
static_assert(hp::meta::name_of(^^const short) == "const short");
static_assert(hp::meta::name_of(^^volatile unsigned short) == "volatile unsigned short");
static_assert(hp::meta::name_of(^^const int) == "const int");
static_assert(hp::meta::name_of(^^volatile int) == "volatile int");
static_assert(hp::meta::name_of(^^const volatile int) == "const volatile int");
static_assert(hp::meta::name_of(^^const long) == "const long");
static_assert(hp::meta::name_of(^^const unsigned long) == "const unsigned long");
static_assert(hp::meta::name_of(^^volatile long long) == "volatile long long");
static_assert(hp::meta::name_of(^^const double) == "const double");
static_assert(hp::meta::name_of(^^const volatile char) == "const volatile char");
static_assert(hp::meta::name_of(^^const char8_t) == "const char8_t");
static_assert(hp::meta::name_of(^^volatile char32_t) == "volatile char32_t");

// References
static_assert(hp::meta::name_of(^^int &) == "int&");
static_assert(hp::meta::name_of(^^const int &) == "const int&");
static_assert(hp::meta::name_of(^^volatile int &) == "volatile int&");
static_assert(hp::meta::name_of(^^const volatile int &) == "const volatile int&");
static_assert(hp::meta::name_of(^^int &&) == "int&&");
static_assert(hp::meta::name_of(^^const int &&) == "const int&&");
static_assert(hp::meta::name_of(^^volatile int &&) == "volatile int&&");
static_assert(hp::meta::name_of(^^const volatile int &&) == "const volatile int&&");
static_assert(hp::meta::name_of(^^unsigned long long &&) == "unsigned long long&&");
static_assert(hp::meta::name_of(^^const long double &) == "const long double&");

// Pointers
static_assert(hp::meta::name_of(^^void *) == "void*");
static_assert(hp::meta::name_of(^^const void *) == "const void*");
static_assert(hp::meta::name_of(^^void *const) == "void* const");
static_assert(hp::meta::name_of(^^int *) == "int*");
static_assert(hp::meta::name_of(^^const int *) == "const int*");
static_assert(hp::meta::name_of(^^volatile int *) == "volatile int*");
static_assert(hp::meta::name_of(^^const volatile int *) == "const volatile int*");
static_assert(hp::meta::name_of(^^int *const) == "int* const");
static_assert(hp::meta::name_of(^^int *volatile) == "int* volatile");
static_assert(hp::meta::name_of(^^int *const volatile) == "int* const volatile");
static_assert(hp::meta::name_of(^^const int *const) == "const int* const");
static_assert(hp::meta::name_of(^^const int *const volatile) == "const int* const volatile");
static_assert(hp::meta::name_of(^^const long long *) == "const long long*");
static_assert(hp::meta::name_of(^^int **) == "int**");
static_assert(hp::meta::name_of(^^const int **) == "const int**");
static_assert(hp::meta::name_of(^^const int *const *) == "const int* const*");
static_assert(hp::meta::name_of(^^const int *const *volatile) == "const int* const* volatile");
static_assert(hp::meta::name_of(^^int ***) == "int***");
static_assert(hp::meta::name_of(^^const int *const *const *) == "const int* const* const*");
static_assert(hp::meta::name_of(^^int *&) == "int*&");
static_assert(hp::meta::name_of(^^const int *&) == "const int*&");
static_assert(hp::meta::name_of(^^int *const &) == "int* const&");
static_assert(hp::meta::name_of(^^int *&&) == "int*&&");

// Arrays
static_assert(hp::meta::name_of(^^int[]) == "int[]");
static_assert(hp::meta::name_of(^^const int[]) == "const int[]");
static_assert(hp::meta::name_of(^^int[1]) == "int[1]");
static_assert(hp::meta::name_of(^^int[3]) == "int[3]");
static_assert(hp::meta::name_of(^^long double[2]) == "long double[2]");
static_assert(hp::meta::name_of(^^int[3][4]) == "int[3][4]");
static_assert(hp::meta::name_of(^^int[2][3][4]) == "int[2][3][4]");
static_assert(hp::meta::name_of(^^const int[2][5]) == "const int[2][5]");
static_assert(hp::meta::name_of(^^volatile int[4]) == "volatile int[4]");
static_assert(hp::meta::name_of(^^const volatile int[2][2]) == "const volatile int[2][2]");
static_assert(hp::meta::name_of(^^int *[3]) == "int*[3]");
static_assert(hp::meta::name_of(^^const int *[3]) == "const int*[3]");
static_assert(hp::meta::name_of(^^int *const[3]) == "int* const[3]");
static_assert(hp::meta::name_of(^^int **[2][3]) == "int**[2][3]");
static_assert(hp::meta::name_of(^^int[][4]) == "int[][4]");

// Function types
static_assert(hp::meta::name_of(^^void()) == "void()");
static_assert(hp::meta::name_of(^^int()) == "int()");
static_assert(hp::meta::name_of(^^int(int)) == "int(int)");
static_assert(hp::meta::name_of(^^int(float, double)) == "int(float, double)");
static_assert(hp::meta::name_of(^^void(const int &, int &&, double)) == "void(const int&, int&&, double)");
static_assert(hp::meta::name_of(^^Widget &(const int &, int[3])) == "Widget {.value=int}&(const int&, int*)");
static_assert(hp::meta::name_of(^^void(int[], const char *)) == "void(int*, const char*)");
static_assert(hp::meta::name_of(^^const int &(bool)) == "const int&(bool)");
static_assert(hp::meta::name_of(^^void() noexcept) == "void() noexcept");
static_assert(hp::meta::name_of(^^void() noexcept(true)) == "void() noexcept");
static_assert(hp::meta::name_of(^^void() noexcept(sizeof(int) > 0)) == "void() noexcept");
static_assert(hp::meta::name_of(^^void() noexcept(false)) == "void()");
static_assert(hp::meta::name_of(^^void() noexcept(1 == 2)) == "void()");
static_assert(hp::meta::name_of(^^int(float, double) noexcept) == "int(float, double) noexcept");
// Function pointers
static_assert(hp::meta::name_of(^^void (*)(int, double)) == "void(*)(int, double)");
static_assert(hp::meta::name_of(^^int (*)(float)) == "int(*)(float)");
static_assert(hp::meta::name_of(^^int (*const)(float, double)) == "int(* const)(float, double)");
static_assert(hp::meta::name_of(^^long long (*)(unsigned short, long)) == "long long(*)(unsigned short, long)");
static_assert(hp::meta::name_of(^^int (*volatile)(char8_t, char32_t) noexcept) == "int(* volatile)(char8_t, char32_t) noexcept");
static_assert(hp::meta::name_of(^^void (*)() noexcept) == "void(*)() noexcept");
static_assert(hp::meta::name_of(^^void (*[2])(int)) == "void(*)(int)[2]");
static_assert(hp::meta::name_of(^^int (*const[3])(float) noexcept) == "int(* const)(float) noexcept[3]");
static_assert(hp::meta::name_of(^^void (*)(int (*)(float))) == "void(*)(int(*)(float))");
static_assert(hp::meta::name_of(^^int (*(*)(bool))(double)) == "int(*)(double)(*)(bool)");
static_assert(hp::meta::name_of(^^Wrapper<Wrapper<int>>) == "Wrapper<Wrapper<int>>");
static_assert(hp::meta::name_of(^^Wrapper<const int *>) == "Wrapper<const int*>");
static_assert(hp::meta::name_of(^^Wrapper<decltype(nullptr)>) == "Wrapper<std::nullptr_t>");
static_assert(hp::meta::name_of(^^Wrapper<decltype(^^::)>) == "Wrapper<std::meta::info>");

// Enums and unions
static_assert(hp::meta::name_of(^^Color) == "Color");
static_assert(hp::meta::name_of(^^const Color) == "const Color");
static_assert(hp::meta::name_of(^^const Color &) == "const Color&");
static_assert(hp::meta::name_of(^^SmallEnum) == "SmallEnum");
static_assert(hp::meta::name_of(^^LegacyFlag) == "LegacyFlag");
static_assert(hp::meta::name_of(^^Data) == "Data");
static_assert(hp::meta::name_of(^^const Data) == "const Data");
// Structs and classes
static_assert(hp::meta::name_of(^^Empty) == "Empty {}");
static_assert(hp::meta::name_of(^^const Empty) == "const Empty {}");
static_assert(hp::meta::name_of(^^Point) == "Point {.x=int, .y=int}");
static_assert(hp::meta::name_of(^^const Point &) == "const Point {.x=int, .y=int}&");
static_assert(hp::meta::name_of(^^Point[2]) == "Point {.x=int, .y=int}[2]");
static_assert(hp::meta::name_of(^^Nested) == "Nested {.origin=Point {.x=int, .y=int}, .scale=int}");
static_assert(hp::meta::name_of(^^Widget) == "Widget {.value=int}");
static_assert(hp::meta::name_of(^^const volatile Widget &) == "const volatile Widget {.value=int}&");
static_assert(hp::meta::name_of(^^WithPadding) == "WithPadding {.a=int, .b=int, .c=int}");
static_assert(hp::meta::name_of(^^WithRefsAndPtrs) == "WithRefsAndPtrs {.ptr=int*, .ref=const int&}");
static_assert(hp::meta::name_of(^^WithArray) == "WithArray {.items=int[3]}");
static_assert(hp::meta::name_of(^^WithStatic) == "WithStatic {.id=int}");
static_assert(hp::meta::name_of(^^demo::inner::Deep) == "Deep {.ok=bool}");
// Templates
static_assert(hp::meta::name_of(^^std::array<int, 4>) == "array<int, 4>");
static_assert(hp::meta::name_of(^^const std::array<int, 4>) == "const array<int, 4>");
static_assert(hp::meta::name_of(^^std::array<Point, 2>) == "array<Point {.x=int, .y=int}, 2>");
static_assert(hp::meta::name_of(^^std::pair<int, double>) == "pair<int, double>");
static_assert(hp::meta::name_of(^^std::pair<unsigned long, long long>) == "pair<unsigned long, long long>");
static_assert(hp::meta::name_of(^^std::tuple<int, float, bool>) == "tuple<int, float, bool>");
static_assert(hp::meta::name_of(^^std::tuple<short, unsigned short, long, unsigned long>) == "tuple<short, unsigned short, long, unsigned long>");
static_assert(hp::meta::name_of(^^std::array<std::pair<int, bool>, 3>) == "array<pair<int, bool>, 3>");
static_assert(hp::meta::name_of(^^Box<int, 8>) == "Box<int, 8>");
static_assert(hp::meta::name_of(^^Box<unsigned long long, 16>) == "Box<unsigned long long, 16>");
static_assert(hp::meta::name_of(^^Wrapper<Wrapper<int>>) == "Wrapper<Wrapper<int>>");
static_assert(hp::meta::name_of(^^Wrapper<const int *>) == "Wrapper<const int*>");
static_assert(hp::meta::name_of(^^Wrapper<decltype(nullptr)>) == "Wrapper<std::nullptr_t>");
static_assert(hp::meta::name_of(^^Wrapper<decltype(^^::)>) == "Wrapper<std::meta::info>");
static_assert(hp::meta::name_of(^^Triple<int, float, double>) == "Triple<int, float, double>");
// Type aliases
static_assert(hp::meta::name_of(^^std::size_t) == "std::size_t");
static_assert(hp::meta::name_of(^^IntAlias) == "IntAlias");
static_assert(hp::meta::name_of(^^WidgetAlias) == "WidgetAlias");
static_assert(hp::meta::name_of(^^ConstIntRefAlias) == "ConstIntRefAlias");
static_assert(hp::meta::name_of(^^FnAlias) == "FnAlias");
static_assert(hp::meta::name_of(^^demo::ScopedAlias) == "demo::ScopedAlias");
static_assert(hp::meta::name_of(^^demo::inner::DeepAlias) == "demo::inner::DeepAlias");
// Non-type reflections
static_assert(hp::meta::name_of(^^demo) == "demo");
static_assert(hp::meta::name_of(^^demo::inner) == "inner");
static_assert(hp::meta::name_of(^^demo::inner::alias) == "alias");
static_assert(hp::meta::name_of(^^demo::global_var) == "global_var");
static_assert(hp::meta::name_of(^^demo::pi) == "pi");
static_assert(hp::meta::name_of(^^demo::helper) == "helper");
static_assert(hp::meta::name_of(^^demo::nothrow_helper) == "nothrow_helper");
static_assert(hp::meta::name_of(^^Color::Red) == "Red");
static_assert(hp::meta::name_of(^^Color::Green) == "Green");
static_assert(hp::meta::name_of(^^Color::Blue) == "Blue");
static_assert(hp::meta::name_of(^^LegacyFlag::FlagA) == "FlagA");
static_assert(hp::meta::name_of(^^LegacyFlag::FlagB) == "FlagB");
static_assert(hp::meta::name_of(^^demo::Numeric) == "Numeric");
static_assert(hp::meta::name_of(^^Box) == "Box");
static_assert(hp::meta::name_of(^^Wrapper) == "Wrapper");
static_assert(hp::meta::name_of(^^Triple) == "Triple");

int main() {}