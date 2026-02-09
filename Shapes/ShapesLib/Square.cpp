#include "Square.hpp"
#include<iostream>
#include<exception>
	namespace shapes {

		Square::Square(int x, int y, int size, Color color): Shape(x,y,size,color){}
		
		ShapePtr Square::clone() const {
			ShapePtr result = nullptr;

			try{
				result = std::make_shared<Square>(*this);

			}
			catch (std::bad_alloc& e) {
				std::cerr << e.what() << std::endl;
		}
			return result;
	}
		 
	bool Square::contains(int x, int y) const {
		bool contained_vertically = y >= this->y() &&
			y <= (this->y() + size());
		bool contained_horizontally = x >= this->x() &&
			x <= (this->x() + size());
		bool result = contained_vertically && contained_horizontally;
		return result;
	}
	
	void Square::draw(easywin::Canvas& canvas) const {
		canvas.drawRectangle(x(), y(), x() + size(), y() + size(), easywin::rgb(0, 0, 0), color());
	}
}
