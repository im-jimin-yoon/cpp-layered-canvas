#ifndef Rectangle_H
#define Rectangle_H

#include "Shape.h"


namespace ShapesCAS1102 {

class Rectangle : public Shape{
private:
    int width;
    int height;

public:
    Rectangle();
    Rectangle(const string &name, const string &color, int width, int height);
    ~Rectangle() override;
    double calcArea() const override;
    void displayInfo() const override;
    Shape *clone() const override;
};
}

#endif