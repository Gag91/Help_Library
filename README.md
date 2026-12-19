# Help_Library (`hp`)

A modern, header-only **C++26** utility library focused on reflection, Json and text serialization, template metaprogramming, custom containers, custom types, safe over-underflow-checked math, and formatting utilities.

---

## Key Features

- **C++26 Static Reflection (`hp::meta`)** - Inspect struct members, offsets, types, and enum identifiers at compile time.
- **Reflection-Powered JSON Serializer (`hp::ser`)** - Automatically serialize and deserialize structs, enums, smart pointers, `std::optional`, STL containers, and more.
- **Reflection Text Serializer (`hp::save` / `hp::load`)** - Persist structs, nested classes, smart pointers, and enums to human-readable key-value files.
- **Template Metaprogramming & Type Traits** - Compile-time `hp::type_list` (with pack indexing, slicing, sorting, filtering) and custom type traits including deep/pointer/reference const manipulation.
- **Custom Containers** - `hp::vector`, `hp::inplace_vector`, `hp::array`, `hp::string`, and `hp::flat_map`.
- **Concepts & Overflow-Safe Math** - Comprehensive concepts (`hp::Arithmetic`, `hp::SafeArithmetic`, `hp::Container`, etc.), and checked arithmetic (`hp::overflow`, `hp::underflow`, `hp::safe`).
- **Formatting, Logging & Parsing** - `hp::format` / `hp::println` (with automatic reflection-based printing of structs and enums), `hp::Logger`, `std::expected`-based `hp::result`, and `hp::parse` utilities.
- **Optional Keyword Macros (`HP_KW`)** - Expressive infix syntax like `in`, `not_in`, `to`, `until`, `as`, `pow`, `times`, and `repeat_until`.

---

## Quick Start

```cpp
#include "hp/help.hpp"

enum class Role { User, Admin };

struct Player {
    std::string name;
    int level;
    Role role;
    std::optional<std::string> guild;
};

int main() {
    Player p{"Xavi", 50, Role::Admin, "Knights"};

    // Serialize any struct/enum to json automatically
    std::string json = hp::ser::to_json_pretty(p);
    hp::println("{}", json);

    // Deserialize back into a struct
    auto restored = hp::ser::from_json<Player>(json);

    // Save and load key-value text files via reflection
    hp::save("player.txt", p);
    Player loaded{};
    hp::load("player.txt", loaded);

    return 0;
}
```

---

## Core Modules

### 1. Static Reflection (`hp/meta/meta.hpp`)
Built on C++26 `<meta>` reflection primitives:
- `hp::meta::for_each_member(obj, fn)` - Iterate over every non-static data member with access to its `identifier`, `type_name`, `offset`, `size`, `alignment`, visibility, and value reference.
- `hp::meta::equals(a, b)` - Member-wise equality comparison for any struct.
- `hp::meta::enumerator_name(val)` & `hp::meta::get_enumerators<Enum>()` - Convert enum values to strings and retrieve all enum constants at compile time.
- `hp::meta::type_name<T>()` & `hp::meta::member_count<T>()` - Compile-time type display names and field counts.
- `typeof(expr)` - type macro via `std::meta::type_of`.

```cpp
Player p{"Xavi", 50, Role::Admin, std::nullopt};
hp::meta::for_each_member(p, [](auto m) {
    hp::println("{} ({}): {}", m.identifier, m.type_name, m.value);
});
```

---

### 2. JSON Serializer & Parser (`hp/json-serializer/`)
A standalone lexer, recursive-descent parser (`hp::ser::Parser`), and reflection-driven serializer:
- **Supported Types**: Primitives (`int`, `double`, `bool`, `std::string`, `char`), `std::filesystem::path`, enums, `std::vector`, `std::array`, `std::set`, `std::map`, `std::pair`, `std::optional`, `std::unique_ptr`, `std::shared_ptr`, and structs/classes.
- **API**:
  - `hp::ser::to_json(val)` / `hp::ser::to_json_pretty(val, indent)`
  - `hp::ser::to_json_file(path, val, pretty)`
  - `hp::ser::from_json<T>(json_str)`

---

### 3. Reflection Text Serializer (`hp/meta/serialize.hpp`)
Lightweight key-value persistence powered by reflection:
- `hp::save(filename, obj)` - Writes struct fields, nested objects, smart pointers, and enums to disk.
- `hp::load(filename, obj)` - Populates a struct or enum from a saved file.
- `hp::load<FieldType>(filename, "field_name")` - Extracts a single field directly by name.

---

### 4. Metaprogramming & Type Traits (`hp/type/type_list.hpp`, `hp/other/type_traits.hpp`)
- **`hp::type_list<Ts...>`**:
  - `append`, `prepend`, `pop_front`, `pop_back`, `get<I>`, `front`, `back`, `clear`
  - `contains<T>`, `indexOf<T>`, `count<T>`, `for_each`
  - C++20 fallback available in `hp/type/cpp20/type_list.hpp` (includes `slice`, `sort`, `filter`, `replace`, `repeat`).
- **Type Traits**: Standard trait implementations alongside deep const utilities (`add_deep_const_t`, `remove_deep_const_t`, `add_pointer_const_t`, `copy_const_t`) and container/smart-pointer detectors (`is_vector_v`, `is_map_v`, `is_optional_v`, `is_smart_pointer_v`), and a lot more.

