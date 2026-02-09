#include "Triangle.hpp"
#include <vector>
#include <iostream>
#include <exception>


namespace shapes {
    Triangle::Triangle(int x, int y, int size, Color color) : Shape(x, y, size, color) {}


    ShapePtr Triangle::clone() const {
        ShapePtr result = nullptr;

        try {
            result = std::make_shared<Triangle>(*this);

        }
        catch (std::bad_alloc& e) {
            std::cerr << e.what() << std::endl;
        }
        return result;
    }
    
    bool Triangle::contains(int x, int y) const {
        bool result;
        bool vertically_in_box = y >= this->y() &&
            y <= (this->y() + size());
        bool horizontally_in_box = x >= this->x() &&
            x <= (this->x() + size());
       
        if (vertically_in_box && horizontally_in_box) {
            //setting bottom left as origin of (0,0) for the relative x and y
            int slope = 2;
            int relative_x = (x - this->x());
            int relative_y = (size() - (y - this->y()));
            int maximum_y_for_relative_x;
            if (relative_x <= size()/2 ) { // On the left side of triangle
                
                maximum_y_for_relative_x = (2 * relative_x);
            }
            else {// On right side of the triangle
                int tip = size() * 2;
                maximum_y_for_relative_x = (tip)-(2 * relative_x);
            }
            result = (maximum_y_for_relative_x >= relative_y);
        }
        else {
            result = false;
        }
        return result;
    }
    
    void Triangle::draw(easywin::Canvas& canvas) const {
        std::vector < easywin::Point> points;

        easywin::Point top{ x() + size()/2, y()};
        easywin::Point left{ x(), y() + size()};
        easywin::Point right{ x() + size(), y() + size()};
        points.push_back(top);
        points.push_back(left);
        points.push_back(right);
        canvas.drawPolygon(points, Color(0), color());
    }
} 