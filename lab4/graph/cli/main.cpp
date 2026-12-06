#include "DirectedGraph.hpp"

#include <iostream>
#include <string>

int main()
{
    graph::DirectedGraph<std::string> routes;
    for (const auto* city : {"Минск", "Брест", "Гродно", "Витебск"})
        routes.add_vertex(city);
    routes.add_edge("Минск", "Брест");
    routes.add_edge("Минск", "Гродно");
    routes.add_edge("Брест", "Витебск");

    std::cout << "Демонстрация ориентированного графа\n" << routes << '\n'
              << "Вершин: " << routes.vertex_count()
              << ", рёбер: " << routes.edge_count()
              << ", степень Минска: " << routes.degree("Минск") << '\n'
              << "Исходящие соседи Минска: ";
    for (auto it = routes.adjacent_begin("Минск");
         it != routes.adjacent_end("Минск"); ++it)
        std::cout << *it << ' ';
    std::cout << '\n';
}
