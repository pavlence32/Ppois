#pragma once

#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <string>

namespace graph
{
template<class T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::vertex_index(const T& value) const
{
    const auto it = std::find(vertices_.begin(), vertices_.end(), value);
    if (it == vertices_.end()) throw std::invalid_argument("Vertex is not in graph");
    return static_cast<size_type>(it - vertices_.begin());
}

template<class T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::edge_count() const noexcept
{ return incidence_.empty() ? 0 : incidence_.front().size(); }

template<class T>
typename DirectedGraph<T>::size_type
DirectedGraph<T>::find_edge(size_type from, size_type to) const
{
    for (size_type col = 0; col < edge_count(); ++col)
        if (incidence_[from][col] == -1 && incidence_[to][col] == 1) return col;
    return edge_count();
}

template<class T>
typename DirectedGraph<T>::edge_type DirectedGraph<T>::edge_at(size_type col) const
{
    size_type from = vertices_.size(), to = vertices_.size();
    for (size_type row = 0; row < vertices_.size(); ++row)
    {
        if (incidence_[row][col] == -1) from = row;
        else if (incidence_[row][col] == 1) to = row;
    }
    return {vertices_.at(from), vertices_.at(to)};
}

template<class T>
template<bool IsConst, detail::Iteration Kind>
DirectedGraph<T>::BasicIterator<IsConst, Kind>::BasicIterator() = default;

template<class T>
template<bool IsConst, detail::Iteration Kind>
bool DirectedGraph<T>::BasicIterator<IsConst, Kind>::matches(size_type position) const
{
    if constexpr (Kind == detail::Iteration::incident_edges)
        return graph_->incidence_[owner_][position] != 0;
    if constexpr (Kind == detail::Iteration::adjacent_vertices)
        return graph_->find_edge(owner_, position) != graph_->edge_count();
    return true;
}

template<class T>
template<bool IsConst, detail::Iteration Kind>
void DirectedGraph<T>::BasicIterator<IsConst, Kind>::seek_forward()
{
    const auto limit = yields_edge ? graph_->edge_count() : graph_->vertex_count();
    while (position_ < limit && !matches(position_)) ++position_;
}

template<class T>
template<bool IsConst, detail::Iteration Kind>
DirectedGraph<T>::BasicIterator<IsConst, Kind>::BasicIterator(
    std::conditional_t<IsConst, const DirectedGraph<T>, DirectedGraph<T>>* graph,
    size_type position, size_type owner)
    : graph_(graph), position_(position), owner_(owner)
{ if (graph_) seek_forward(); }

template<class T>
template<bool IsConst, detail::Iteration Kind>
template<bool C, std::enable_if_t<C, int>>
DirectedGraph<T>::BasicIterator<IsConst, Kind>::BasicIterator(
    const typename DirectedGraph<T>::template BasicIterator<false, Kind>& other)
    : graph_(other.graph_), position_(other.position_), owner_(other.owner_) {}

template<class T>
template<bool IsConst, detail::Iteration Kind>
typename DirectedGraph<T>::template BasicIterator<IsConst, Kind>::reference
DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator*() const
{
    if constexpr (yields_edge) return graph_->edge_at(position_);
    else return graph_->vertices_[position_];
}

template<class T>
template<bool IsConst, detail::Iteration Kind>
typename DirectedGraph<T>::template BasicIterator<IsConst, Kind>::pointer
DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator->() const
{ if constexpr (!yields_edge) return &**this; }

template<class T>
template<bool IsConst, detail::Iteration Kind>
typename DirectedGraph<T>::template BasicIterator<IsConst, Kind>&
DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator++()
{ ++position_; seek_forward(); return *this; }

template<class T>
template<bool IsConst, detail::Iteration Kind>
typename DirectedGraph<T>::template BasicIterator<IsConst, Kind>
DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator++(int)
{ auto copy = *this; ++*this; return copy; }

template<class T>
template<bool IsConst, detail::Iteration Kind>
typename DirectedGraph<T>::template BasicIterator<IsConst, Kind>&
DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator--()
{
    if (!graph_ || position_ == 0) throw std::out_of_range("Cannot decrement begin iterator");
    auto previous = position_;
    while (previous > 0)
    {
        if (matches(--previous))
        {
            position_ = previous;
            return *this;
        }
    }
    throw std::out_of_range("Cannot decrement begin iterator");
}

template<class T>
template<bool IsConst, detail::Iteration Kind>
typename DirectedGraph<T>::template BasicIterator<IsConst, Kind>
DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator--(int)
{ auto copy = *this; --*this; return copy; }

template<class T>
template<bool IsConst, detail::Iteration Kind>
bool DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator==(
    const BasicIterator& other) const
{ return graph_ == other.graph_ && position_ == other.position_ && owner_ == other.owner_; }

template<class T>
template<bool IsConst, detail::Iteration Kind>
bool DirectedGraph<T>::BasicIterator<IsConst, Kind>::operator!=(
    const BasicIterator& other) const
{ return !(*this == other); }

template<class T> DirectedGraph<T>::DirectedGraph() = default;
template<class T> DirectedGraph<T>::DirectedGraph(const DirectedGraph&) = default;
template<class T> DirectedGraph<T>& DirectedGraph<T>::operator=(const DirectedGraph&) = default;
template<class T> DirectedGraph<T>::~DirectedGraph() = default;

template<class T> bool DirectedGraph<T>::empty() const noexcept { return vertices_.empty(); }
template<class T> typename DirectedGraph<T>::size_type DirectedGraph<T>::vertex_count() const noexcept { return vertices_.size(); }
template<class T> bool DirectedGraph<T>::contains_vertex(const T& value) const
{ return std::find(vertices_.begin(), vertices_.end(), value) != vertices_.end(); }
template<class T> bool DirectedGraph<T>::contains_edge(const T& from, const T& to) const
{ return find_edge(vertex_index(from), vertex_index(to)) != edge_count(); }

template<class T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::degree(const T& value) const
{
    const auto row = vertex_index(value);
    return static_cast<size_type>(std::count_if(incidence_[row].begin(), incidence_[row].end(),
                                                [](auto cell) { return cell != 0; }));
}

template<class T>
typename DirectedGraph<T>::size_type DirectedGraph<T>::degree(const edge_type& edge) const
{ return contains_edge(edge.first, edge.second) ? 2 : throw std::invalid_argument("Edge is not in graph"); }

template<class T> bool DirectedGraph<T>::add_vertex(const T& value)
{
    if (contains_vertex(value)) return false;
    vertices_.push_back(value);
    incidence_.emplace_back(edge_count(), 0);
    return true;
}

template<class T> bool DirectedGraph<T>::add_edge(const T& from, const T& to)
{
    const auto source = vertex_index(from), target = vertex_index(to);
    if (source == target) throw std::invalid_argument("Self-loops are not supported");
    if (find_edge(source, target) != edge_count()) return false;
    for (auto& row : incidence_) row.push_back(0);
    incidence_[source].back() = -1;
    incidence_[target].back() = 1;
    return true;
}

template<class T> bool DirectedGraph<T>::remove_edge(const T& from, const T& to)
{
    const auto col = find_edge(vertex_index(from), vertex_index(to));
    if (col == edge_count()) return false;
    for (auto& row : incidence_) row.erase(row.begin() + static_cast<std::ptrdiff_t>(col));
    return true;
}

template<class T> bool DirectedGraph<T>::remove_vertex(const T& value)
{
    const auto row = vertex_index(value);
    for (size_type col = edge_count(); col-- > 0;)
        if (incidence_[row][col] != 0)
            for (auto& values : incidence_) values.erase(values.begin() + static_cast<std::ptrdiff_t>(col));
    incidence_.erase(incidence_.begin() + static_cast<std::ptrdiff_t>(row));
    vertices_.erase(vertices_.begin() + static_cast<std::ptrdiff_t>(row));
    return true;
}

template<class T> void DirectedGraph<T>::clear() noexcept { vertices_.clear(); incidence_.clear(); }

template<class T>
void DirectedGraph<T>::print_incidence_matrix(std::ostream& out) const
{
    if (vertices_.empty())
    {
        out << "(empty)\n";
        return;
    }

    const auto edges = edge_count();
    if (edges == 0)
    {
        out << "(no edges)\n";
    }
    else
    {
        const auto row_width = std::to_string(vertices_.size() - 1).size();
        const auto col_width = std::max<size_type>(2, std::to_string(edges - 1).size() + 1);
        const auto saved_flags = out.flags();
        out << std::right;

        out << std::string(row_width, ' ') << " |";
        for (size_type col = 0; col < edges; ++col)
            out << ' ' << std::setw(static_cast<int>(col_width)) << ('e' + std::to_string(col));
        out << '\n';

        out << std::string(row_width + 1, '-') << '+'
            << std::string(edges * (col_width + 1), '-') << '\n';

        for (size_type row = 0; row < vertices_.size(); ++row)
        {
            out << std::setw(static_cast<int>(row_width)) << row << " |";
            for (size_type col = 0; col < edges; ++col)
                out << ' ' << std::setw(static_cast<int>(col_width)) << static_cast<int>(incidence_[row][col]);
            out << '\n';
        }
        out.flags(saved_flags);
    }

    out << '\n';
    for (size_type row = 0; row < vertices_.size(); ++row)
        out << row << " - " << vertices_[row] << '\n';
}

template<class T> typename DirectedGraph<T>::iterator DirectedGraph<T>::begin() { return {this, 0}; }
template<class T> typename DirectedGraph<T>::iterator DirectedGraph<T>::end() { return {this, vertex_count()}; }
template<class T> typename DirectedGraph<T>::const_iterator DirectedGraph<T>::begin() const { return cbegin(); }
template<class T> typename DirectedGraph<T>::const_iterator DirectedGraph<T>::end() const { return cend(); }
template<class T> typename DirectedGraph<T>::const_iterator DirectedGraph<T>::cbegin() const { return {this, 0}; }
template<class T> typename DirectedGraph<T>::const_iterator DirectedGraph<T>::cend() const { return {this, vertex_count()}; }
template<class T> typename DirectedGraph<T>::reverse_iterator DirectedGraph<T>::rbegin() { return reverse_iterator(end()); }
template<class T> typename DirectedGraph<T>::reverse_iterator DirectedGraph<T>::rend() { return reverse_iterator(begin()); }
template<class T> typename DirectedGraph<T>::const_reverse_iterator DirectedGraph<T>::rbegin() const { return crbegin(); }
template<class T> typename DirectedGraph<T>::const_reverse_iterator DirectedGraph<T>::rend() const { return crend(); }
template<class T> typename DirectedGraph<T>::const_reverse_iterator DirectedGraph<T>::crbegin() const { return const_reverse_iterator(cend()); }
template<class T> typename DirectedGraph<T>::const_reverse_iterator DirectedGraph<T>::crend() const { return const_reverse_iterator(cbegin()); }

template<class T> typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::edges_begin() { return {this, 0}; }
template<class T> typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::edges_end() { return {this, edge_count()}; }
template<class T> typename DirectedGraph<T>::const_edge_iterator DirectedGraph<T>::edges_cbegin() const { return {this, 0}; }
template<class T> typename DirectedGraph<T>::const_edge_iterator DirectedGraph<T>::edges_cend() const { return {this, edge_count()}; }
template<class T> typename DirectedGraph<T>::reverse_edge_iterator DirectedGraph<T>::edges_rbegin() { return reverse_edge_iterator(edges_end()); }
template<class T> typename DirectedGraph<T>::reverse_edge_iterator DirectedGraph<T>::edges_rend() { return reverse_edge_iterator(edges_begin()); }
template<class T> typename DirectedGraph<T>::const_reverse_edge_iterator DirectedGraph<T>::edges_crbegin() const { return const_reverse_edge_iterator(edges_cend()); }
template<class T> typename DirectedGraph<T>::const_reverse_edge_iterator DirectedGraph<T>::edges_crend() const { return const_reverse_edge_iterator(edges_cbegin()); }
template<class T> typename DirectedGraph<T>::incident_iterator DirectedGraph<T>::incident_begin(const T& v) { return {this, 0, vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::incident_iterator DirectedGraph<T>::incident_end(const T& v) { return {this, edge_count(), vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::const_incident_iterator DirectedGraph<T>::incident_cbegin(const T& v) const { return {this, 0, vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::const_incident_iterator DirectedGraph<T>::incident_cend(const T& v) const { return {this, edge_count(), vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::reverse_incident_iterator DirectedGraph<T>::incident_rbegin(const T& v) { return reverse_incident_iterator(incident_end(v)); }
template<class T> typename DirectedGraph<T>::reverse_incident_iterator DirectedGraph<T>::incident_rend(const T& v) { return reverse_incident_iterator(incident_begin(v)); }
template<class T> typename DirectedGraph<T>::const_reverse_incident_iterator DirectedGraph<T>::incident_crbegin(const T& v) const { return const_reverse_incident_iterator(incident_cend(v)); }
template<class T> typename DirectedGraph<T>::const_reverse_incident_iterator DirectedGraph<T>::incident_crend(const T& v) const { return const_reverse_incident_iterator(incident_cbegin(v)); }
template<class T> typename DirectedGraph<T>::adjacent_iterator DirectedGraph<T>::adjacent_begin(const T& v) { return {this, 0, vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::adjacent_iterator DirectedGraph<T>::adjacent_end(const T& v) { return {this, vertex_count(), vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::const_adjacent_iterator DirectedGraph<T>::adjacent_cbegin(const T& v) const { return {this, 0, vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::const_adjacent_iterator DirectedGraph<T>::adjacent_cend(const T& v) const { return {this, vertex_count(), vertex_index(v)}; }
template<class T> typename DirectedGraph<T>::reverse_adjacent_iterator DirectedGraph<T>::adjacent_rbegin(const T& v) { return reverse_adjacent_iterator(adjacent_end(v)); }
template<class T> typename DirectedGraph<T>::reverse_adjacent_iterator DirectedGraph<T>::adjacent_rend(const T& v) { return reverse_adjacent_iterator(adjacent_begin(v)); }
template<class T> typename DirectedGraph<T>::const_reverse_adjacent_iterator DirectedGraph<T>::adjacent_crbegin(const T& v) const { return const_reverse_adjacent_iterator(adjacent_cend(v)); }
template<class T> typename DirectedGraph<T>::const_reverse_adjacent_iterator DirectedGraph<T>::adjacent_crend(const T& v) const { return const_reverse_adjacent_iterator(adjacent_cbegin(v)); }

template<class T> typename DirectedGraph<T>::iterator DirectedGraph<T>::erase(iterator pos)
{
    if (pos.graph_ != this || pos.position_ >= vertex_count()) throw std::invalid_argument("Invalid vertex iterator");
    const auto index = pos.position_;
    remove_vertex(vertices_[index]);
    return iterator(this, index);
}

template<class T> typename DirectedGraph<T>::edge_iterator DirectedGraph<T>::erase(edge_iterator pos)
{
    if (pos.graph_ != this || pos.position_ >= edge_count()) throw std::invalid_argument("Invalid edge iterator");
    const auto edge = *pos;
    remove_edge(edge.first, edge.second);
    return edge_iterator(this, pos.position_);
}

template<class T> bool operator==(const DirectedGraph<T>& a, const DirectedGraph<T>& b)
{ return a.vertices_ == b.vertices_ && a.incidence_ == b.incidence_; }
template<class T> bool operator!=(const DirectedGraph<T>& a, const DirectedGraph<T>& b) { return !(a == b); }
template<class T> bool operator<(const DirectedGraph<T>& a, const DirectedGraph<T>& b)
{ return a.vertices_ < b.vertices_ || (!(b.vertices_ < a.vertices_) && a.incidence_ < b.incidence_); }
template<class T> bool operator>(const DirectedGraph<T>& a, const DirectedGraph<T>& b) { return b < a; }
template<class T> bool operator<=(const DirectedGraph<T>& a, const DirectedGraph<T>& b) { return !(b < a); }
template<class T> bool operator>=(const DirectedGraph<T>& a, const DirectedGraph<T>& b) { return !(a < b); }

template<class T> std::ostream& operator<<(std::ostream& out, const DirectedGraph<T>& graph)
{
    out << "Vertices{";
    bool first = true;
    std::for_each(graph.cbegin(), graph.cend(), [&](const T& v)
    { if (!first) out << ", "; first = false; out << v; });
    out << "}, edges{";
    first = true;
    std::for_each(graph.edges_cbegin(), graph.edges_cend(), [&](const typename DirectedGraph<T>::edge_type& edge)
    { if (!first) out << ", "; first = false; out << edge.first << " -> " << edge.second; });
    return out << '}';
}
}
