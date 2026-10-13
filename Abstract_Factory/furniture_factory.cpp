#include <iostream>
#include <memory>

ss IChair {
public:
    virtual ~IChair() = default;
    virtual void sitOn() const = 0;
};

class ISofa {
public:
    virtual ~ISofa() = default;
    virtual void lieOn() const = 0;
};

class ModernChair : public IChair {
public:
    void sitOn() const override { 
        std::cout << "[Modern] Sitting on a minimalist modern chair.\n"; 
    }
};

class ModernSofa : public ISofa {
public:
    void lieOn() const override { 
        std::cout << "[Modern] Lying on a comfortable modern sofa.\n"; 
    }
};

class VictorianChair : public IChair {
public:
    void sitOn() const override { 
        std::cout << "[Victorian] Sitting on an antique wooden chair.\n"; 
    }
};

class VictorianSofa : public ISofa {
public:
    void lieOn() const override { 
        std::cout << "[Victorian] Lying on a classic velvet sofa.\n"; 
    }
};

class IFurnitureFactory {
public:
    virtual ~IFurnitureFactory() = default;
    virtual std::unique_ptr<IChair> createChair() const = 0;
    virtual std::unique_ptr<ISofa> createSofa() const = 0;
};

class ModernFurnitureFactory : public IFurnitureFactory {
public:
    std::unique_ptr<IChair> createChair() const override { 
        return std::make_unique<ModernChair>(); 
    }
    std::unique_ptr<ISofa> createSofa() const override { 
        return std::make_unique<ModernSofa>(); 
    }
};

class VictorianFurnitureFactory : public IFurnitureFactory {
public:
    std::unique_ptr<IChair> createChair() const override { 
        return std::make_unique<VictorianChair>(); 
    }
    std::unique_ptr<ISofa> createSofa() const override { 
        return std::make_unique<VictorianSofa>(); 
    }
};

void furnishRoom(const IFurnitureFactory& factory) {
    std::cout << "Furnishing the room...\n";
    auto chair = factory.createChair();
    auto sofa = factory.createSofa();

    chair->sitOn();
    sofa->lieOn();
    std::cout << "The room is completely furnished!\n\n";
}

int main() {
    std::cout << "--- Client wants a Modern living room ---\n";
    ModernFurnitureFactory modernFactory;
    furnishRoom(modernFactory);

    std::cout << "--- Client wants a Victorian living room ---\n";
    VictorianFurnitureFactory victorianFactory;
    furnishRoom(victorianFactory);

    return 0;
}
