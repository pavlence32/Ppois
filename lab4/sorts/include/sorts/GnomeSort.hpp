#pragma once

#include <functional>

namespace sorting
{
template<typename Iterator, typename Compare = std::less<>>
void gnome_sort(Iterator first, Iterator last, Compare compare = Compare{});
}

#include "../../src/GnomeSort.tpp"
