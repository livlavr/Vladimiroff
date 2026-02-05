#pragma once

#include <algorithm>
#include <cstddef>
#include <iostream>
#include <vector>

#include "interface.hpp"

template <typename T>
void Bitonic<T>::bitonicSort(std::vector<T>& arr, Direction direction)
{
    bitonic_sort_iterative(arr, direction);
}

template <typename T>
void Bitonic<T>::bitonic_sort_iterative(std::vector<T>& arr, Direction direction)
{
    std::size_t size = arr.size();

    if (arr.empty())
    {
        return;
    }

    for (std::size_t block_size = 2; block_size <= size; block_size *= 2)
    { // Bitsequence size iteration (from smallest) - log(n)
        for (std::size_t distance = block_size / 2; distance > 0; distance /= 2)
        { // Distance while swapping elements - log(n)
            for (std::size_t idx = 0; idx < size; idx++)
            { // Sequance - n
                std::size_t partner_idx = idx ^ distance;

                if (partner_idx > idx)
                {
                    bool original_direction = (idx & block_size) == 0;
                    Direction current_direction = original_direction ? direction : !direction;

                    direction_swap(arr[idx], arr[partner_idx], current_direction);
                }
            }
        }
    }
}

template <typename T>
void Bitonic<T>::bitonic_sort_recoursive(std::vector<T>& arr, std::size_t begin, std::size_t end,
                              Direction direction)
{
    std::size_t half_size = (end - begin + 1) >> 1;

    if (half_size == 0)
    {
        return;
    }

    bitonic_sort_recoursive(arr, begin, end - half_size, direction);
    bitonic_sort_recoursive(arr, begin + half_size, end, !direction);

    bitonic_merge(arr, begin, end, direction);
}

template <typename T>
void Bitonic<T>::bitonic_merge(std::vector<T>& arr, std::size_t begin, std::size_t end,
                               Direction direction)
{
    std::size_t half_size = (end - begin + 1) >> 1;

    if (half_size == 0)
    {
        return;
    }

    for (std::size_t idx = begin; idx < begin + half_size; idx++)
    {
        direction_swap(arr[idx], arr[idx + half_size], direction);
    }

    bitonic_merge(arr, begin, end - half_size, direction);
    bitonic_merge(arr, begin + half_size, end, direction);
}

template <typename T>
bool Bitonic<T>::wrong_direction(T& lhs, T& rhs, Direction direction)
{
    if (direction == Direction::ascending)
    {
        return rhs < lhs;
    }
    else
    {
        return lhs < rhs;
    }
}

template <typename T>
void Bitonic<T>::direction_swap(T& lhs, T& rhs, Direction direction)
{
    if (wrong_direction(lhs, rhs, direction))
    {
        std::swap(lhs, rhs);
    }
}
