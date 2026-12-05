#pragma once

#include <cstddef>
#include <cstdint>
#include <functional>
#include <iterator>
#include <stdexcept>
#include <type_traits>
#include <vector>

namespace sorting
{
struct IdentityKey
{
    template<typename T>
    const T& operator()(const T& value) const
    {
        return value;
    }
};
template<typename Iterator, typename KeyFunction = IdentityKey>
void pigeonhole_sort(Iterator first, Iterator last,
                     KeyFunction key = KeyFunction{},
                     std::size_t max_buckets = 1'000'000)
{
    using Traits = std::iterator_traits<Iterator>;
    using Value = typename Traits::value_type;
    using Key = std::decay_t<std::invoke_result_t<KeyFunction, const Value&>>;
    static_assert(std::is_base_of_v<std::forward_iterator_tag,
                                   typename Traits::iterator_category>,
                  "Pigeonhole sort requires forward iterators");
    static_assert(std::is_integral_v<Key>, "Pigeonhole sort requires integral keys");
    static_assert(sizeof(Key) <= sizeof(std::uintmax_t), "Key is too wide");

    if (max_buckets == 0)
        throw std::invalid_argument("Bucket limit must be positive");
    if (first == last)
        return;

    Key minimum = std::invoke(key, *first);
    Key maximum = minimum;
    for (auto it = first; it != last; ++it)
    {
        const Key value = std::invoke(key, *it);
        if (value < minimum)
            minimum = value;
        if (maximum < value)
            maximum = value;
    }

    const auto distance = static_cast<std::uintmax_t>(maximum)
                        - static_cast<std::uintmax_t>(minimum);
    if (distance >= max_buckets)
        throw std::length_error("Key range exceeds bucket limit");

    std::vector<std::vector<Value>> buckets(static_cast<std::size_t>(distance) + 1);
    for (auto it = first; it != last; ++it)
    {
        const auto index = static_cast<std::uintmax_t>(std::invoke(key, *it))
                         - static_cast<std::uintmax_t>(minimum);
        buckets[static_cast<std::size_t>(index)].push_back(*it);
    }

    auto output = first;
    for (const auto& bucket : buckets)
        for (const auto& value : bucket)
        {
            *output = value;
            ++output;
        }
}
}
