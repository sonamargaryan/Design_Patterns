#include <iostream>
#include <memory>
#include <string>

class Pizza {
public:
    virtual ~Pizza() = default;
    virtual void prepare() const = 0;
};

class CheesePizza : public Pizza {
public:
    void prepare() const override { std::cout << "Preparing Cheese Pizza!\n"; }
};

class PepperoniPizza : public Pizza {
public:
    void prepare() const override { std::cout << "Preparing Pepperoni Pizza!\n"; }
};

class PizzaFactory {
public:
    static std::unique_ptr<Pizza> createPizza(const std::string& type) {
        if (type == "cheese") return std::make_unique<CheesePizza>();
        if (type == "pepperoni") return std::make_unique<PepperoniPizza>();
        return nullptr;
    }
};

int main() {
    std::cout << "--- Simple Factory ---\n";
    auto myDinner = PizzaFactory::createPizza("pepperoni");
    if (myDinner) myDinner->prepare();
    return 0;
}
