#ifndef Triangle_H
#define Triangle_H

#include "Shape.h"


namespace ShapesCAS1102 {

class Triangle : public Shape{
private:
    int base;
    int height;

public:
    Triangle();
    Triangle(const string &name, const string &color, int base, int height);
    ~Triangle() override;
    double calcArea() const override;
    void displayInfo() const override;
    Shape *clone() const override;
};
}

#endif