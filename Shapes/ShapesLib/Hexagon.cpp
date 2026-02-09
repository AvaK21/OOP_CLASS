#include "Hexagon.hpp"
#include <iostream>
#include <exception>

namespace shapes {
    Hexagon::Hexagon(int x, int y, int size, Color color) : Shape(x, y, size, color) {}


    ShapePtr Hexagon::clone() const {
        ShapePtr result = nullptr;

        try {
            result = std::make_shared<Hexagon>(*this);

        }
        catch (std::bad_alloc& e) {
            std::cerr << e.what() << std::endl;
        }
        return result;
    } 

    bool Hexagon::contains(int x, int y) const {
        bool result;
        bool vertically_in_box = y >= this->y() &&
            y <= (this->y() + size());
        bool horizontally_in_box = x >= this->x() &&
            x <= (this->x() + size());
        if (vertically_in_box && horizontally_in_box) {
            //setting bottom left as origin of (0,0) to the relative x and y
            int slope = 2;
            int relative_x = (x - this->x());
            int relative_y = (size() - (y - this->y()));
            int maximum_y_for_relative_x;
            int minimum_y_for_relative_x;
            int edges_height = size() / 2;
            if (relative_x <= ((size() / 4) * 3) && relative_x >= size() / 4) { // block in the middle
                result = true;
            }else if (relative_x < size() / 4 && relative_y <= size() / 2) { // Bottom Left corner
                minimum_y_for_relative_x = (edges_height)-(2 * relative_x);
                result = (minimum_y_for_relative_x <= relative_y);

            } else if (relative_x > (size()/4)*3 && relative_y < size() / 2){ //Bottom Right corner
                minimum_y_for_relative_x = (2 * (relative_x - ((size()/4)*3)));
                result = (minimum_y_for_relative_x <= relative_y);

            }else if (relative_x < size() / 4 && relative_y >= size() / 2) { //Top Left corner
                maximum_y_for_relative_x = (2 * (relative_x)+edges_height);
                result = maximum_y_for_relative_x >= relative_y;
            }
            else { // Top Right corner
                maximum_y_for_relative_x = size() - (2 * (relative_x - (size()/4)*3));
                result = (maximum_y_for_relative_x >= relative_y);
            }
        }
        else {
            result = false;
        }
        return result;
    }

    void Hexagon::draw(easywin::Canvas& canvas) const {

        std::vector < easywin::Point> points;

        easywin::Point left_top{ x() + size() / 4, y() };
        easywin::Point right_top{ x() + ((size() / 4)*3), y() };
        easywin::Point right_middle{ x() + size(), y() + size()/2};

        easywin::Point right_bottom{ x() + ((size() / 4) * 3), y() + size() };
        easywin::Point left_bottom{ x() + size() / 4, y() + size() };
        easywin::Point left_middle{ x(), y() + size()/2 };

        points.push_back(left_top);
        points.push_back(right_top);
        points.push_back(right_middle);
        points.push_back(right_bottom);
        points.push_back(left_bottom);
        points.push_back(left_middle);

        canvas.drawPolygon(points, Color(0), color());
    }
}