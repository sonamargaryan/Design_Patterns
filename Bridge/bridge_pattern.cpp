#include <iostream>
#include <string>

class Color {
public:
    virtual std::string fill() = 0;
    virtual ~Color() = default;
};

class RedColor : public Color {
public:
    std::string fill() override { return "red color"; }
};

class BlueColor : public Color {
public:
    std::string fill() override { return "blue cloror"; }
};

class Shape {
protected:
    Color* color;
public:
    Shape(Color* c) : color(c) {}
    virtual void draw() = 0;
    virtual ~Shape() = default;
};

class Circle : public Shape {
public:
    Circle(Color* c) : Shape(c) {}
    void draw() override {
        std::cout << "draw  " << color->fill() << std::endl;
    }
};

class Square : public Shape {
public:
    Square(Color* c) : Shape(c) {}
    void draw() override {
        std::cout << "draw rectangle " << color->fill() << std::endl;
    }
};

int main() {
    RedColor red;
    BlueColor blue;
    
    Circle circle(&red);
    Square square(&blue);
    
    circle.draw();
    square.draw();
    
    return 0;
}
