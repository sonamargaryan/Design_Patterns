#include <iostream>
#include <vector>
#include <string>


class Investor {
private:
    std::string name;
public:
    Investor(std::string n) : name(n) {}
    void update(std::string stockSymbol, double price) {
        std::cout << "invester " << name << " noticed. " 
                  << stockSymbol << " new cost consist $" << price << std::endl;
    }
};

class Stock {
private:
    std::string symbol;
    double price;
    std::vector<Investor*> investors;
public:
    Stock(std::string sym, double p) : symbol(sym), price(p) {}
    
    void attach(Investor* investor) {
        investors.push_back(investor);
    }
    
    void setPrice(double newPrice) {
        price = newPrice;
        notifyAll();
    }
    
    void notifyAll() {
        for (Investor* investor : investors) {
            investor->update(symbol, price);
        }
    }
};

int main() {
    Stock appleStock("AAPL", 150.0);
    
    Investor inv1("Aram");
    Investor inv2("Gohar");
    
    appleStock.attach(&inv1);
    appleStock.attach(&inv2);
    
    std::cout << "changeing of cost 150 -> 155" << std::endl;
    appleStock.setPrice(155.0);
    
    return 0;
}
