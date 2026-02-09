#include "Shape.hpp"

namespace shapes {
	Shape::Shape(int x, int y, int size, Color color): _x(x),_y(y),_size(size),_color(color){
}
	int Shape::x() const{
		return _x;
}
	int Shape::y() const{
		return _y;
}
	int Shape::size() const{
		return _size;
}
	Color Shape::color() const{
		return _color;
}
	void Shape::move(int x, int y){
		_x = x;
		_y = y;
}
	void Shape::resize(int size){
		if (size >= 10 && size <= 500) {
			_size = size;
		}
		else (size < 10) ? (_size = 10) : (_size = 500); 
} 
}