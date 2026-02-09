//Ava Kirkland
#pragma once
#include "pch.h"
#include<string>
#include<array>
#include<vector>
#include<string>
#include<exception>
#include<iostream>
#include<utility>
#include<algorithm>

template<typename T>
class IVisitor
{
public:
	virtual void operator()(T& item) = 0;
};

template<typename T>
class Table
{
public:
	Table();
	Table(int row, int column);
	Table(Table<T> const& original_table);
	Table(Table<T>&& original_table);
	~Table();

	T* operator [](int row);    
	const T* operator [](int row)const;
	const Table<T>& operator=(const Table<T>& rValue);
	const Table<T>& operator=(Table<T>&& rValue);

	T& at(int row, int column);
	const T& at(int row, int column) const;
	void resize(int row, int column);
	int get_number_of_rows() const;
	int get_number_of_columns() const;
	T* data();
	const T* data() const;

	size_t inline size() const;
	void visit(IVisitor<T>& visitor);
	void fill_with_number(int number);


	class Row_Major_Iterator
	{
	public:
		Row_Major_Iterator(Table<T>& table)
			:_table{ table }
		{
		}
		int row_index = 0;
		int column_index = 0;
		Table<T>& _table;

		T& operator*()
		{
			return _table.at(row_index,column_index);
		}

		void operator++()
		{
			if (row_index < _table.row_size && column_index < _table.column_size)
			{
				column_index++;
					if (column_index >= _table.column_size) {
						row_index++;
							column_index = 0;
				}
			}
		}

		void operator--()
		{
			if (row_index >= 0 || column_index >=0)
			{
				--column_index;
				if (column_index < 0) {
					row_index--;
					column_index = _table.column_size -1;
				}	
			}
		}
		
		bool operator!=(const Row_Major_Iterator& rValue)
		{
			bool answer = ((row_index != rValue.row_index) || (column_index != rValue.column_index));
			return answer;
		}
	};

	Row_Major_Iterator row_begin()
	{
		Row_Major_Iterator result(*this);
		result.row_index = 0;
		result.column_index = 0;
		return result;
	}

	Row_Major_Iterator row_end()
	{
		Row_Major_Iterator result(*this);
		result.row_index = row_size;
		result.column_index = 0;
		return result;
	}

	class Column_Major_Iterator
	{
	public:
		Column_Major_Iterator(Table<T>& table)
			:_table{ table }
		{
		}
		int row_index = 0;
		int column_index = 0;
		Table<T>& _table;

		T& operator*()
		{
			return _table.at(row_index, column_index);
		}

		void operator++()
		{
			if (row_index < _table.row_size && column_index < _table.column_size)
			{
				row_index++;
					if (row_index >= _table.row_size) {
						column_index++;
							row_index = 0;
					}
			}
		}

		void operator--()
		{
			if (row_index >= 0 || column_index >= 0)
			{
				row_index--;
				if (row_index == -1) {
					column_index--;
					row_index = (_table.row_size - 1);
				}
			}
		}

		bool operator!=(const Column_Major_Iterator& rValue)
		{
			bool answer = (row_index != rValue.row_index || column_index != rValue.column_index);
			return answer;
		}
	};

	Column_Major_Iterator column_begin()
	{
		Column_Major_Iterator result(*this);
		result.row_index = 0;
		result.column_index = 0;
		return result;
	}

	Column_Major_Iterator column_end()
	{
		Column_Major_Iterator result(*this);
		result.row_index = 0;
		result.column_index = column_size;
		return result;
	}

private:
	int row_size;
	int column_size;
	T* table_pointer;
};

template <typename T>
Table<T>::Table() : row_size(0), column_size(0), table_pointer(nullptr) {}

template <typename T>
Table<T>::Table(int row, int column) : row_size(row), column_size(column) {
	if (row_size > 0 && column_size > 0) {
		int size = row_size * column_size;
		table_pointer = new T[size]{};
	}
	else {
		throw std::out_of_range(" (constructor (int,int) invalid row or column size input");
	}
} 

template <typename T>
Table<T>::Table(Table<T> const& original_table) {
	row_size = original_table.get_number_of_rows();
	column_size = original_table.get_number_of_columns();

	if (original_table.table_pointer == nullptr) {
		table_pointer = nullptr;
	}
	else {
		table_pointer = new T[size()]{};
		for (int r = 0; r < row_size; r++) {
			for (int c = 0; c < column_size; c++)
				at(r, c) = original_table.at(r, c); 
		}
	}
}

template <typename T> 
Table<T>::Table(Table<T>&& original_table) {
	row_size = original_table.row_size;
	column_size = original_table.column_size;
	
	if (original_table.table_pointer == nullptr) {
		table_pointer = nullptr;
	}
	else {
		table_pointer = original_table.table_pointer; 
		original_table.row_size = 0;
		original_table.column_size = 0;
		original_table.table_pointer = nullptr; 
	}
}

