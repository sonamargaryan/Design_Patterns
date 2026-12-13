#include <iostream>
#include <string>

class Notifier {
public:
    virtual void send(std::string message) = 0;
    virtual ~Notifier() = default;
};


class EmailNotifier : public Notifier {
public:
    void send(std::string message) override {
        std::cout << "send EMAIL: " << message << std::endl;
    }
};

class BaseDecorator : public Notifier {
protected:
    Notifier* wrappee;
public:
    BaseDecorator(Notifier* n) : wrappee(n) {}
    void send(std::string message) override {
        wrappee->send(message);
    }
};

class SMSDecorator : public BaseDecorator {
public:
    SMSDecorator(Notifier* n) : BaseDecorator(n) {}
    void send(std::string message) override {
        BaseDecorator::send(message);
        std::cout << "resive also SMS: " << message << std::endl;
    }
};

class SlackDecorator : public BaseDecorator {
public:
    SlackDecorator(Notifier* n) : BaseDecorator(n) {}
    void send(std::string message) override {
        BaseDecorator::send(message);
        std::cout << "resvie SLACK sms: " << message << std::endl;
    }
};

int main() {
    EmailNotifier email;
    SMSDecorator smsEmail(&email);
    SlackDecorator allNotifications(&smsEmail);
    
    std::cout << "--- resived sms ---" << std::endl;
    allNotifications.send("server is off!");
    
    return 0;
}
