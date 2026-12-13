#include <iostream>
#include <string>

class Coffee {
public:
    virtual int getCost() = 0;
    virtual std::string getDescription() = 0;
    virtual ~Coffee() = default;
};

class SimpleCoffee : public Coffee {
public:
    int getCost() override { return 500; }
    std::string getDescription() override { return "dark kofe"; }
};

class CoffeeDecorator : public Coffee {
protected:
    Coffee* coffee;
public:
    CoffeeDecorator(Coffee* c) : coffee(c) {}
    int getCost() override { return coffee->getCost(); }
    std::string getDescription() override { return coffee->getDescription(); }
};


class MilkDecorator : public CoffeeDecorator {
public:
    MilkDecorator(Coffee* c) : CoffeeDecorator(c) {}
    int getCost() override { return coffee->getCost() + 150; }
    std::string getDescription() override { return coffee->getDescription() + ", milk"; }
};

class SugarDecorator : public CoffeeDecorator {
public:
    SugarDecorator(Coffee* c) : CoffeeDecorator(c) {}
    int getCost() override { return coffee->getCost() + 50; }
    std::string getDescription() override { return coffee->getDescription() + ",sugar"; }
};

int main() {
    SimpleCoffee simpleCoffee;
    MilkDecorator milkCoffee(&simpleCoffee);
    SugarDecorator sweetMilkCoffee(&milkCoffee);
    
    std::cout << sweetMilkCoffee.getDescription() << " - " 
              << sweetMilkCoffee.getCost() << " AMD" << std::endl;
              
    return 0;
}
