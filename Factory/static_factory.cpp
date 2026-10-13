#include <iostream>
#include <cmath>

class Point {
private:
    float x, y;
    Point(float x, float y) : x(x), y(y) {}

public:
    static Point NewCartesian(float x, float y) {
        return Point(x, y);
    }
    static Point NewPolar(float r, float theta) {
        return Point(r * cos(theta), r * sin(theta));
    }
    void print() const {
        std::cout << "Point(x: " << x << ", y: " << y << ")\n";
    }
};

int main() {
    std::cout << "--- Static Factory Method ---\n";
    Point p1 = Point::NewCartesian(3.0, 4.0);
    Point p2 = Point::NewPolar(5.0, 3.14159 / 4);

    p1.print();
    p2.print();
    return 0;
}
