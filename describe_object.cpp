// By Mudit Bengani
#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <cmath>
#include <map>
using namespace std;


// INTERFACE
class Shape {
public:
  virtual ~Shape() = default;
  virtual void describe() {
    cout << "this is a generic shape." << endl;
  }
  virtual void measure(vector<double>& dimensions) const = 0;
};

// REGISTRY SYSTEM
using shape_ptr = unique_ptr<Shape>(*)(); 

map<string, shape_ptr>& getRegistry() {
    static map<string, shape_ptr> registry;
    return registry;
}

struct Registrar {
    Registrar(string name, shape_ptr c) { 
      getRegistry()[name] = c; 
    }
};

#define REGISTER_SHAPE(NAME, CLASS) \
  static Registrar reg_##CLASS(NAME, []() -> unique_ptr<Shape> \
  { return make_unique<CLASS>(); });


// ADDING SHAPES
class Circle: public Shape {
public:
  void describe() override {
    cout << "A circle has a radius" << endl;
  }
  void measure(vector<double>& dimensions) const override {
    // if more than 1 dimension is provided, only consider the first one
    if (dimensions.size() < 1) return;

    cout << "Circumference: " << (2 * M_PI * dimensions[0]) << endl;
    cout << "Area: " << (M_PI * dimensions[0] * dimensions[0]) << endl;
  }
};
REGISTER_SHAPE("circle", Circle);

class Square: public Shape {
public:
  void describe() override {
    cout << "A square has four sides that are of equal length" << endl;
  }
  void measure(vector<double>& dimensions) const override {
    if (dimensions.size() < 1) return;
    cout << "Perimeter: " << (4 * dimensions[0]) << endl;
    cout << "Area: " << (dimensions[0] * dimensions[0]) << endl;
  }
};
REGISTER_SHAPE("square", Square);

class Rectangle: public Shape {
public:
  void describe() override {
    cout << "A rectangle has 4 sides broken into 2 side pairs of equal length and are parallel" << endl;
  }
  void measure(vector<double>& dimensions) const override {
    if (dimensions.size() < 2) return cout << "please provide at least 2 dimensions" << endl, void();
    cout << "Perimeter: " << (2 * (dimensions[0] + dimensions[1])) << endl;
    cout << "Area: " << (dimensions[0] * dimensions[1]) << endl;
  }
};
REGISTER_SHAPE("rect", Rectangle);

// add more shapes here


int main(int argc, char* argv[]) {
  if (argc == 1) return cout << "usage: ./describe_object <shape>" << endl, 1;

  string name = argv[1];
  if (getRegistry().find(name) == getRegistry().end()) 
    return cout << "unknown shape" << endl, 1;
  auto shape = getRegistry()[name]();

  if (argc == 2)
    return shape->describe(), 0;

  vector<double> params;
  for (int i = 2; i < argc; i++) params.push_back(stod(argv[i]));
  shape->measure(params);

  return 0;
}