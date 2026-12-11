#pragma once

#include <cstddef>
#include <iterator>
#include <ostream>
#include <type_traits>
#include <utility>
#include <vector>

namespace graph
{
namespace detail
{
enum class Iteration { vertices, edges, incident_edges, adjacent_vertices };
}

template<class T>
class DirectedGraph
{
public:
    using value_type = T;
    using size_type = std::size_t;
    using edge_type = std::pair<T, T>;

private:
    using matrix_value_type = signed char;
    using matrix_type = std::vector<std::vector<matrix_value_type>>;

    std::vector<T> vertices_;
    matrix_type incidence_;

    size_type vertex_index(const T& value) const;
    size_type find_edge(size_type from, size_type to) const;
    edge_type edge_at(size_type column) const;

    template<bool IsConst, detail::Iteration Kind>
    class BasicIterator
    {
        using Graph = std::conditional_t<IsConst, const DirectedGraph, DirectedGraph>;
        Graph* graph_ = nullptr;
        size_type position_ = 0;
        size_type owner_ = 0;

        template<bool, detail::Iteration> friend class BasicIterator;
        friend class DirectedGraph;
        bool matches(size_type position) const;
        void seek_forward();
        BasicIterator(Graph* graph, size_type position, size_type owner = 0);

    public:
        using iterator_category = std::bidirectional_iterator_tag;
        using difference_type = std::ptrdiff_t;
        static constexpr bool yields_edge = Kind == detail::Iteration::edges || Kind == detail::Iteration::incident_edges;
        using value_type = std::conditional_t<yields_edge, edge_type, T>;
        using reference = std::conditional_t<yields_edge, edge_type,
                            std::conditional_t<IsConst, const T&, T&>>;
        using pointer = std::conditional_t<yields_edge, void,
                          std::conditional_t<IsConst, const T*, T*>>;

        BasicIterator();
        template<bool C = IsConst, std::enable_if_t<C, int> = 0>
        BasicIterator(const BasicIterator<false, Kind>& other);
        reference operator*() const;
        pointer operator->() const;
        BasicIterator& operator++();
        BasicIterator operator++(int);
        BasicIterator& operator--();
        BasicIterator operator--(int);
        bool operator==(const BasicIterator& other) const;
        bool operator!=(const BasicIterator& other) const;
    };

public:
    using iterator = BasicIterator<false, detail::Iteration::vertices>;
    using const_iterator = BasicIterator<true, detail::Iteration::vertices>;
    using reverse_iterator = std::reverse_iterator<iterator>;
    using const_reverse_iterator = std::reverse_iterator<const_iterator>;
    using edge_iterator = BasicIterator<false, detail::Iteration::edges>;
    using const_edge_iterator = BasicIterator<true, detail::Iteration::edges>;
    using reverse_edge_iterator = std::reverse_iterator<edge_iterator>;
    using const_reverse_edge_iterator = std::reverse_iterator<const_edge_iterator>;
    using incident_iterator = BasicIterator<false, detail::Iteration::incident_edges>;
    using const_incident_iterator = BasicIterator<true, detail::Iteration::incident_edges>;
    using reverse_incident_iterator = std::reverse_iterator<incident_iterator>;
    using const_reverse_incident_iterator = std::reverse_iterator<const_incident_iterator>;
    using adjacent_iterator = BasicIterator<false, detail::Iteration::adjacent_vertices>;
    using const_adjacent_iterator = BasicIterator<true, detail::Iteration::adjacent_vertices>;
    using reverse_adjacent_iterator = std::reverse_iterator<adjacent_iterator>;
    using const_reverse_adjacent_iterator = std::reverse_iterator<const_adjacent_iterator>;

    DirectedGraph();
    DirectedGraph(const DirectedGraph&);
    DirectedGraph& operator=(const DirectedGraph&);
    ~DirectedGraph();

    bool empty() const noexcept;
    size_type vertex_count() const noexcept;
    size_type edge_count() const noexcept;
    bool contains_vertex(const T& value) const;
    bool contains_edge(const T& from, const T& to) const;
    size_type degree(const T& value) const;
    size_type degree(const edge_type& edge) const;
    bool add_vertex(const T& value);
    bool add_edge(const T& from, const T& to);
    bool remove_edge(const T& from, const T& to);
    bool remove_vertex(const T& value);
    void clear() noexcept;
    void print_incidence_matrix(std::ostream& out) const;

    iterator begin(); iterator end();
    const_iterator begin() const; const_iterator end() const;
    const_iterator cbegin() const; const_iterator cend() const;
    reverse_iterator rbegin(); reverse_iterator rend();
    const_reverse_iterator rbegin() const; const_reverse_iterator rend() const;
    const_reverse_iterator crbegin() const; const_reverse_iterator crend() const;

    edge_iterator edges_begin(); edge_iterator edges_end();
    const_edge_iterator edges_cbegin() const; const_edge_iterator edges_cend() const;
    reverse_edge_iterator edges_rbegin(); reverse_edge_iterator edges_rend();
    const_reverse_edge_iterator edges_crbegin() const; const_reverse_edge_iterator edges_crend() const;
    incident_iterator incident_begin(const T& value); incident_iterator incident_end(const T& value);
    const_incident_iterator incident_cbegin(const T& value) const;
    const_incident_iterator incident_cend(const T& value) const;
    reverse_incident_iterator incident_rbegin(const T& value);
    reverse_incident_iterator incident_rend(const T& value);
    const_reverse_incident_iterator incident_crbegin(const T& value) const;
    const_reverse_incident_iterator incident_crend(const T& value) const;
    adjacent_iterator adjacent_begin(const T& value); adjacent_iterator adjacent_end(const T& value);
    const_adjacent_iterator adjacent_cbegin(const T& value) const;
    const_adjacent_iterator adjacent_cend(const T& value) const;
    reverse_adjacent_iterator adjacent_rbegin(const T& value);
    reverse_adjacent_iterator adjacent_rend(const T& value);
    const_reverse_adjacent_iterator adjacent_crbegin(const T& value) const;
    const_reverse_adjacent_iterator adjacent_crend(const T& value) const;

    iterator erase(iterator position);
    edge_iterator erase(edge_iterator position);

    template<class U> friend bool operator==(const DirectedGraph<U>&, const DirectedGraph<U>&);
    template<class U> friend bool operator!=(const DirectedGraph<U>&, const DirectedGraph<U>&);
    template<class U> friend bool operator<(const DirectedGraph<U>&, const DirectedGraph<U>&);
    template<class U> friend bool operator>(const DirectedGraph<U>&, const DirectedGraph<U>&);
    template<class U> friend bool operator<=(const DirectedGraph<U>&, const DirectedGraph<U>&);
    template<class U> friend bool operator>=(const DirectedGraph<U>&, const DirectedGraph<U>&);
    template<class U> friend std::ostream& operator<<(std::ostream&, const DirectedGraph<U>&);
};
}

// Definitions are included because arbitrary T specializations must be visible
// in the translation unit that instantiates this template.
#include "../src/DirectedGraph.tpp"
