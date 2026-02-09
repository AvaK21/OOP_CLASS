#pragma once
#include "Shape.hpp"
namespace shapes {
    class Circle :
        public Shape
    {
    public:
        Circle(int x, int y, int size, Color color);

        virtual ShapePtr clone() const;
        virtual bool contains(int x, int y) const;
        virtual void draw(easywin::Canvas& canvas) const;
    };
}
 