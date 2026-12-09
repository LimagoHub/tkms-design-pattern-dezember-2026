#pragma once

#include <cstddef>
#include <iterator>

/**
 * Ein eigener Container mit einem eigenen Iterator.
 *
 * Das Iterator-Pattern: Der Aufrufer durchläuft die Elemente, ohne zu wissen,
 * wie sie gespeichert sind (hier ein Array, es könnte auch eine Liste sein).
 * In C++ ist das Pattern in die Sprache eingebaut: Wer begin() und end() mit
 * passenden Iteratoren anbietet, kann
 *   - mit Range-for ("for (auto &x : container)"),
 *   - mit klassischen Schleifen und
 *   - mit allen STL-Algorithmen (std::for_each, std::accumulate, ...)
 * arbeiten.
 */
class Integers {
public:
    static constexpr std::size_t SIZE = 10;

private:
    /**
     * Der Iterator als Vorlage, damit es ihn für zwei Fälle gibt:
     *   Iterator<int>       -> Elemente lesen UND ändern
     *   Iterator<const int> -> Elemente nur lesen (für const-Container)
     * Er ist ein Forward-Iterator: nur vorwärts, mehrfach durchlaufbar.
     *
     * Die fünf "iterator_traits"-Aliase brauchen die STL-Algorithmen, um den
     * Iterator zu verstehen. (Die frühere Basisklasse std::iterator ist seit
     * C++17 veraltet, deshalb definiert man sie selbst.)
     */
    template<typename T>
    struct Iterator {
        using iterator_category = std::forward_iterator_tag;
        using difference_type = std::ptrdiff_t;
        using value_type = T;
        using pointer = T *;
        using reference = T &;

        Iterator() = default;   // nötig für einen vollwertigen Forward-Iterator
        explicit Iterator(pointer ptr) : m_ptr(ptr) {}

        auto operator*() const -> reference { return *m_ptr; }
        auto operator->() const -> pointer { return m_ptr; }

        auto operator++() -> Iterator & { ++m_ptr; return *this; }                       // Prefix
        auto operator++(int) -> Iterator { Iterator tmp(*this); ++(*this); return tmp; }  // Postfix

        friend auto operator==(const Iterator &a, const Iterator &b) -> bool { return a.m_ptr == b.m_ptr; }
        friend auto operator!=(const Iterator &a, const Iterator &b) -> bool { return a.m_ptr != b.m_ptr; }

    private:
        pointer m_ptr{nullptr};
    };

public:
    using iterator = Iterator<int>;
    using const_iterator = Iterator<const int>;

    // Nicht-const Container: veränderbare Elemente
    auto begin() -> iterator { return iterator(&data[0]); }
    auto end() -> iterator { return iterator(&data[SIZE]); }   // zeigt HINTER das letzte Element

    // const Container: nur lesender Zugriff. Kein const_cast nötig.
    auto begin() const -> const_iterator { return const_iterator(&data[0]); }
    auto end() const -> const_iterator { return const_iterator(&data[SIZE]); }

private:
    int data[SIZE]{};
};

/*
 * Iterator-Kategorien der STL (jede erweitert die vorherige):
 *
 *  Input          einmal vorwärts lesen (z. B. Eingabestrom)
 *  Output         einmal vorwärts schreiben
 *  Forward        mehrfach vorwärts lesen/schreiben      <- dieser Iterator
 *  Bidirectional  zusätzlich rückwärts (std::list)
 *  Random Access  zusätzlich Sprünge, it + n (std::vector, Array)
 */
