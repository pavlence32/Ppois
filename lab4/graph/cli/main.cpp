#include "DirectedGraph.hpp"

#include <iostream>
#include <iterator>
#include <sstream>
#include <stdexcept>
#include <string>

namespace
{
using Graph = graph::DirectedGraph<std::string>;

struct EndOfInput {};

std::string trim(const std::string& text)
{
    const auto first = text.find_first_not_of(" \t\r\n");
    if (first == std::string::npos) return "";
    const auto last = text.find_last_not_of(" \t\r\n");
    return text.substr(first, last - first + 1);
}

std::string read_line(const std::string& prompt)
{
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) throw EndOfInput{};
    return trim(line);
}

std::string read_vertex(const std::string& prompt)
{
    const auto value = read_line(prompt);
    if (value.empty()) throw std::invalid_argument("Имя вершины не может быть пустым");
    return value;
}

void print_edge(const Graph::edge_type& edge)
{
    std::cout << "  " << edge.first << " -> " << edge.second << '\n';
}

template<class Iterator>
void print_vertices(Iterator first, Iterator last)
{
    if (first == last) { std::cout << "  (пусто)\n"; return; }
    for (; first != last; ++first) std::cout << "  " << *first << '\n';
}

template<class Iterator>
void print_edges(Iterator first, Iterator last)
{
    if (first == last) { std::cout << "  (пусто)\n"; return; }
    for (; first != last; ++first) print_edge(*first);
}

void report(bool done, const char* success, const char* failure)
{
    std::cout << (done ? success : failure) << '\n';
}

void load_demo(Graph& g)
{
    g.clear();
    for (const auto* city : {"Минск", "Брест", "Гродно", "Витебск", "Гомель"})
        g.add_vertex(city);
    g.add_edge("Минск", "Брест");
    g.add_edge("Минск", "Гродно");
    g.add_edge("Минск", "Гомель");
    g.add_edge("Брест", "Витебск");
    g.add_edge("Гродно", "Витебск");
}

void show_graph(const Graph& g)
{
    std::cout << "Вершин: " << g.vertex_count() << ", рёбер: " << g.edge_count()
              << (g.empty() ? " (граф пуст)" : "") << '\n' << g << '\n';
}

void print_menu(const Graph& g, const Graph& snapshot, bool has_snapshot)
{
    std::cout << "\n=== Ориентированный граф (вершин: " << g.vertex_count()
              << ", рёбер: " << g.edge_count() << ") ===\n"
                 " Изменение\n"
                 "  1. Добавить вершину\n"
                 "  2. Добавить ребро\n"
                 "  3. Удалить вершину\n"
                 "  4. Удалить ребро\n"
                 "  5. Очистить граф\n"
                 "  6. Загрузить демонстрационный граф\n"
                 " Запросы\n"
                 "  7. Показать граф\n"
                 "  8. Показать матрицу инцидентности\n"
                 "  9. Проверить наличие вершины / ребра\n"
                 " 10. Степень вершины / ребра\n"
                 " Обход итераторами\n"
                 " 11. Все вершины (прямой / обратный порядок)\n"
                 " 12. Все рёбра (прямой / обратный порядок)\n"
                 " 13. Рёбра, инцидентные вершине\n"
                 " 14. Смежные вершины\n"
                 " 15. Удалить вершину по позиции (erase)\n"
                 " 16. Удалить ребро по позиции (erase)\n"
                 " Копии и сравнение\n"
                 " 17. Сохранить копию графа\n"
                 " 18. Восстановить граф из копии\n"
                 " 19. Сравнить текущий граф с копией\n"
                 "  0. Выход\n";
    if (has_snapshot)
        std::cout << " (копия: вершин " << snapshot.vertex_count()
                  << ", рёбер " << snapshot.edge_count() << ")\n";
}

bool ask_reverse()
{
    const auto answer = read_line("Обратный порядок? (y/N): ");
    return answer == "y" || answer == "Y" || answer == "д" || answer == "Д";
}

std::size_t read_position(const std::string& prompt, std::size_t count)
{
    const auto text = read_line(prompt);
    std::size_t consumed = 0;
    unsigned long long value = 0;
    try { value = std::stoull(text, &consumed); }
    catch (const std::exception&) { throw std::invalid_argument("Ожидалось неотрицательное число"); }
    if (consumed != text.size()) throw std::invalid_argument("Ожидалось неотрицательное число");
    if (value >= count) throw std::out_of_range("Позиция вне диапазона 0.." + std::to_string(count ? count - 1 : 0));
    return static_cast<std::size_t>(value);
}

