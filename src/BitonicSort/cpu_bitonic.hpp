#pragma once

#include <algorithm>
#include <cstddef>
#include <vector>
#include <iostream>

#include "interface.hpp"

template <typename T>
void Bitonic<T>::bitonicSort(std::vector<T>& arr, Direction direction)
{
    Bitonic::bitonic_sort(arr, 0, arr.size() - 1, direction);
}

template <typename T>
void Bitonic<T>::bitonic_sort(std::vector<T>& arr, std::size_t begin, std::size_t end,
                              Direction direction)
{
    std::size_t half_size = (end - begin + 1) >> 1;

    if (half_size == 0)
    {
        return;
    }

    Bitonic::bitonic_sort(arr, begin, end - half_size, direction);
    Bitonic::bitonic_sort(arr, begin + half_size, end, !direction);

    Bitonic::bitonic_merge(arr, begin, end, direction);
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
        T& lhs = arr[idx];
        T& rhs = arr[idx + half_size];
        if (wrong_direction(lhs, rhs, direction))
        {
            std::swap(lhs, rhs);
        }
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
