//Ava Kirkland
#pragma once
#include<string>
#include<array>
#include<vector>
#include<exception>
#include<iostream>
// ivisit same template< typename T> - 
//What others should we add?
//Ask how will test code ... do names need to match the instruction names?? - It doesn't
//where should the deletes go ... also should we make a desctructor and or go in test file?? - destructor called automatic (make a destructor)
//Do I nned an exception if the dynammic memory isn't allocated? - should
//The unit tests!
// the [] what does it mean pointer to const?   !!!!!!!!!!! yes 
//Are the pointers Table* or T*
//After using the pointer should we move it to the first position again? how so if needed? no
//move assignment prototype? !!!!!!
//Instructions say have all the code in the table.hpp?? no cpp. correct
//Could we use the row /column iterator in other functions !!!!!
//Where does it say bonus? !!!!!!
// extra functions - in main

//Check is there a way of using a nullptr
template<typename T>
class Table
{
public:
	//4 constructors - default, copy, move, 2 int
	Table();
	Table(int row, int column);
	Table(Table<T> const& original_table);
	Table(Table<T>&& original_table);
	~Table();
	T& operator [](int row);
	const T& operator [](int row)const;
	T& operator=(const Table<T>& rValue);
	//T& operator=(Table<T> && rValue) 
	T& at(int row, int column);
	const T& at(int row, int column) const; // are the const correct?
	void resize(int row, int column);// not implemented yet
	int inline size();

	int get_number_of_rows() const; // should they be const 
	int get_number_of_columns() const;
	const T* data() const; // should it be const on both sides??
	T* data();

private:
	int row_size;
	int column_size;
	T* table_pointer;

};


template <typename T>
Table<T>::Table() : row_size(0), column_size(0), table_pointer(nullptr) {}

template <typename T>
Table<T>::Table(int row, int column) : row_size(row), column_size(column) {
	int size = row_size * column_size;
	table_pointer = new T[size]{};

} // delete[] table_pointer;

template <typename T>
Table<T>::Table(Table<T> const& original_table) {
	row_size = original_table.get_number_of_rows();
	column_size = original_table.get_number_of_columns();
	
	table_pointer = new T[size()]{};
	for (size_t r = 0; r < row_size; r++) {
		for (size_t c = 0; c < column_size; c++)
			at(r, c) = original_table.at(r, c); //No this pointers
	}

	/*for (size_t r = 0; r < size(); r++) {
		table_pointer.at(r) = original_table.table_pointer.at(r);
	}*/
}

template <typename T> // No idea if works 
Table<T>::Table(Table<T>&& original_table) {
	row_size = original_table.getNumberofRows();
	column_size = original_table.getNumberofCols();
	int size = row_size * column_size;

	table_pointer = original_table.data(); // does this work?
	delete[] original_table.table_pointer; // I don't know
	original_table.table_pointer = nullptr;
	original_table.row_size = 0;
	original_table.column_size = 0;
}


template <typename T> // No idea if works 
Table<T>::~Table() {
	row_size = 0;
	column_size = 0;
	delete[] table_pointer;
	table_pointer = nullptr;
	//delete the next line
	std::cout << "\n~Table";
}



template <typename T>
const T* Table<T>::data() const { 
	return  table_pointer;
}

template <typename T>
 T* Table<T>::data() {
	return  table_pointer;
}

template <typename T>
int Table<T>::get_number_of_rows() const {
	return row_size;
}


template <typename T>
int Table<T>::get_number_of_columns() const {
	return column_size;
}

template <typename T>
T& Table<T>::operator [](int row) {
	T* answer;
	int index = row * column_size;

	try {
		answer = table_pointer[index]; // I don't know if work
	}
	catch (std::out_of_range& e) {
		std::cerr << " (Operator [ ] Out of range: " << e.what() << std::endl;
	}
	return answer;
}

template <typename T>
const T& Table<T>::operator [](int row) const {
	T* answer;
	int index = row * column_size;

	try {
		answer = table_pointer[index]; // I don't know if work
	}
	catch (std::out_of_range& e) {
		std::cerr << " (Operator [ ] Out of range: " << e.what() << std::endl;
	}
	return answer;
}

template <typename T>
T& Table<T>::operator=(const Table<T>& rValue) {
	row_size = rValue.row_size;
	column_size = rValue.column_size;
	int size = row_size * column_size;
	table_pointer = new T[size]{};

	for (size_t i = 0; i < row_size; i++) {
		for (size_t j = 0; j < column_size; j++) {
			table_pointer[i][j] = rValue[i][j];
		}
	}

	return *this;
}

template <typename T> // test with const table and non const table 
T& Table<T>::at(int row, int column) {
	int index = row* column;
	 // if i less than 0 or greater than size throw exception
	if (index >= 0 && index < size()) {
		T& answer = table_pointer[row * column_size + column];
		return answer;
	}
	else {
		//catch (std::out_of_range& e) {// ask

		throw std::domain_error(" (at) Out of range:");		//}
	}
	
}


template <typename T> // test with const table and non const table 
 const T& Table<T>::at(int row, int column) const {
	int index = row * column;
	int size = row_size * column_size;
	if (index >= 0 && index < size) { // wouldn't let me do size()/// why?
		const T& answer = table_pointer[row * column_size + column];


		return answer;
	}
	else {
		//catch (std::out_of_range& e) {// ask
		throw std::domain_error(" (at) Out of range:");

		//}
	}
}




int testings(int r);


template <typename T>
int inline  Table<T>::size() {  
	int answer = row_size * column_size;
	return answer;
}