void handle(const std::string& choice, Graph& g, Graph& snapshot, bool& has_snapshot)
{
    if (choice == "1")
        report(g.add_vertex(read_vertex("Имя вершины: ")), "Вершина добавлена.", "Такая вершина уже есть.");
    else if (choice == "2")
    {
        const auto from = read_vertex("Откуда: ");
        const auto to = read_vertex("Куда: ");
        report(g.add_edge(from, to), "Ребро добавлено.", "Такое ребро уже есть.");
    }
    else if (choice == "3")
        report(g.remove_vertex(read_vertex("Имя вершины: ")), "Вершина удалена.", "Вершины нет в графе.");
    else if (choice == "4")
    {
        const auto from = read_vertex("Откуда: ");
        const auto to = read_vertex("Куда: ");
        report(g.remove_edge(from, to), "Ребро удалено.", "Такого ребра нет.");
    }
    else if (choice == "5")
    {
        g.clear();
        std::cout << "Граф очищен.\n";
    }
    else if (choice == "6")
    {
        load_demo(g);
        std::cout << "Демонстрационный граф загружен.\n";
    }
    else if (choice == "7")
        show_graph(g);
    else if (choice == "8")
        g.print_incidence_matrix(std::cout);
    else if (choice == "9")
    {
        const auto kind = read_line("Что проверить? 1 — вершину, 2 — ребро: ");
        if (kind == "1")
        {
            const auto name = read_vertex("Имя вершины: ");
            std::cout << (g.contains_vertex(name) ? "Вершина есть." : "Вершины нет.") << '\n';
        }
        else if (kind == "2")
        {
            const auto from = read_vertex("Откуда: ");
            const auto to = read_vertex("Куда: ");
            std::cout << (g.contains_edge(from, to) ? "Ребро есть." : "Ребра нет.") << '\n';
        }
        else
            std::cout << "Введите 1 или 2.\n";
    }
    else if (choice == "10")
    {
        const auto kind = read_line("Что измерить? 1 — вершину, 2 — ребро: ");
        if (kind == "1")
        {
            const auto name = read_vertex("Имя вершины: ");
            std::cout << "Степень вершины: " << g.degree(name) << '\n';
        }
        else if (kind == "2")
        {
            const auto from = read_vertex("Откуда: ");
            const auto to = read_vertex("Куда: ");
            std::cout << "Степень ребра: " << g.degree(Graph::edge_type{from, to}) << '\n';
        }
        else
            std::cout << "Введите 1 или 2.\n";
    }
    else if (choice == "11")
    {
        std::cout << "Вершины:\n";
        if (ask_reverse()) print_vertices(g.crbegin(), g.crend());
        else print_vertices(g.cbegin(), g.cend());
    }
    else if (choice == "12")
    {
        std::cout << "Рёбра:\n";
        if (ask_reverse()) print_edges(g.edges_crbegin(), g.edges_crend());
        else print_edges(g.edges_cbegin(), g.edges_cend());
    }
    else if (choice == "13")
    {
        const auto name = read_vertex("Имя вершины: ");
        std::cout << "Инцидентные рёбра:\n";
        if (ask_reverse()) print_edges(g.incident_crbegin(name), g.incident_crend(name));
        else print_edges(g.incident_cbegin(name), g.incident_cend(name));
    }
    else if (choice == "14")
    {
        const auto name = read_vertex("Имя вершины: ");
        std::cout << "Смежные вершины:\n";
        if (ask_reverse()) print_vertices(g.adjacent_crbegin(name), g.adjacent_crend(name));
        else print_vertices(g.adjacent_cbegin(name), g.adjacent_cend(name));
    }
    else if (choice == "15")
    {
        if (g.empty()) throw std::out_of_range("В графе нет вершин");
        std::cout << "Вершины:\n";
        std::size_t index = 0;
        for (auto it = g.cbegin(); it != g.cend(); ++it) std::cout << "  [" << index++ << "] " << *it << '\n';
        const auto position = read_position("Позиция: ", g.vertex_count());
        auto it = g.begin();
        std::advance(it, position);
        const auto removed = *it;
        g.erase(it);
        std::cout << "Удалена вершина «" << removed << "».\n";
    }
    else if (choice == "16")
    {
        if (g.edge_count() == 0) throw std::out_of_range("В графе нет рёбер");
        std::cout << "Рёбра:\n";
        std::size_t index = 0;
        for (auto it = g.edges_cbegin(); it != g.edges_cend(); ++it)
        {
            const auto edge = *it;
            std::cout << "  [" << index++ << "] " << edge.first << " -> " << edge.second << '\n';
        }
        const auto position = read_position("Позиция: ", g.edge_count());
        auto it = g.edges_begin();
        std::advance(it, position);
        const auto removed = *it;
        g.erase(it);
        std::cout << "Удалено ребро " << removed.first << " -> " << removed.second << ".\n";
    }
    else if (choice == "17")
    {
        snapshot = g;
        has_snapshot = true;
        std::cout << "Копия сохранена.\n";
    }
    else if (choice == "18")
    {
        if (!has_snapshot) { std::cout << "Копия ещё не сохранена.\n"; return; }
        g = snapshot;
        std::cout << "Граф восстановлен из копии.\n";
    }
    else if (choice == "19")
    {
        if (!has_snapshot) { std::cout << "Копия ещё не сохранена.\n"; return; }
        std::cout << "==: " << (g == snapshot) << ", !=: " << (g != snapshot)
                  << ", <: " << (g < snapshot) << ", >: " << (g > snapshot)
                  << ", <=: " << (g <= snapshot) << ", >=: " << (g >= snapshot) << '\n';
    }
    else
        std::cout << "Выберите пункт от 0 до 19.\n";
}
}

int main()
{
    Graph g, snapshot;
    bool has_snapshot = false;
    try
    {
        while (true)
        {
            print_menu(g, snapshot, has_snapshot);
            const auto choice = read_line("> ");
            if (choice == "0") break;
            try { handle(choice, g, snapshot, has_snapshot); }
            catch (const EndOfInput&) { throw; }
            catch (const std::exception& error) { std::cout << "Ошибка: " << error.what() << '\n'; }
        }
    }
    catch (const EndOfInput&) { std::cout << '\n'; }
}
