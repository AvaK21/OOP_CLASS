#pragma once
#include <memory>
#include <typeinfo>
#include "Canvas.hpp"
#include "Shape.hpp"

namespace shapes {

  using easywin::Canvas;
  using easywin::Color;
  using easywin::Point;

  class Shape;
  using ShapePtr = std::shared_ptr<Shape>;

  class Shape {
  public:
       
      Shape(int x, int y, int size, Color color);
      //Get the x coordinate of the upper - left corner of the bounding box
      int x() const;
      //Get the y coordinate of the upper - left corner of the bounding box
      int y() const;
      int size() const;
      //Get the color of the shape.
      Color color() const;
      virtual void move(int x, int y);
      virtual void resize(int size);
      //Returns a new copy of the shape.
      virtual ShapePtr clone() const = 0;
      virtual bool contains(int x, int y) const = 0;
      virtual void draw(easywin::Canvas& canvas) const = 0;

  private:
      int _x;
      int _y;
      int _size;
      Color _color;

  };
}