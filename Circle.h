#ifndef Circle_H
#define Circle_H

#include "Shape.h"


namespace ShapesCAS1102 {

class Circle : public Shape{
private:
    int radius;

public:
    Circle();
    Circle(const string &name, const string &color, int radius);
    ~Circle() override;
    double calcArea() const override;
    void displayInfo() const override;
    Shape *clone() const override;
};
}

#endif