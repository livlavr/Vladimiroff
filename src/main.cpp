#include <vector>
#include <iostream>

#include "cpu_bitonic.hpp"

int main() {
    std::vector<int> arr = {3, 7, 4, 8, 6, 2, 1, 5};
    Bitonic<int>::bitonicSort(arr, Direction::ascending);
    for (const auto& x : arr)
        std::cout << x << ' ';
    std::cout << '\n';
}
