#pragma once
#include "Shape.hpp"

namespace shapes {
    class Square :
        public Shape
    {
    public:
        Square(int x, int y, int size, Color color);
        virtual ShapePtr clone() const;
        virtual bool contains(int x, int y) const;
        virtual void draw(easywin::Canvas& canvas) const;
    };
}
 