---

### 5. Concepts & Safe Math (`hp/concepts/`, `hp/flows/`, `hp/math/`, `hp/bigInt/`)
- **Concepts**: `Number`, `Integer`, `Float`, `Addable`, `Arithmetic`, `SafeArithmetic`, `Comparable`, `Container`, `Iterable`, `Sortable`, `Hashable`, `Stringifiable`, and more.
- **Overflow & Underflow Protection**:
  - `hp::overflow::check` & `hp::underflow::check` - Compile-time and runtime checks for `+`, `-`, `*`, `/`.
  - `hp::safe::Try::check::Add(a, b)` - Returns `std::optional<T>` (`std::nullopt` on overflow/underflow).
  - `hp::add`, `hp::sub`, `hp::mult`, `hp::div`, `hp::calc<T>("5 + 3 * 2")` - Checked arithmetic that throws `std::overflow_error` / `std::underflow_error`.
- **`hp::BigInt`**: integers supporting `+`, `-`, `*`, `/`, `%`, `^`, `sqrt`, `gcd`, `lcm`, `_big` literals, and `std::formatter`.

---

### 6. Custom Containers & Types (`hp/type/`)
- `hp::vector<T, Alloc>` - Custom dynamic array with `append_range`, `push_front`, and signed-index safety (`operator[]` deletes signed overloads to prevent implicit narrowing bugs).
- `hp::inplace_vector<T, N>` & `hp::array<T, N>` - Fixed-capacity, dynamic-size containers.
- `hp::flat_map<Key, Value>` - Key-value container (`try_emplace`, `insert_or_assign`, `value_or`, `merge`).
- `hp::string` - Custom string implementation with `std::format` support.
- **Type Aliases & Narrowing Casts** (`hp/type/type.hpp`): `u8`..`u128`, `i8`..`i128`, `f32`, `f64`, `uz`, `iz`, `_u8`/`_i32` literals, and `hp::narrow_cast<To>(val)`.

---

### 7. Formatting, Logging & Utilities
- **Printing & Formatting (`hp/print/print.hpp`)**: `hp::format`, `hp::print`, `hp::println`, and `hp::cout` automatically stringify structs, containers, pairs, enums, and smart pointers via reflection.
- **Logging & Errors (`hp/log/`)**: `hp::Logger` (`info`, `warning`, `error`, `debug`, `success`, `trace`, `critical`) and `hp::result<T>` (`std::expected<T, hp::error>` with `std::source_location`).
- **String & Block Parsing (`hp/string/string.hpp`, `hp/parser/parser.hpp`)**: `hp::str::to_string`, `hp::str::from_string<T>`, `hp::parse::block`, `hp::parse::split_smart`, `hp::parse::key_value`, `hp::parse::expand_vars`, and typo detection (`hp::str::is_typo`).
- **Optional Keywords (`#define HP_KW`)**:
  ```cpp
  #define HP_KW
  #include "hp/other/keywords.hpp"
  #include "hp/help.hpp"

  if (3 in std::vector{1, 2, 3}) { /* ... */ }
  for (int i : 0 until 5) { /* ... */ }
  auto val = 3.14 as int;
  ```

---

## Terminal & TUI Helpers (Extras)
In addition to the core library (`hp/core.hpp`), `hp/help.hpp` includes cross-platform and Windows console utilities:
- **ANSI Colors**: `hp::printCl`, `hp::printlnCl`, `hp::getColorCode`
- **Menus & Input Fields**: `hp::arrowMenu`, `hp::CenteredMenu`, `hp::CenteredFieldMenu`, `hp::inputField`, `hp::CenteredInput`, `hp::timedInput`
- **Keyboard State**: `hp::updateKeyboard()`, `hp::KeyIsPressed`, `hp::KeyIsHold`, `hp::KeyIsReleased`

---

## Test
Build tests using [HelpMake](https://gag91.github.io/HelpMake)
```bash
hm --test
```

## Installation & Compilation
### Manually
Copy the `hp/` folder into your project's include directory and include `"hp/help.hpp"` (or `"hp/core.hpp"` for non-TUI utilities).
Requires a compiler with **C++26 reflection** support (such as GCC with `-freflection` and `-lstdc++exp`):

```bash
g++ -std=c++26 -freflection -I. your_file.cpp -lstdc++exp -o your_program.exe
```
### Using HelpMake
Make a HelpMake.txt file:
```txt
InputFiles {
    src/**/*.cpp
}
Fetch {
    https://github.com/Gag91/Help_Library -> .
}
```
HelpMake automatically fetches and includes the library.
Then compile using:
```bash
hm -b
```

## Contributing

Bugs, feature requests, and pull requests are welcome.

- **Report a bug or request a feature**: Open an issue on [GitHub](https://github.com/Gag91/issues)
- **Submit changes**: Fork the repo, add or update tests in `test/`, verify with `hm --test`, and open a PR
- **Questions / Chat**: Open an issue and i'll be happy to help.

If `Help_Library` helps you out, consider giving the repo a star!


## License
MIT License - see the [LICENSE](LICENSE) file for details.
