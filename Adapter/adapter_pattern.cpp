#include <iostream>

class EuropeanSocket {
public:
    int voltage() { return 230; }
};

class USASocketInterface {
public:
    virtual int voltage() = 0;
    virtual ~USASocketInterface() = default;
};

class Adapter : public USASocketInterface {
private:
    EuropeanSocket* socket;
public:
    Adapter(EuropeanSocket* s) : socket(s) {}
    
    int voltage() override {
      
        int v = socket->voltage(); 
        return 110; 
    }
};

int main() {
    EuropeanSocket euroSocket;
    Adapter adapter(&euroSocket);
    
    std::cout << "adapter voltage: " << adapter.voltage() << "V" << std::endl;
    return 0;
}
