#pragma once

#include <algorithm>
#include <functional>
#include <iterator>
#include <type_traits>

namespace sorting
{
template<typename Iterator, typename Compare = std::less<>>
void gnome_sort(Iterator first, Iterator last, Compare compare = Compare{})
{
    using Category = typename std::iterator_traits<Iterator>::iterator_category;
    static_assert(std::is_base_of_v<std::bidirectional_iterator_tag, Category>,
                  "Gnome sort requires bidirectional iterators");

    if (first == last)
        return;

    auto current = std::next(first);
    while (current != last)
    {
        auto previous = std::prev(current);
        if (!compare(*current, *previous))
            ++current;
        else
        {
            std::iter_swap(current, previous);
            current = previous;
            if (current == first)
                ++current;
        }
    }
}
}
