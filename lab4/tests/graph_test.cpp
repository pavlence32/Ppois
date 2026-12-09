#include "DirectedGraph.hpp"

#include <catch2/catch_test_macros.hpp>

#include <sstream>
#include <string>
#include <vector>

using Graph = graph::DirectedGraph<std::string>;

TEST_CASE("Directed graph builds vertices and incidence-matrix edges")
{
    Graph g;
    REQUIRE(g.empty());
    REQUIRE(g.vertex_count() == 0);
    REQUIRE(g.edge_count() == 0);
    REQUIRE(g.add_vertex("A"));
    REQUIRE_FALSE(g.add_vertex("A"));
    g.add_vertex("B"); g.add_vertex("C");
    REQUIRE(g.add_edge("A", "B"));
    REQUIRE_FALSE(g.add_edge("A", "B"));
    REQUIRE(g.add_edge("B", "A"));
    REQUIRE(g.add_edge("A", "C"));
    REQUIRE(g.vertex_count() == 3);
    REQUIRE(g.edge_count() == 3);
    REQUIRE(g.contains_vertex("B"));
    REQUIRE_FALSE(g.contains_vertex("X"));
    REQUIRE(g.contains_edge("A", "B"));
    REQUIRE_FALSE(g.contains_edge("C", "A"));
    REQUIRE(g.degree("A") == 3);
    REQUIRE(g.degree("B") == 2);
    REQUIRE(g.degree(Graph::edge_type{"A", "B"}) == 2);
    REQUIRE_THROWS_AS(g.degree("X"), std::invalid_argument);
    REQUIRE_THROWS_AS(g.contains_edge("X", "A"), std::invalid_argument);
    REQUIRE_THROWS_AS(g.add_edge("A", "X"), std::invalid_argument);
    REQUIRE_THROWS_AS(g.add_edge("A", "A"), std::invalid_argument);
    REQUIRE_THROWS_AS(g.degree(Graph::edge_type{"C", "A"}), std::invalid_argument);
}

TEST_CASE("Graph supports copies, assignment, comparisons and text output")
{
    Graph a; a.add_vertex("A"); a.add_vertex("B"); a.add_edge("A", "B");
    Graph b(a);
    REQUIRE(a == b);
    b.add_vertex("C");
    REQUIRE(a != b);
    REQUIRE(a < b);
    REQUIRE(b > a);
    REQUIRE(a <= b);
    REQUIRE(b >= a);
    Graph c; c = a;
    REQUIRE(c == a);
    std::ostringstream out;
    out << a;
    REQUIRE(out.str() == "Vertices{A, B}, edges{A -> B}");
}

TEST_CASE("Vertex and edge iterators are bidirectional, reverse and const")
{
    Graph g; g.add_vertex("A"); g.add_vertex("B"); g.add_vertex("C");
    g.add_edge("A", "B"); g.add_edge("C", "A");
    std::vector<std::string> vertices;
    for (auto it = g.begin(); it != g.end(); ++it) vertices.push_back(*it);
    REQUIRE(vertices == std::vector<std::string>{"A", "B", "C"});
    REQUIRE(*g.rbegin() == "C");
    auto it = g.end(); --it; REQUIRE(*it == "C");
    const Graph& cg = g;
    REQUIRE(*cg.cbegin() == "A");
    REQUIRE(*cg.crbegin() == "C");
    std::vector<Graph::edge_type> edges;
    for (auto ei = g.edges_begin(); ei != g.edges_end(); ++ei) edges.push_back(*ei);
    REQUIRE(edges == std::vector<Graph::edge_type>{{"A", "B"}, {"C", "A"}});
    REQUIRE(*g.edges_rbegin() == Graph::edge_type{"C", "A"});
    REQUIRE(*cg.edges_crbegin() == Graph::edge_type{"C", "A"});
}

TEST_CASE("Incident edge and outgoing adjacent vertex iterators filter and reverse")
{
    Graph g; for (const auto* v : {"A", "B", "C", "D"}) g.add_vertex(v);
    g.add_edge("A", "B"); g.add_edge("C", "A"); g.add_edge("A", "D");
    std::vector<Graph::edge_type> incident;
    for (auto it = g.incident_begin("A"); it != g.incident_end("A"); ++it) incident.push_back(*it);
    REQUIRE(incident.size() == 3);
    REQUIRE(*g.incident_rbegin("A") == Graph::edge_type{"A", "D"});
    REQUIRE(*g.incident_crbegin("A") == Graph::edge_type{"A", "D"});
    std::vector<std::string> adjacent;
    for (auto it = g.adjacent_begin("A"); it != g.adjacent_end("A"); ++it) adjacent.push_back(*it);
    REQUIRE(adjacent == std::vector<std::string>{"B", "D"});
    REQUIRE(*g.adjacent_rbegin("A") == "D");
    REQUIRE(*g.adjacent_crbegin("A") == "D");
    const Graph& cg = g;
    REQUIRE(*cg.adjacent_cbegin("A") == "B");
    REQUIRE(*cg.incident_cbegin("A") == Graph::edge_type{"A", "B"});
    REQUIRE_THROWS_AS(g.adjacent_begin("missing"), std::invalid_argument);
}

