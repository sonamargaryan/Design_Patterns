#include <iostream>
#include <vector>

class BankAccount {
private:
    int balance = 0;
public:
    void deposit(int amount) {
        balance += amount;
        std::cout << "signed: " << amount << " | Remainder: " << balance << std::endl;
    }
    void withdraw(int amount) {
        if(balance >= amount) {
            balance -= amount;
            std::cout << "out: " << amount << " | Remainder: " << balance << std::endl;
        } else {
            std::cout << "Insufficient funds" << std::endl;
        }
    }
};

class TransactionCommand {
public:
    virtual void execute() = 0;
    virtual ~TransactionCommand() = default;
};

class DepositCommand : public TransactionCommand {
private:
    BankAccount* account;
    int amount;
public:
    DepositCommand(BankAccount* acc, int amt) : account(acc), amount(amt) {}
    void execute() override { account->deposit(amount); }
};

class WithdrawCommand : public TransactionCommand {
private:
    BankAccount* account;
    int amount;
public:
    WithdrawCommand(BankAccount* acc, int amt) : account(acc), amount(amt) {}
    void execute() override { account->withdraw(amount); }
};

class BankApp {
private:
    std::vector<TransactionCommand*> history;
public:
    void executeTransaction(TransactionCommand* cmd) {
        cmd->execute();
        history.push_back(cmd);
    }
};

int main() {
    BankAccount myAccount;
    DepositCommand deposit1(&myAccount, 1000);
    WithdrawCommand withdraw1(&myAccount, 200);
    
    BankApp app;
    app.executeTransaction(&deposit1);
    app.executeTransaction(&withdraw1);
    
    return 0;
}
