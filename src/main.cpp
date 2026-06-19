#include "allocator/v1/custom_allocator_v1.hpp"
#include "allocator/v2/custom_allocator_v2.hpp"
#include "container/custom_list.hpp"
#include <iostream>
#include <map>

unsigned long long factorial(int n)
{
    unsigned long long result = 1;
    for (int i = 2; i <= n; ++i)
        result *= i;
    return result;
}

void std_map_with_default_allocator()
{
    std::cout << "std::map with default allocator:" << std::endl;

    std::map<int, int> map1;

    for (int i = 0; i < 10; ++i)
        map1[i] = static_cast<int>(factorial(i));

    for (const auto &[key, value] : map1)
        std::cout << key << " " << value << std::endl;

    std::cout << std::endl;
}

void std_map_with_custom_allocator()
{
    std::cout << "std::map with CustomAllocator_v2:" << std::endl;

    std::map<int, int, std::less<int>, CustomAllocator_v2<std::pair<const int, int>, 11>> map2;

    for (int i = 0; i < 10; ++i)
        map2[i] = static_cast<int>(factorial(i));

    for (const auto &[key, value] : map2)
        std::cout << key << " " << value << std::endl;
    std::cout << std::endl;
}

void custom_list_with_default_allocator()
{
    std::cout << "CustomList with default allocator:" << std::endl;

    CustomList<int> list1;

    for (int i = 0; i < 10; ++i)
        list1.push_back(i);

    for (auto it = list1.begin(); it != list1.end(); ++it)
        std::cout << *it << " ";

    std::cout << std::endl << std::endl;
}

void custom_list_with_custom_allocator()
{
    std::cout << "CustomList with CustomAllocator_v2:" << std::endl;

    CustomList<int, CustomAllocator_v2<int, 11>> list2;

    for (int i = 0; i < 10; ++i)
        list2.push_back(i);

    for (auto it = list2.begin(); it != list2.end(); ++it)
        std::cout << *it << " ";
    std::cout << std::endl;
}

int main()
{
    std_map_with_default_allocator();
    std_map_with_custom_allocator();
    custom_list_with_default_allocator();
    custom_list_with_custom_allocator();

    return 0;
}
