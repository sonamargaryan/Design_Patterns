#include <iostream>
#include <string>
#include <memory>
#include <unordered_map>

class Shape {
public:
    virtual ~Shape() = default;
    virtual std::unique_ptr<Shape> clone() const = 0;
    virtual void draw() const = 0;
};

class Circle : public Shape {
private:
    int radius;
    std::string color;
public:
    Circle(int r, std::string c) : radius(r), color(c) {}
    
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Circle>(*this); 
    }
    
    void draw() const override {
        std::cout << "Drawing a " << color << " Circle with radius " << radius << "\n";
    }
};

private:
    int width, height;
public:
    Rectangle(int w, int h) : width(w), height(h) {}
    
    std::unique_ptr<Shape> clone() const override {
        return std::make_unique<Rectangle>(*this);
    }
    
    void draw() const override {
        std::cout << "Drawing a Rectangle with width " << width << " and height " << height << "\n";
    }
};

class ShapeRegistry {
private:
    std::unordered_map<std::string, std::unique_ptr<Shape>> prototypes;

public:

    void addPrototype(const std::string& key, std::unique_ptr<Shape> shape) {
        prototypes[key] = std::move(shape);
    }

    std::unique_ptr<Shape> createShape(const std::string& key) {
        if (prototypes.find(key) != prototypes.end()) {
            return prototypes[key]->clone();
        }
        std::cout << "Prototype '" << key << "' not found!\n";
        return nullptr;
    }
};


int main() {
    ShapeRegistry registry;

    registry.addPrototype("RedCircle", std::make_unique<Circle>(10, "Red"));
    registry.addPrototype("BlueCircle", std::make_unique<Circle>(20, "Blue"));
    registry.addPrototype("StandardRect", std::make_unique<Rectangle>(15, 30));

    std::cout << "--- Cloning shapes from the Registry ---\n";

    auto shape1 = registry.createShape("RedCircle");
    auto shape2 = registry.createShape("StandardRect");
    auto shape3 = registry.createShape("RedCircle");

    if (shape1) shape1->draw();
    if (shape2) shape2->draw();
    if (shape3) shape3->draw();

    return 0;
}
