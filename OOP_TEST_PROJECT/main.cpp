#include "pch.h"
//#include <iostream>
//#include "Table.hpp"
//
//
//template <typename T>
//void display(Table<T> t) {
//    for (size_t i = 0; i < t.get_number_of_rows(); i++) {
//        for (size_t j = 0; j < t.get_number_of_columns(); j++) {
//            std::cout << t.at(i, j) << ' ';
//        }
//        std::cout << std::endl;
//    }
//    std::cout << std::endl;
//}
//
//
//int main (int argc, char **argv) {
//  ::testing::InitGoogleTest(&argc, argv);
//
//    std::cout << "Hello World!\n";
//    Table<int> test(4, 4);
//    test.at(3, 1) = 5;
//    display(test);
//    std::cout << std::endl;
//    //Table<double> yup(3, 3) = {2,3,5,6,4,6,6,2,9};
//    std::cout << " test[3][1] " << test[3][1] << std::endl;
//    test.at(2, 2) = 3;
//    std::cout << std::endl << std::endl << std::endl;
//
//    test.at(0, 0) = 1;
//    test.at(0, 1) = 2;
//    test.at(0, 2) = 3;
//    test.at(0, 3) = 4;
//    test.at(1, 0) = 5;
//    test.at(1, 1) = 6;
//    test.at(1, 2) = 7;
//    test.at(1, 3) = 8;
//    test.at(2, 0) = 9;
//    test.at(2, 1) = 10;
//    test.at(2, 2) = 11;
//    test.at(2, 3) = 12;
//    test.at(3, 0) = 13;
//    test.at(3, 1) = 14;
//    test.at(3, 2) = 15;
//    test.at(3, 3) = 16;
//    Table<int> copy(test);
//    std::cout << "The original and then copy" << std::endl;
//    display(test);
//    display(copy);
//    display(test);
//    std::cout << "Now test the move" << std::endl;
//
//    
//    test.resize(5, 5);
//    std::cout << "From 4x4 to 5x5 - larger" << std::endl;
//    display(test);
//
//    test.resize(5, 5);
//    std::cout << "same" << std::endl;
//    display(test);
//   
//    test.resize(3, 3);
//    std::cout << "From 5x5 to 3x3 - smaller" << std::endl;
//    display(test);
//
//    test.resize(3, 4);
//    std::cout << "From 3x3 to 3x4 - same and larger" << std::endl;
//    display(test);
//
//    test.resize(3, 3);
//    std::cout << "From 3x4 to 3x3 - same and smaller" << std::endl;
//    display(test);
//
//    test.resize(2, 3);
//    std::cout << "From 3x3 to 2x3 - smaller and same" << std::endl;
//    display(test);
//
//    test.resize(3, 3);
//    std::cout << "From 2x3 to 3x3 - large and same" << std::endl;
//    display(test);
//
//    test.resize(4, 2);
//    std::cout << "From 3x3 to 4x2 - larger and smaller" << std::endl;
//    display(test);
//
//    test.resize(3, 5);
//    std::cout << "From 4x2 to 3x5 - smaller and larger" << std::endl;
//    display(test);
//
//
//
//
//
//
//    /*Table<int> moved = std::move(test);
//    display(moved);*/
//    std::cout << "TEST MOVE";
//    std::cout << "TEST";
//
//
//  
//    return RUN_ALL_TESTS();
//}
//
