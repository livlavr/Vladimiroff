#pragma once

#include <cstddef>
#include <vector>

enum class Direction
{
    descending = 0,
    ascending = 1
};

Direction operator!(Direction direction)
{
    if (direction == Direction::ascending)
    {
        return Direction::descending;
    }
    else
    {
        return Direction::ascending;
    }
}

template <typename T>
class Bitonic
{
  public:
    using value_type = T;

  public:
    static void bitonicSort(std::vector<value_type>& arr, Direction direction);

  private:
    static void bitonic_sort_recoursive(std::vector<value_type>& arr, std::size_t begin, std::size_t end,
                             Direction direction);

    static void bitonic_sort_iterative(std::vector<T>& arr, Direction direction);

    static void bitonic_merge(std::vector<value_type>& arr, std::size_t begin, std::size_t end,
                              Direction direction);
    static bool wrong_direction(value_type& lhs, value_type& rhs, Direction direction);

    static void direction_swap(value_type& lhs, value_type& rhs, Direction direction);
};


