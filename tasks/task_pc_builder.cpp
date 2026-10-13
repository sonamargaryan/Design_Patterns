#include <iostream>
#include <string>
#include <memory>


class Computer {
public:
    std::string cpu;
    std::string ram;
    std::string gpu;

    void showSpecs() const {
        std::cout << "Computer Specs:\n"
                  << " - CPU: " << cpu << "\n"
                  << " - RAM: " << ram << "\n"
                  << " - GPU: " << gpu << "\n\n";
    }
};


class IComputerBuilder {
public:
    virtual ~IComputerBuilder() = default;
    virtual void buildCPU() = 0;
    virtual void buildRAM() = 0;
    virtual void buildGPU() = 0;
    virtual std::unique_ptr<Computer> getResult() = 0;
};

class GamingPCBuilder : public IComputerBuilder {
private:
    std::unique_ptr<Computer> pc;
public:
    GamingPCBuilder() { pc = std::make_unique<Computer>(); }

    void buildCPU() override { pc->cpu = "Intel Core i9"; }
    void buildRAM() override { pc->ram = "32GB DDR5"; }
    void buildGPU() override { pc->gpu = "NVIDIA RTX 4090"; }

    std::unique_ptr<Computer> getResult() override {
        return std::move(pc);
    }
};

class OfficePCBuilder : public IComputerBuilder {
private:
    std::unique_ptr<Computer> pc;
public:
    OfficePCBuilder() { pc = std::make_unique<Computer>(); }

    void buildCPU() override { pc->cpu = "Intel Core i3"; }
    void buildRAM() override { pc->ram = "8GB DDR4"; }
    void buildGPU() override { pc->gpu = "Integrated Intel UHD"; }

    std::unique_ptr<Computer> getResult() override {
        return std::move(pc);
    }
};

class Director {
public:
    void constructComputer(IComputerBuilder& builder) {
        builder.buildCPU();
        builder.buildRAM();
        builder.buildGPU();
    }
};

int main() {
    Director director;

    std::cout << "Task: Build a Gaming PC\n";
    GamingPCBuilder gamingBuilder;
    director.constructComputer(gamingBuilder);
    auto gamingPC = gamingBuilder.getResult();
    gamingPC->showSpecs();

    std::cout << "Task: Build an Office PC\n";
    OfficePCBuilder officeBuilder;
    director.constructComputer(officeBuilder);
    auto officePC = officeBuilder.getResult();
    officePC->showSpecs();

    return 0;
}
