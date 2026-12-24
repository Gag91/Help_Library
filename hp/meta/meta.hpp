#pragma once

#include "hp/other/type_traits.hpp"
#include "hp/string/string.hpp"

#include <array>
#include <meta>
#include <span>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>

#ifdef HP_KW_META
// ----- type_of x implementation
struct type_of_impl {
    template <class T>
    consteval std::string_view operator->*(T &&) const noexcept {
        return std::meta::display_string_of(^^std::remove_cvref_t<T>);
    }
};

#define type_of type_of_impl{}->*

// ----- nameof x implementation
struct nameof_impl {
    template <class T>
    consteval std::string_view operator->*(T &&) const noexcept {
        return std::meta::display_string_of(std::meta::identifier_of(^^std::remove_cvref_t<T>));
    }
};

#define nameof nameof_impl{}->*
#endif
// ----- typeof(x) implementation
consteval std::meta::info typeof_impl(std::meta::info r) {
    return std::meta::is_type(r) ? std::meta::decay(r) : std::meta::decay(std::meta::type_of(r));
}

#define typeof(X) typename[:typeof_impl(^^X):]

namespace hp::meta {

    // ----- Check if two types are the same
    template <typename T, typename U>
    consteval auto same_as() noexcept -> bool {
        return (^^T == ^^U);
    }

    // ----- Get enumerators of an enum
    template <typename T>
        requires std::is_enum_v<T>
    [[nodiscard]] constexpr auto get_enumerators() noexcept {
        static constexpr auto enums = std::define_static_array(std::meta::enumerators_of(^^T));
        std::array<T, enums.size()> arr{};
        std::size_t i = 0;

        template for (constexpr auto e : enums) {
            arr[i++] = [:e:];
        }
        return arr;
    }

    // ----- Reflected info and value for a class member
    template <std::meta::info M, typename MemberType>
    struct member_info {
        static constexpr std::meta::info meta = M;
        static constexpr std::meta::info type = std::meta::type_of(M);

        static constexpr std::string_view identifier = std::meta::identifier_of(M);
        static constexpr std::string_view type_name = std::meta::display_string_of(type);
        static constexpr std::size_t offset = std::meta::offset_of(M).bytes;
        static constexpr std::size_t size = std::meta::size_of(M);
        static constexpr std::size_t alignment = std::meta::alignment_of(M);

        static constexpr bool is_const = std::meta::is_const_type(type);
        static constexpr bool is_pointer = std::meta::is_pointer_type(type);
        static constexpr bool is_reference = std::meta::is_reference_type(type);
        static constexpr bool is_class = std::meta::is_class_type(type);
        static constexpr bool is_enum = std::meta::is_enum_type(type);
        static constexpr bool is_arithmetic = std::meta::is_arithmetic_type(type);

        static constexpr bool is_public = std::meta::is_public(M);
        static constexpr bool is_private = std::meta::is_private(M);
        static constexpr bool is_protected = std::meta::is_protected(M);

        MemberType &value;
    };

    // ----- Get a tuple of member_info for all non-static data members
    template <typename T>
    [[nodiscard]] constexpr auto get_members(T &obj) {
        static constexpr auto members = std::define_static_array(
            std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked()));

