#pragma once

#include "hp/type/vector.hpp"

#include <algorithm>
#include <concepts>
#include <cstddef>
#include <initializer_list>
#include <stdexcept>
#include <utility>
#include <vector>

namespace hp {

    template <typename Key, typename Value>
    class flat_map {
      public:
        // ----- Member Types
        using key_type = Key;
        using mapped_type = Value;
        using value_type = std::pair<const Key, Value>;
        using size_type = std::size_t;
        using difference_type = std::ptrdiff_t;

        using reference = std::pair<const Key &, Value &>;
        using const_reference = std::pair<const Key &, const Value &>;

      private:
        hp::vector<Key> keys_;
        hp::vector<Value> values_;

        template <typename K>
        constexpr Value &get_or_insert(K &&key) {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i] == key) {
                    return values_[i];
                }
            }

            keys_.push_back(std::forward<K>(key));
            try {
                values_.push_back(Value{});
            } catch (...) {
                keys_.pop_back();
                throw;
            }
            return values_.back();
        }

      public:
        // ----- Constructors
        constexpr flat_map() noexcept(noexcept(hp::vector<Key>{}) && noexcept(hp::vector<Value>{})) = default;
        constexpr flat_map(std::vector<Key> keys, std::vector<Value> values) {
            if (keys.size() != values.size()) {
                throw std::invalid_argument("hp::flat_map: vectors must have the same size");
            }

            reserve(keys.size());
            for (std::size_t i = 0; i < keys.size(); ++i) {
                insert_or_assign(std::move(keys[i]), std::move(values[i]));
            }
        }
        constexpr flat_map(hp::vector<Key> keys, hp::vector<Value> values) {
            if (keys.size() != values.size()) {
                throw std::invalid_argument("hp::flat_map: vectors must have the same size");
            }

            reserve(keys.size());
            for (std::size_t i = 0; i < keys.size(); ++i) {
                insert_or_assign(std::move(keys[i]), std::move(values[i]));
            }
        }
        constexpr flat_map(std::initializer_list<std::pair<Key, Value>> init) {
            reserve(init.size());
            for (const auto &[k, v] : init) {
                insert_or_assign(k, v);
            }
        }

        // ----- Operators
        constexpr Value &operator[](const Key &key) {
            return get_or_insert(key);
        }

        constexpr Value &operator[](Key &&key) {
            return get_or_insert(std::move(key));
        }

        [[nodiscard]] friend constexpr bool operator==(const flat_map &lhs, const flat_map &rhs) {
            return lhs.keys_ == rhs.keys_ && lhs.values_ == rhs.values_;
        }

        constexpr void swap(flat_map &other) noexcept(noexcept(keys_.swap(other.keys_)) && noexcept(values_.swap(other.values_))) {
            keys_.swap(other.keys_);
            values_.swap(other.values_);
        }

        friend constexpr void swap(flat_map &a, flat_map &b) noexcept(noexcept(a.swap(b))) {
            a.swap(b);
        }

        // ----- Element Access
        constexpr Value &at(const Key &key) {
            if (Value *v = find(key)) {
                return *v;
            }
            throw std::out_of_range("hp::flat_map::at: key not found");
        }

        constexpr const Value &at(const Key &key) const {
            if (const Value *v = find(key)) {
                return *v;
            }
            throw std::out_of_range("hp::flat_map::at: key not found");
        }

        [[nodiscard]] constexpr Value *find(const Key &key) noexcept {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i] == key) {
                    return &values_[i];
                }
            }
            return nullptr;
        }

        [[nodiscard]] constexpr const Value *find(const Key &key) const noexcept {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i] == key) {
                    return &values_[i];
                }
            }
            return nullptr;
        }

        [[nodiscard]] constexpr bool contains(const Key &key) const noexcept(noexcept(find(key))) {
            return find(key) != nullptr;
        }

        template <typename U>
        [[nodiscard]] constexpr Value value_or(const Key &key, U &&default_val) const {
            if (const Value *v = find(key)) {
                return *v;
            }
            return static_cast<Value>(std::forward<U>(default_val));
        }

        [[nodiscard]] constexpr const hp::vector<Key> &keys() const noexcept {
            return keys_;
        }

        [[nodiscard]] constexpr const hp::vector<Value> &values() const noexcept {
            return values_;
        }

        // ----- Size & Capacity
        [[nodiscard]] constexpr std::size_t max_size() const noexcept {
            return std::min(keys_.max_size(), values_.max_size());
        }

        template <std::unsigned_integral N = std::size_t>
        [[nodiscard]] constexpr N size() const noexcept {
            return static_cast<N>(keys_.size());
        }

        [[nodiscard]] constexpr bool empty() const noexcept {
            return size() == 0;
        }

        [[nodiscard]] constexpr std::size_t capacity() const noexcept {
            return std::min(keys_.capacity(), values_.capacity());
        }

        constexpr void clear() noexcept {
            keys_.clear();
            values_.clear();
        }

        constexpr void reserve(std::size_t n) {
            keys_.reserve(n);
            values_.reserve(n);
        }

        constexpr void shrink_to_fit() {
            keys_.shrink_to_fit();
            values_.shrink_to_fit();
        }

        // ----- Modifiers
        constexpr bool erase(const Key &key) {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i] == key) {
                    keys_.erase(i);
                    values_.erase(i);
                    return true;
                }
            }
            return false;
        }

        template <typename Predicate>
        constexpr bool erase_if(const Key &key, Predicate pred) {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i] == key) {
                    if (pred(std::as_const(values_[i]))) {
                        keys_.erase(i);
                        values_.erase(i);
                        return true;
                    }
                    return false;
                }
            }
            return false;
        }

        template <typename Predicate>
        constexpr bool erase_if(Predicate pred) {
            bool erased = false;
            for (std::size_t i = 0; i < keys_.size();) {
                if (pred(std::as_const(keys_[i]), values_[i])) {
                    keys_.erase(i);
                    values_.erase(i);
                    erased = true;
                } else {
                    ++i;
                }
            }
            return erased;
        }

        template <typename K, typename... Args>
        constexpr std::pair<Value *, bool> try_emplace(K &&key, Args &&...args) {
            if (Value *existing = find(key)) {
                return {existing, false};
            }
            keys_.push_back(std::forward<K>(key));
            try {
                values_.emplace_back(std::forward<Args>(args)...);
            } catch (...) {
                keys_.pop_back();
                throw;
            }
            return {&values_.back(), true};
        }

        template <typename K, typename V>
        constexpr std::pair<Value *, bool> insert_or_assign(K &&key, V &&val) {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                if (keys_[i] == key) {
                    values_[i] = std::forward<V>(val);
                    return {&values_[i], false};
                }
            }

            keys_.push_back(std::forward<K>(key));
            try {
                values_.push_back(std::forward<V>(val));
            } catch (...) {
                keys_.pop_back();
                throw;
            }
            return {&values_.back(), true};
        }

        template <typename Func>
        constexpr void for_each(Func &&func) noexcept {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                func(std::as_const(keys_[i]), values_[i]);
            }
        }

        template <typename Func>
        constexpr void for_each(Func &&func) const noexcept {
            for (std::size_t i = 0; i < keys_.size(); ++i) {
                func(std::as_const(keys_[i]), std::as_const(values_[i]));
            }
        }

        constexpr void merge(flat_map &source) {
            if (this == &source) {
                return;
            }

            for (std::size_t i = 0; i < source.keys_.size();) {
                if (!contains(source.keys_[i])) {
                    keys_.push_back(std::move(source.keys_[i]));
                    try {
                        values_.push_back(std::move(source.values_[i]));
                    } catch (...) {
                        keys_.pop_back();
                        throw;
                    }
                    source.keys_.erase(i);
                    source.values_.erase(i);
                } else {
                    ++i;
                }
            }
        }

        constexpr void merge(flat_map &&source) {
            merge(source);
        }
    };
} // namespace hp