TEST_CASE("Removal by value and iterators updates incidence matrix consistently")
{
    Graph g; for (const auto* v : {"A", "B", "C"}) g.add_vertex(v);
    g.add_edge("A", "B"); g.add_edge("B", "C"); g.add_edge("A", "C");
    auto edge = g.edges_begin(); ++edge;
    auto next_edge = g.erase(edge);
    REQUIRE(g.edge_count() == 2);
    REQUIRE_FALSE(g.contains_edge("B", "C"));
    REQUIRE(*next_edge == Graph::edge_type{"A", "C"});
    auto vertex = g.begin(); ++vertex;
    auto next_vertex = g.erase(vertex);
    REQUIRE(g.vertex_count() == 2);
    REQUIRE(g.edge_count() == 1);
    REQUIRE(*next_vertex == "C");
    REQUIRE(g.remove_edge("A", "C"));
    REQUIRE_FALSE(g.remove_edge("A", "C"));
    REQUIRE_THROWS_AS(g.remove_edge("missing", "C"), std::invalid_argument);
    REQUIRE(g.remove_vertex("A"));
    REQUIRE_THROWS_AS(g.remove_vertex("missing"), std::invalid_argument);
    g.clear();
    REQUIRE(g.empty());
    REQUIRE(g.edge_count() == 0);
    REQUIRE(g.begin() == g.end());
    REQUIRE(g.edges_begin() == g.edges_end());
}

TEST_CASE("Removing edges and reverse empty ranges are safe")
{
    Graph g; g.add_vertex("x"); g.add_vertex("y");
    g.add_edge("x", "y");
    REQUIRE(g.remove_edge("x", "y"));
    REQUIRE_FALSE(g.contains_edge("x", "y"));
    REQUIRE(g.edge_count() == 0);
    REQUIRE(g.incident_begin("x") == g.incident_end("x"));
    REQUIRE(g.adjacent_begin("x") == g.adjacent_end("x"));
    REQUIRE(g.incident_rbegin("x") == g.incident_rend("x"));
    REQUIRE(g.adjacent_rbegin("x") == g.adjacent_rend("x"));
    REQUIRE(g.edges_rbegin() == g.edges_rend());
}

TEST_CASE("Filtered iterators reject decrement before their first matching element")
{
    Graph g;
    for (const auto* v : {"A", "B", "C", "D"}) g.add_vertex(v);
    g.add_edge("B", "C");
    g.add_edge("A", "D");

    auto adjacent = g.adjacent_begin("A");
    REQUIRE(*adjacent == "D");
    REQUIRE_THROWS_AS(--adjacent, std::out_of_range);
    REQUIRE(adjacent == g.adjacent_begin("A"));

    auto incident = g.incident_begin("A");
    REQUIRE(*incident == Graph::edge_type{"A", "D"});
    REQUIRE_THROWS_AS(--incident, std::out_of_range);
    REQUIRE(incident == g.incident_begin("A"));

    auto empty = g.adjacent_end("D");
    REQUIRE_THROWS_AS(--empty, std::out_of_range);
    REQUIRE(empty == g.adjacent_end("D"));

    auto last = g.adjacent_end("A");
    REQUIRE(*--last == "D");
    REQUIRE_THROWS_AS(g.erase(Graph::iterator{}), std::invalid_argument);
    REQUIRE_THROWS_AS(g.erase(g.edges_end()), std::invalid_argument);
}

TEST_CASE("Graph prints incidence matrix and vertex legend")
{
    Graph g;
    std::ostringstream empty_out;
    g.print_incidence_matrix(empty_out);
    REQUIRE(empty_out.str() == "(empty)\n");

    g.add_vertex("A");
    g.add_vertex("B");
    std::ostringstream no_edges_out;
    g.print_incidence_matrix(no_edges_out);
    REQUIRE(no_edges_out.str() ==
            "(no edges)\n"
            "\n"
            "0 - A\n"
            "1 - B\n");

    g.add_vertex("C");
    g.add_edge("A", "B");
    g.add_edge("B", "C");
    std::ostringstream matrix_out;
    g.print_incidence_matrix(matrix_out);
    REQUIRE(matrix_out.str() ==
            "  | e0 e1\n"
            "--+------\n"
            "0 | -1  0\n"
            "1 |  1 -1\n"
            "2 |  0  1\n"
            "\n"
            "0 - A\n"
            "1 - B\n"
            "2 - C\n");
}
