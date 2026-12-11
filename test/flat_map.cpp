#include "hp/type/flat_map.hpp"

#include <cassert>
#include <iostream>
#include <utility>
#include <vector>

constexpr bool test_flat_map_constexpr() {
    hp::flat_map<int, int> empty_map;
    if (!empty_map.empty())
        return __LINE__;
    if (empty_map.size() != 0)
        return __LINE__;

    hp::flat_map<int, int> m{{1, 10}, {2, 20}, {1, 99}};
    if (m.size() != 2)
        return __LINE__;
    if (m.empty())
        return __LINE__;
    if (!m.contains(1))
        return __LINE__;
    if (!m.contains(2))
        return __LINE__;
    if (m.contains(3))
        return __LINE__;
    if (m.at(1) != 99)
        return __LINE__;
    if (m.at(2) != 20)
        return __LINE__;
    if (*m.find(1) != 99)
        return __LINE__;
    if (m.find(999) != nullptr)
        return __LINE__;
    if (m.value_or(1, 0) != 99)
        return __LINE__;
    if (m.value_or(50, 777) != 777)
        return __LINE__;
    if (m.size() != 2)
        return __LINE__;

    m[3] = 30;
    int key_four = 4;
    m[key_four] = 40;
    if (m.size() != 4)
        return __LINE__;
    if (m[3] != 30)
        return __LINE__;
    if (m[key_four] != 40)
        return __LINE__;

    const auto &cm = m;
    if (!cm.contains(4))
        return __LINE__;
    if (*cm.find(3) != 30)
        return __LINE__;
    if (cm.find(999) != nullptr)
        return __LINE__;
    if (cm.at(4) != 40)
        return __LINE__;
    if (cm.value_or(999, 123) != 123)
        return __LINE__;
    if (cm.keys().size() != 4)
        return __LINE__;
    if (cm.values().size() != 4)
        return __LINE__;

    auto [p3, ins3] = m.insert_or_assign(5, 55);
    if (ins3)
        return __LINE__;
    if (*p3 != 55)
        return __LINE__;

    auto [p4, ins4] = m.insert_or_assign(6, 60);
    if (!ins4)
        return __LINE__;
    if (*p4 != 60)
        return __LINE__;

    if (m.erase(999))
        return __LINE__;
    if (!m.erase(6))
        return __LINE__;
    if (m.contains(6))
        return __LINE__;
    if (m.size() != 5)
        return __LINE__;

    if (m.erase_if(1, [](int v) { return v < 50; }))
        return __LINE__;
    if (!m.erase_if(1, [](int v) { return v == 99; }))
        return __LINE__;
    if (m.contains(1))
        return __LINE__;

    m.insert_or_assign(7, -10);
    m.insert_or_assign(8, -20);
    if (!m.erase_if([](const int &, int v) { return v < 0; }))
        return __LINE__;
    if (m.contains(7))
        return __LINE__;
    if (m.contains(8))
        return __LINE__;
    if (m.erase_if([](const int &, int v) { return v < 0; }))
        return __LINE__;

    m.for_each([](const int &, int &v) { v += 1; });
    if (m.at(2) != 21)
        return __LINE__;
    if (m.at(3) != 31)
        return __LINE__;
    if (m.at(4) != 41)
        return __LINE__;
    if (m.at(5) != 56)
        return __LINE__;

    int sum = 0;
    cm.for_each([&sum](const int &, const int &v) { sum += v; });
    if (sum != 149)
        return __LINE__;

    hp::flat_map<int, int> other{{2, 999}, {10, 100}};
    m.merge(m);
    if (m.size() != 4)
        return __LINE__;
    m.merge(other);
    if (m.size() != 5)
        return __LINE__;
    if (m.at(2) != 21)
        return __LINE__;
    if (m.at(10) != 100)
        return __LINE__;
    if (other.size() != 1)
        return __LINE__;
    if (other.at(2) != 999)
        return __LINE__;

    hp::flat_map<int, int> copy = m;
    if (!(m == copy))
        return __LINE__;
    swap(m, other);
    if (m.size() != 1)
        return __LINE__;
    if (other.size() != 5)
        return __LINE__;

    m.reserve(32);
    if (m.capacity() < 32)
        return __LINE__;
    m.shrink_to_fit();
    if (m.capacity() != m.size())
        return __LINE__;

    m.clear();
    if (!m.empty())
        return __LINE__;
    if (m.size() != 0)
        return __LINE__;

    hp::vector<int> vk;
    vk.push_back(1);
    vk.push_back(2);
    hp::vector<int> vv;
    vv.push_back(100);
    vv.push_back(200);
    hp::flat_map<int, int> from_hp(std::move(vk), std::move(vv));
    if (from_hp.size() != 2)
        return __LINE__;
    if (from_hp.at(2) != 200)
        return __LINE__;

    std::vector<int> sk{3, 4};
    std::vector<int> sv{300, 400};
    hp::flat_map<int, int> from_std(sk, sv);
    if (from_std.size() != 2)
        return __LINE__;
    if (from_std.at(4) != 400)
        return __LINE__;

    return true;
}