        return [&]<std::size_t... Is>(std::index_sequence<Is...>) {
            return std::make_tuple(
                member_info<members[Is], decltype(obj.[:members[Is]:])>{
                    obj.[:members[Is]:]}...);
        }(std::make_index_sequence<members.size()>{});
    }

    // ----- Do x on each non-static data member
    template <typename T, typename Fn>
    constexpr void for_each_member(T &obj, Fn &&fn) {
        template for (auto m : get_members(obj)) {
            fn(m);
        }
    }

    // ----- Compare all non-static data members of two objects
    template <typename T>
    [[nodiscard]] constexpr bool equals(const T &lhs, const T &rhs) {
        static constexpr auto members = std::define_static_array(
            std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked()));

        template for (constexpr auto m : members) {
            if (lhs.[:m:] != rhs.[:m:]) {
                return false;
            }
        }
        return true;
    }

    // ----- Get the display name of a type
    template <typename T>
    [[nodiscard]] consteval std::string_view type_name() noexcept {
        return std::meta::display_string_of(^^T);
    }

    // ----- Get the number of non-static data members
    template <typename T>
    [[nodiscard]] consteval std::size_t member_count() noexcept {
        return std::meta::nonstatic_data_members_of(^^T, std::meta::access_context::unchecked()).size();
    }

    // ----- Get the identifier name of an enum value
    template <typename E>
        requires std::is_enum_v<E>
    [[nodiscard]] constexpr std::string_view enumerator_name(E value) noexcept {
        static constexpr auto enums = std::define_static_array(std::meta::enumerators_of(^^E));
        template for (constexpr auto e : enums) {
            if (value == [:e:]) {
                return std::meta::identifier_of(e);
            }
        }
        return {};
    }

    // ----- Helper function to include namespaces
    [[nodiscard]] consteval std::string scope_of(std::meta::info info) {
        std::string out;
        std::meta::info cur = info;
        while (std::meta::has_parent(cur)) {
            std::meta::info p = std::meta::parent_of(cur);
            if (p == ^^::) {
                break;
            }
            cur = p;
            if (!std::meta::has_identifier(p)) {
                continue;
            }
            std::string_view id = std::meta::identifier_of(p);
            if (std::meta::is_namespace(p) && (id.starts_with("__") || (id.size() >= 2 && id[0] == '_' && id[1] >= 'A' && id[1] <= 'Z'))) {
                continue;
            }
            out = std::string(id) + "::" + out;
        }
        return out;
    }

    // ----- Get the name of X
    [[nodiscard]] consteval std::string name_of(std::meta::info info) {
        if (!std::meta::is_type(info)) {
            if (std::meta::has_identifier(info)) {
                return std::define_static_string(std::meta::identifier_of(info));
            }
            return std::define_static_string(std::meta::display_string_of(info));
        }

        if (std::meta::is_type_alias(info)) {
            if (std::meta::has_identifier(info)) {
                return scope_of(info) + std::define_static_string(std::meta::identifier_of(info));
            }
            return std::define_static_string(std::meta::display_string_of(info));
        }

        if (std::meta::is_lvalue_reference_type(info)) {
            return name_of(std::meta::remove_reference(info)) + "&";
        }
        if (std::meta::is_rvalue_reference_type(info)) {
            return name_of(std::meta::remove_reference(info)) + "&&";
        }

        if (std::meta::is_array_type(info)) {
            std::string array_suffix;
            while (std::meta::is_array_type(info)) {
                if (std::meta::is_bounded_array_type(info)) {
                    array_suffix += "[" + hp::str::to_string(std::meta::extent(info)) + "]";
                } else {
                    array_suffix += "[]";
                }
                info = std::meta::remove_extent(info);
            }
            return name_of(info) + array_suffix;
        }

        std::string prefix;
        if (std::meta::is_const_type(info)) {
            prefix += "const ";
        }
        if (std::meta::is_volatile_type(info)) {
            prefix += "volatile ";
        }
        info = std::meta::remove_cv(info);

        if (std::meta::is_pointer_type(info)) {
            std::meta::info pointee = std::meta::remove_pointer(info);
            std::string ptr = "*";
            if (!prefix.empty()) {
                prefix.pop_back();
                ptr += " " + prefix;
            }
            if (std::meta::is_function_type(pointee)) {
                std::string params = "(";
                bool is_first = true;
                for (std::meta::info p : std::meta::parameters_of(pointee)) {
                    if (!is_first) {
                        params += ", ";
                    }
                    is_first = false;
                    params += name_of(p);
                }
                params += ")";
                if (std::meta::is_noexcept(pointee)) {
                    params += " noexcept";
                }
                return name_of(std::meta::return_type_of(pointee)) + "(" + ptr + ")" + params;
            }
            return name_of(pointee) + ptr;
        }
        if (std::meta::is_member_object_pointer_type(info) || std::meta::is_member_function_pointer_type(info)) {
            return prefix + std::string(std::meta::display_string_of(info));
        }
        if (std::meta::is_function_type(info)) {
            std::string params_str = "(";
            bool is_first = true;
            for (std::meta::info param_type : std::meta::parameters_of(info)) {
                if (!is_first) {
                    params_str += ", ";
                }
                is_first = false;
                params_str += name_of(param_type);
            }
            params_str += ")";
            if (std::meta::is_noexcept(info)) {
                params_str += " noexcept";
            }
            return name_of(std::meta::return_type_of(info)) + params_str;
        }
        if (std::meta::has_template_arguments(info)) {
            std::string temparg_str = "<";
            bool is_first = true;
            for (std::meta::info temparg : std::meta::template_arguments_of(info)) {
                if (!is_first) {
                    temparg_str += ", ";
                }
                is_first = false;
                temparg_str += name_of(temparg);
            }
            temparg_str += ">";
            return prefix + name_of(std::meta::template_of(info)) + temparg_str;
        }
        if (std::meta::is_class_type(info)) {
            std::string class_str = prefix;
            if (std::meta::has_identifier(info)) {
                class_str += std::string(std::meta::identifier_of(info));
            } else {
                class_str += std::string(std::meta::display_string_of(info));
            }

            class_str += " {";
            bool is_first = true;
            for (std::meta::info m :
                 std::meta::nonstatic_data_members_of(info, std::meta::access_context::unchecked())) {
                if (!std::meta::has_identifier(m)) {
                    continue;
                }
                if (!is_first) {
                    class_str += ", ";
                }
                is_first = false;
                class_str += ".";
                class_str += std::meta::identifier_of(m);
                class_str += "=";
                class_str += name_of(std::meta::type_of(m));
            }
            return class_str += "}";
        }
        if (std::meta::has_identifier(info)) {
            return prefix + std::string(std::meta::identifier_of(info));
        }

        if (info == ^^void) {
            return prefix + "void";
        }
        if (info == ^^decltype(nullptr)) {
            return prefix + "std::nullptr_t";
        }
        if (info == ^^decltype(^^::)) {
            return prefix + "std::meta::info";
        }
        if (info == ^^bool) {
            return prefix + "bool";
        }
        if (info == ^^char) {
            return prefix + "char";
        }
        if (info == ^^signed char) {
            return prefix + "signed char";
        }
        if (info == ^^unsigned char) {
            return prefix + "unsigned char";
        }
        if (info == ^^wchar_t) {
            return prefix + "wchar_t";
        }
        if (info == ^^char8_t) {
            return prefix + "char8_t";
        }
        if (info == ^^char16_t) {
            return prefix + "char16_t";
        }
        if (info == ^^char32_t) {
            return prefix + "char32_t";
        }
        if (info == ^^short) {
            return prefix + "short";
        }
        if (info == ^^unsigned short) {
            return prefix + "unsigned short";
        }
        if (info == ^^int) {
            return prefix + "int";
        }
        if (info == ^^unsigned int) {
            return prefix + "unsigned int";
        }
        if (info == ^^long) {
            return prefix + "long";
        }
        if (info == ^^unsigned long) {
            return prefix + "unsigned long";
        }
        if (info == ^^long long) {
            return prefix + "long long";
        }
        if (info == ^^unsigned long long) {
            return prefix + "unsigned long long";
        }
#ifdef __SIZEOF_INT128__
        if (info == ^^__int128) {
            return prefix + "__int128";
        }
        if (info == ^^unsigned __int128) {
            return prefix + "unsigned __int128";
        }
#endif
        if (info == ^^float) {
            return prefix + "float";
        }
        if (info == ^^double) {
            return prefix + "double";
        }
        if (info == ^^long double) {
            return prefix + "long double";
        }
#ifdef __STDCPP_FLOAT16_T__
        if (info == ^^decltype(0.0f16)) {
            return prefix + "std::float16_t";
        }
#endif
#ifdef __STDCPP_FLOAT32_T__
        if (info == ^^decltype(0.0f32)) {
            return prefix + "std::float32_t";
        }
#endif
#ifdef __STDCPP_FLOAT64_T__
        if (info == ^^decltype(0.0f64)) {
            return prefix + "std::float64_t";
        }
#endif
#ifdef __STDCPP_FLOAT128_T__
        if (info == ^^decltype(0.0f128)) {
            return prefix + "std::float128_t";
        }
#endif
#ifdef __STDCPP_BFLOAT16_T__
        if (info == ^^decltype(0.0bf16)) {
            return prefix + "std::bfloat16_t";
        }
#endif

        return prefix + std::string(std::meta::display_string_of(info));
    }

} // namespace hp::meta