#pragma once

#include <cstddef>

namespace sorting
{
class IdentityKey
{
public:
    template<typename T>
    const T& operator()(const T& value) const;
};

template<typename Iterator, typename KeyFunction = IdentityKey>
void pigeonhole_sort(Iterator first, Iterator last,
                     KeyFunction key = KeyFunction{},
                     std::size_t max_buckets = 1'000'000);
}

#include "../../src/PigeonholeSort.tpp"
