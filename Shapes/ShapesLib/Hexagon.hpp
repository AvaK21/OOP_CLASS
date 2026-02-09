#pragma once
#include "Shape.hpp"
namespace shapes {
    class Hexagon :
        public Shape
    {
    public:
        Hexagon(int x, int y, int size, Color color);

        virtual ShapePtr clone() const;
        virtual bool contains(int x, int y) const;
        virtual void draw(easywin::Canvas& canvas) const;
    };
}
 