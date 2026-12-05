#include "model/Student.hpp"
#include "sorting/GnomeSort.hpp"
#include "sorting/PigeonholeSort.hpp"

#include <catch2/catch_test_macros.hpp>

#include <algorithm>
#include <array>
#include <cstdint>
#include <forward_list>
#include <limits>
#include <list>
#include <memory>
#include <random>
#include <string>
#include <vector>

TEST_CASE("Both algorithms handle boundary cases and common input orders")
{
    const std::vector<std::vector<int>> cases = {
        {}, {42}, {1, 2, 3}, {5, 4, 3, 2, 1}, {7, 7, 7},
        {-1, -8, -3}, {0, -3, 5, -3, 0, 2}, {2, 1}, {1, 2}
    };
    for (const auto& values : cases)
    {
        auto expected = values;
        std::stable_sort(expected.begin(), expected.end());
        auto gnome = values;
        auto pigeonhole = values;
        sorting::gnome_sort(gnome.begin(), gnome.end());
        sorting::pigeonhole_sort(pigeonhole.begin(), pigeonhole.end());
        REQUIRE(gnome == expected);
        REQUIRE(pigeonhole == expected);
    }
}

TEST_CASE("Both algorithms agree with the standard library on random data")
{
    std::mt19937 engine(42);
    std::uniform_int_distribution<int> distribution(-100, 100);
    for (int size = 0; size <= 100; ++size)
    {
        std::vector<int> values(size);
        for (auto& value : values)
            value = distribution(engine);
        auto expected = values;
        auto pigeonhole = values;
        std::stable_sort(expected.begin(), expected.end());
        sorting::gnome_sort(values.begin(), values.end());
        sorting::pigeonhole_sort(pigeonhole.begin(), pigeonhole.end());
        REQUIRE(values == expected);
        REQUIRE(pigeonhole == expected);
    }
}

TEST_CASE("Sorts support C arrays, std array and subranges")
{
    int gnome[] = {99, 3, -1, 2, 88};
    int pigeonhole[] = {99, 3, -1, 2, 88};
    const std::array<int, 5> expected = {99, -1, 2, 3, 88};
    sorting::gnome_sort(gnome + 1, gnome + 4);
    sorting::pigeonhole_sort(pigeonhole + 1, pigeonhole + 4);
    REQUIRE(std::equal(std::begin(gnome), std::end(gnome), expected.begin()));
    REQUIRE(std::equal(std::begin(pigeonhole), std::end(pigeonhole), expected.begin()));

    std::array<int, 4> values = {4, 1, 3, 2};
    sorting::gnome_sort(values.begin(), values.end());
    REQUIRE(values == std::array<int, 4>{1, 2, 3, 4});
    std::reverse(values.begin(), values.end());
    sorting::pigeonhole_sort(values.begin(), values.end());
    REQUIRE(values == std::array<int, 4>{1, 2, 3, 4});
}

TEST_CASE("Student sorting is stable and supports custom comparison and keys")
{
    const std::vector<Student> original = {
        Student("Anna", 21), Student("Ivan", 18),
        Student("Maria", 20), Student("Pavel", 18)
    };
    auto expected = original;
    const auto compare = [](const Student& a, const Student& b) { return a.age() < b.age(); };
    std::stable_sort(expected.begin(), expected.end(), compare);
    auto gnome = original;
    auto pigeonhole = original;
    sorting::gnome_sort(gnome.begin(), gnome.end(), compare);
    sorting::pigeonhole_sort(pigeonhole.begin(), pigeonhole.end(), &Student::age);
    REQUIRE(gnome == expected);
    REQUIRE(pigeonhole == expected);

    sorting::pigeonhole_sort(pigeonhole.begin(), pigeonhole.end(),
                            [](const Student& s) { return -s.age(); });
    REQUIRE(pigeonhole == std::vector<Student>{original[0], original[2], original[1], original[3]});
}

TEST_CASE("Gnome sort supports strings, doubles, descending order and lists")
{
    std::vector<std::string> words = {"pear", "apple", "banana"};
    sorting::gnome_sort(words.begin(), words.end());
    REQUIRE(words == std::vector<std::string>{"apple", "banana", "pear"});
    std::list<double> numbers = {1.5, -2.1, 7.0, 1.5};
    sorting::gnome_sort(numbers.begin(), numbers.end(), std::greater<>{});
    REQUIRE(numbers == std::list<double>{7.0, 1.5, 1.5, -2.1});
}

TEST_CASE("Gnome sort supports move-only values")
{
    std::vector<std::unique_ptr<int>> values;
    values.push_back(std::make_unique<int>(3));
    values.push_back(std::make_unique<int>(1));
    values.push_back(std::make_unique<int>(2));
    sorting::gnome_sort(values.begin(), values.end(),
                       [](const auto& a, const auto& b) { return *a < *b; });
    REQUIRE(*values[0] == 1);
    REQUIRE(*values[1] == 2);
    REQUIRE(*values[2] == 3);
}

TEST_CASE("Pigeonhole sort supports forward iterators and projected string keys")
{
    std::forward_list<std::string> words = {"bbb", "a", "cc", "d"};
    sorting::pigeonhole_sort(words.begin(), words.end(),
                            [](const std::string& word) { return word.size(); });
    REQUIRE(words == std::forward_list<std::string>{"a", "d", "cc", "bbb"});
}

TEST_CASE("Pigeonhole sort safely handles extreme signed and unsigned keys")
{
    using Signed = std::int64_t;
    using Unsigned = std::uint64_t;
    const auto low = std::numeric_limits<Signed>::min();
    const auto high = std::numeric_limits<Signed>::max();
    for (const auto base : {low, high - 2})
    {
        std::vector<Signed> values = {base + 2, base, base + 1};
        sorting::pigeonhole_sort(values.begin(), values.end());
        REQUIRE(values == std::vector<Signed>{base, base + 1, base + 2});
    }
    const auto top = std::numeric_limits<Unsigned>::max();
    std::vector<Unsigned> values = {top, top - 2, top - 1};
    sorting::pigeonhole_sort(values.begin(), values.end());
    REQUIRE(values == std::vector<Unsigned>{top - 2, top - 1, top});

    std::vector<Signed> wide = {high, low};
    REQUIRE_THROWS_AS(sorting::pigeonhole_sort(wide.begin(), wide.end()), std::length_error);
    REQUIRE(wide == std::vector<Signed>{high, low});
    std::vector<Unsigned> wide_unsigned = {top, 0};
    REQUIRE_THROWS_AS(sorting::pigeonhole_sort(wide_unsigned.begin(), wide_unsigned.end()),
                      std::length_error);
}

TEST_CASE("Pigeonhole sort validates bucket limits before modifying the input")
{
    std::vector<int> values = {3, 1};
    REQUIRE_THROWS_AS(sorting::pigeonhole_sort(values.begin(), values.end(),
                                              sorting::IdentityKey{}, 0), std::invalid_argument);
    REQUIRE_THROWS_AS(sorting::pigeonhole_sort(values.begin(), values.end(),
                                              sorting::IdentityKey{}, 2), std::length_error);
    REQUIRE(values == std::vector<int>{3, 1});
    sorting::pigeonhole_sort(values.begin(), values.end(), sorting::IdentityKey{}, 3);
    REQUIRE(values == std::vector<int>{1, 3});
}
