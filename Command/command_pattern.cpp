#include <iostream>

class Light {
public:
    void turnOn() { std::cout << "light on:" << std::endl; }
    void turnOff() { std::cout << "light off:" << std::endl; }
};

class Command {
public:
    virtual void execute() = 0;
    virtual ~Command() = default;
};

class LightOnCommand : public Command {
private:
    Light* light;
public:
    LightOnCommand(Light* l) : light(l) {}
    void execute() override { light->turnOn(); }
};

class LightOffCommand : public Command {
private:
    Light* light;
public:
    LightOffCommand(Light* l) : light(l) {}
    void execute() override { light->turnOff(); }
};

class RemoteControl {
public:
    void submit(Command* command) {
        command->execute();
    }
};

int main() {
    Light livingRoomLight;
    LightOnCommand turnOn(&livingRoomLight);
    LightOffCommand turnOff(&livingRoomLight);
    
    RemoteControl remote;
    remote.submit(&turnOn);
    remote.submit(&turnOff);
    
    return 0;
}