template <typename T> 
Table<T>::~Table() {
	row_size = 0;
	column_size = 0;
	delete[] table_pointer;
	table_pointer = nullptr;
}

template <typename T>
T* Table<T>::operator [](int row) {
	if (table_pointer == nullptr) {
		throw std::out_of_range("[] Table is empty");
	}
	else {
		T* answer;
		int index = row * column_size;

		if (row >= 0 && row < row_size) {
			answer = table_pointer + index;
		}
		else {
			throw std::out_of_range(" [] Out of range");
		}
		return answer;
	}
}

template <typename T>
const T* Table<T>::operator [](int row) const {
	if (table_pointer == nullptr) {
		throw std::out_of_range("const [] Table is empty");
	}
	else {
		T* answer;
		int index = row * column_size;
		if (row >= 0 && row < row_size) {

			answer = table_pointer + index;
		}
		else {

			throw std::out_of_range(" [] Out of range");
		}
		return answer;
	}
}

template <typename T>
const Table<T>& Table<T>::operator=(const Table<T>& rValue) {
	if (table_pointer != nullptr) {
		delete[]table_pointer;
	}
	row_size = rValue.row_size;
	column_size = rValue.column_size;

	if (rValue.table_pointer == nullptr) {
		table_pointer = nullptr;
	}
	else {
		table_pointer = new T[size()]{};

		for (size_t i = 0; i < row_size; i++) {
			for (size_t j = 0; j < column_size; j++) {
				table_pointer[i][j] = rValue[i][j];
			}
		}
	}
	return *this;
}

template <typename T>  
const Table<T>& Table<T>::operator=(Table<T>&& rValue) {
	if (table_pointer != nullptr) {
		delete[] table_pointer;
		table_pointer = nullptr;
	}
	row_size = rValue.row_size;
	column_size = rValue.column_size;

	if (rValue.table_pointer == nullptr) {
		table_pointer = nullptr;
	}
	else {
		table_pointer = rValue.table_pointer; 

		rValue.row_size = 0;
		rValue.column_size = 0;
		rValue.table_pointer = nullptr;
	}
	return *this;
}

template <typename T>  
T& Table<T>::at(int row, int column) {
	if (table_pointer == nullptr) {
		throw std::out_of_range("(at) Table is empty");
	}
	else {
		int index = row * column;
		if (row >= 0 && row < row_size && column >= 0 && column < column_size) {
			T& answer = table_pointer[row * column_size + column];
			return answer;
		}
		else {
			throw std::out_of_range(" (at) Out of range");
		}
	}
}

template <typename T>  
const T& Table<T>::at(int row, int column) const {
	if (table_pointer == nullptr) {
		throw std::out_of_range("const (at) Table is empty");
	}
	else {
		int index = row * column;
		int size = row_size * column_size;
		if (row < row_size && column >= 0 && column < column_size) {
			const T& answer = table_pointer[row * column_size + column];
			return answer;
		}
		else {
			throw std::out_of_range(" (at) Out of range:");
		}
	}
}

template <typename T>
void Table<T>::resize(int row, int column) {
	if (row <= 0 || column <= 0) {
		throw std::out_of_range(" (resize) invalid row or column size input");
	}
	if (row == row_size && column == column_size) {
		// DO nothing - the size is already correct
	}
	else {
		T* temporary = new T[row * column]{};

		if (table_pointer == nullptr) {
			row_size = row;
			column_size = column;
			table_pointer = temporary;
		}
		else {
			if (row >= row_size && column >= column_size) {
				for (int r = 0; r < row_size; r++) {
					for (int c = 0; c < column_size; c++) {
						temporary[r * column + c] = at(r, c);
					}
				}
			}
			else if (row <= row_size && column <= column_size) {
				for (int r = 0; r < row; r++) {
					for (int c = 0; c < column; c++) {
						temporary[r * column + c] = at(r, c);
					}
				}
			}
			else if (row > row_size && column < column_size) {
				for (int r = 0; r < row_size; r++) {
					for (int c = 0; c < column; c++) {
						temporary[r * column + c] = at(r, c);
					}
				}
			}
			else {
				for (int r = 0; r < row; r++) {
					for (int c = 0; c < column_size; c++) {
						temporary[r * column + c] = at(r, c);
					}
				}
			}
			row_size = row;
			column_size = column;
			std::swap(table_pointer, temporary);
			delete[] temporary;
			temporary = nullptr;
		}
	}
}

template <typename T>
T* Table<T>::data() {
	return  table_pointer;
}

template <typename T>
const T* Table<T>::data() const {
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
size_t inline  Table<T>::size() const {
	int answer = row_size * column_size;
	return answer;
}

template <typename T>
void Table<T>::fill_with_number(int number) {
	for (int r = 0; r < row_size; r++) {
		for (int c = 0; c < column_size; c++) {
			at(r, c) = number;
		}
	}
}

template <typename T>
void Table<T>::visit(IVisitor<T>& visitor) {
	for (int i = 0; i < row_size * column_size; i++) {
		visitor(table_pointer[i]);
	}
}