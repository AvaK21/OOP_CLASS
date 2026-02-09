#include "ShapeManager.hpp"
#include <stdexcept>
#include <algorithm>

#include "Shape.hpp"
#include "Square.hpp"
#include "Hexagon.hpp"
#include "Circle.hpp"
#include "Triangle.hpp"

using std::make_shared;

namespace shapes {
  const std::map<ShapeManager::ShapeType, std::string> ShapeManager::shapeTypes = {
    { ShapeManager::ShapeType::Square,   "Square"  },
    { ShapeManager::ShapeType::Circle,   "Circle"  },
    { ShapeManager::ShapeType::Triangle, "Triangle"},
    { ShapeManager::ShapeType::Hexagon, "Hexagon"}
  };

  ShapePtr ShapeManager::makeShape(ShapeType type, int x, int y, int size, Color color){
      ShapePtr result = nullptr;
      switch (type) {
      case ShapeManager::ShapeType::Square:
          result = std::make_shared<Square>(x, y,size, color );
          break;
      case ShapeManager::ShapeType::Circle:
          result = std::make_shared<Circle>(x, y, size, color);
          break;
      case ShapeManager::ShapeType::Triangle:
          result = std::make_shared<Triangle>(x, y, size, color);
          break;
      default: 
          result = std::make_shared<Hexagon>(x, y, size, color);
          break;
      }
      return result;
  }

  void ShapeManager::addShape(ShapePtr shape){
      if (shape != nullptr) {
          shapes.push_back(shape);
  }
  }

  ShapePtr ShapeManager::select(int x, int y){
      ShapePtr result = nullptr;
      size_t indexToMove;
      for (size_t i = 0; i < shapes.size(); i++) {
          if (shapes.at(i)->contains(x, y)) {
              result = shapes.at(i);
              indexToMove = i;
          }
          
      }if (result != nullptr) {
          auto shapeToMove = std::next(shapes.begin(), indexToMove);
          std::shared_ptr<Shape> shapeToMovePtr = *shapeToMove;
          shapes.erase(shapeToMove);
          shapes.push_back(shapeToMovePtr);
      }
      return result;
  }

  void ShapeManager::drawShapes(Canvas& canvas) const {
      for (auto shape : shapes) {
          shape->draw(canvas);
      }
      }
   
}  // namespace shapes