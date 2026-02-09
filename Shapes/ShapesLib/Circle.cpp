#include "Circle.hpp"
#include <math.h>
#include<iostream>
#include<exception>

namespace shapes {
    Circle::Circle(int x, int y, int size, Color color) : Shape(x, y, size, color) {}

    ShapePtr Circle::clone() const {
        ShapePtr result = nullptr;

        try {
            result = std::make_shared<Circle>(*this);
        }
        catch (std::bad_alloc& e) {
            std::cerr << e.what() << std::endl;
        }
        return result;
    }
     
    bool Circle::contains(int x, int y) const {
        int radius = size() / 2;
        int center_x = (this->x() + radius);
        int center_y = (this->y() + radius);
        double distance = sqrt(pow((center_x - x), 2) + pow((center_y - y), 2));
        bool result = radius >= distance;
        return result;
    }

    void Circle::draw(easywin::Canvas& canvas) const {
        int radius = size() / 2; 

        easywin::Point center{ x() + radius,y() + radius };
        canvas.drawEllipse(center, radius, easywin::Color(0), color());
    }
}