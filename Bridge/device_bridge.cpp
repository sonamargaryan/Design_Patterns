#include <iostream>

class Device {
public:
    virtual void turnOn() = 0;
    virtual void turnOff() = 0;
    virtual void setVolume(int percent) = 0;
    virtual ~Device() = default;
};

class TV : public Device {
public:
    void turnOn() override { std::cout << "TV on" << std::endl; }
    void turnOff() override { std::cout << "TV off" << std::endl; }
    void setVolume(int percent) override { std::cout << "voice of TV: " << percent << "%" << std::endl; }
};

class Radio : public Device {
public:
    void turnOn() override { std::cout << "radio on" << std::endl; }
    void turnOff() override { std::cout << "radio off" << std::endl; }
    void setVolume(int percent) override { std::cout << "voice of radio: " << percent << "%" << std::endl; }
};


class RemoteControl {
protected:
    Device* device;
public:
    RemoteControl(Device* dev) : device(dev) {}
    virtual void togglePower() {
        std::cout << "on/off" << std::endl;
        device->turnOn(); 
    }
    virtual ~RemoteControl() = default;
};


class AdvancedRemote : public RemoteControl {
public:
    AdvancedRemote(Device* dev) : RemoteControl(dev) {}
    void mute() {
        std::cout << "(Mute)" << std::endl;
        device->setVolume(0);
    }
};

int main() {
    TV myTV;
    Radio myRadio;
    
    RemoteControl basicRemote(&myRadio);
    basicRemote.togglePower();
    
    std::cout << "-----------------" << std::endl;
    
    AdvancedRemote smartRemote(&myTV);
    smartRemote.togglePower();
    smartRemote.mute();
    
    return 0;
}
