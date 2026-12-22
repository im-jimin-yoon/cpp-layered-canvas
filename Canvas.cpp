#include "Canvas.h"
#include<iostream>
using std::endl;
using std::cout;
namespace ShapesCAS1102
{

Canvas::Canvas(){}

Canvas::~Canvas(){
    for(auto &p : layers){
        for(auto q : p.second){
            delete q;
        }
    }
}

Canvas::Canvas(const Canvas &other){
    for(auto &p : other.layers){
        for(auto q : p.second){
            layers[p.first].push_back(q->clone());
        }
    }
}

Canvas &Canvas::operator =(const Canvas &other){
    if(this==&other){return *this;}
    for(auto &p : layers){
        for(auto q: p.second){
            delete q;
        }
    }
    layers.clear();
    for(auto &p : other.layers){
        for(auto q : p.second){
            layers[p.first].push_back(q->clone());
        }
    }
    return *this;
}

void Canvas::addShapeToLayer(const string& layerName, Shape* shape){
    layers[layerName].push_back(shape);
}

bool Canvas::removeLayer(const string& layerName){
    if(layers.find(layerName)==layers.end()){return false;}
    for(auto p : layers[layerName]){delete p;}
    layers.erase(layerName);
    return true;
}

double Canvas::calcLayerArea(const string& layerName) const{
    if(layers.find(layerName)==layers.end()){return 0.0;}
    double sum=0;
    for(const auto &p : layers.at(layerName)){
        sum+=(p->calcArea());
    }
    return sum;
}

double Canvas::calcTotalCanvasArea() const{
    double sum_of_total=0.0;
    for(const auto &p : layers){
        sum_of_total+=calcLayerArea(p.first);
    }
    return sum_of_total;
}

void Canvas::printCanvasStructure() const {
    for (const auto &p : layers) {
        cout << "Layer: " << p.first << endl;

        for (const auto &q : p.second) {
            q->displayInfo();
        }
    }
}


}