#include <iostream>

class SupportHandler {
protected:
    SupportHandler* successor;
public:
    SupportHandler(SupportHandler* next = nullptr) : successor(next) {}
    
    virtual void handleRequest(int issueLevel) {
        if (successor != nullptr) {
            successor->handleRequest(issueLevel);
        }
    }
    virtual ~SupportHandler() = default;
};

class Level1Support : public SupportHandler {
public:
    Level1Support(SupportHandler* next = nullptr) : SupportHandler(next) {}
    
    void handleRequest(int issueLevel) override {
        if (issueLevel == 1) {
            std::cout << "Level 1-ը solve simply problem:" << std::endl;
        } else {
            std::cout << "Level 1-ը can't solve,pass forward..." << std::endl;
            SupportHandler::handleRequest(issueLevel);
        }
    }
};

class Level2Support : public SupportHandler {
public:
    Level2Support(SupportHandler* next = nullptr) : SupportHandler(next) {}
    
    void handleRequest(int issueLevel) override {
        if (issueLevel == 2) {
            std::cout << "Level 2 solve defficulte problem:" << std::endl;
        } else {
            std::cout << "Level 2-ը can't solve,pass forward..." << std::endl;
            SupportHandler::handleRequest(issueLevel);
        }
    }
};

class ManagerSupport : public SupportHandler {
public:
    void handleRequest(int issueLevel) override {
        std::cout << "manager solve hard problem" << std::endl;
    }
};

int main() {

    ManagerSupport manager;
    Level2Support level2(&manager);
    Level1Support level1(&level2);
    
    std::cout << "--- problem Level 1 ---" << std::endl;
    level1.handleRequest(1);
    
    std::cout << "\n--- problem Level 3 ---" << std::endl;
    level1.handleRequest(3);
    
    return 0;
}