static_assert(test_flat_map_constexpr());
static_assert(hp::flat_map<int, int>{}.empty());
static_assert(hp::flat_map<int, int>{}.size() == 0);
static_assert(hp::flat_map<int, int>{{1, 10}, {2, 20}}.size() == 2);
static_assert(hp::flat_map<int, int>{{1, 10}, {1, 99}}.size() == 1);
static_assert(hp::flat_map<int, int>{{1, 10}, {1, 99}}.at(1) == 99);
static_assert(hp::flat_map<int, int>{{1, 10}, {2, 20}}.contains(2));
static_assert(!hp::flat_map<int, int>{{1, 10}, {2, 20}}.contains(3));
static_assert(hp::flat_map<int, int>{{1, 10}, {2, 20}}.find(3) == nullptr);
static_assert(*hp::flat_map<int, int>{{1, 10}, {2, 20}}.find(2) == 20);
static_assert(hp::flat_map<int, int>{{1, 10}}.value_or(1, 50) == 10);
static_assert(hp::flat_map<int, int>{{1, 10}}.value_or(9, 50) == 50);
static_assert(hp::flat_map<int, int>{{1, 10}, {2, 20}} == hp::flat_map<int, int>{{1, 10}, {2, 20}});
static_assert(!(hp::flat_map<int, int>{{1, 10}} == hp::flat_map<int, int>{{1, 20}}));
static_assert(hp::flat_map<int, int>{{1, 10}}.keys().size() == 1);
static_assert(hp::flat_map<int, int>{{1, 10}}.values().size() == 1);
static_assert(hp::flat_map<int, int>{{1, 10}}.max_size() > 0);
static_assert(noexcept(hp::flat_map<int, int>{}.empty()));
static_assert(noexcept(hp::flat_map<int, int>{}.size()));
static_assert(noexcept(hp::flat_map<int, int>{}.clear()));
static_assert(noexcept(hp::flat_map<int, int>{}.capacity()));
static_assert(noexcept(hp::flat_map<int, int>{}.max_size()));
static_assert(noexcept(hp::flat_map<int, int>{}.keys()));
static_assert(noexcept(hp::flat_map<int, int>{}.values()));
static_assert(noexcept(hp::flat_map<int, int>{}.find(1)));
static_assert(noexcept(hp::flat_map<int, int>{}.contains(1)));

int main() {
    hp::flat_map<std::string, int> m{{"hp", 100}, {"mp", 50}, {"hp", 120}};
    m["xp"] = 500;
    m.try_emplace("hp", 999);
    m.insert_or_assign("mp", 75);

    m.for_each([](const std::string &k, int &v) {
        std::cout << k << " = " << v << '\n';
    });

    m.erase_if([](const std::string &, int v) { return v < 100; });
    assert(m.size() == 2 && m.contains("hp") && !m.contains("mp"));
    std::cout << "OK (size: " << m.size() << ")\n";
}