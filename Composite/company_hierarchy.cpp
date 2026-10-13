#include <iostream>
#include <vector>
#include <string>
#include <memory>

class IEmployee {
public:
    virtual ~IEmployee() = default;
    virtual int getSalary() const = 0;
    virtual void showDetails(int indent = 0) const = 0;
};

class Developer : public IEmployee {
private:
    std::string name;
    int salary;
public:
    Developer(const std::string& n, int s) : name(n), salary(s) {}

    int getSalary() const override {
        return salary;
    }

    void showDetails(int indent = 0) const override {
        std::string spaces(indent, ' ');
        std::cout << spaces << "- [Developer] " << name << " (Salary: $" << salary << ")\n";
    }
};


class Manager : public IEmployee {
private:
    std::string name;
    int salary; 
    std::vector<std::shared_ptr<IEmployee>> subordinates; 
public:
    Manager(const std::string& n, int s) : name(n), salary(s) {}

    void addSubordinate(std::shared_ptr<IEmployee> employee) {
        subordinates.push_back(employee);
    }


    int getSalary() const override {
        int totalSalary = salary;
        for (const auto& sub : subordinates) {
            totalSalary += sub->getSalary();
        }
        return totalSalary;
    }

    void showDetails(int indent = 0) const override {
        std::string spaces(indent, ' ');
        std::cout << spaces << "+ [Manager] " << name << " (Salary: $" << salary << ")\n";
        for (const auto& sub : subordinates) {
            sub->showDetails(indent + 4);
        }
    }
};

int main() {
    auto dev1 = std::make_shared<Developer>("Alice", 5000);
    auto dev2 = std::make_shared<Developer>("Bob", 4500);
    auto dev3 = std::make_shared<Developer>("Charlie", 6000);

    auto techLead = std::make_shared<Manager>("David (Tech Lead)", 8000);
    techLead->addSubordinate(dev1);
    techLead->addSubordinate(dev2);

    auto ceo = std::make_shared<Manager>("Eve (CEO)", 15000);
    ceo->addSubordinate(techLead);
    ceo->addSubordinate(dev3);

    std::cout << "--- Company Organization Chart ---\n";
    ceo->showDetails();

    std::cout << "\nTotal Company Salary Budget: $" << ceo->getSalary() << "\n";

    return 0;
}
