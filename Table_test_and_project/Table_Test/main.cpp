#include "pch.h"
#include <iostream>
#include "Table.hpp"



template <typename T>
void display(Table<T> t) {
    for (size_t i = 0; i < t.get_number_of_rows(); i++) {
        for (size_t j = 0; j < t.get_number_of_columns(); j++) {
            std::cout << t.at(i,j) << ' ';
        }
        std::cout << std::endl;
    }
}


int main()
{
    std::cout << "Hello World!\n";
    Table<int> test(4, 4);
    test.at(3, 1) = 5;
    display(test);
    std::cout << std::endl;
    //Table<double> yup(3, 3) = {2,3,5,6,4,6,6,2,9};
}

