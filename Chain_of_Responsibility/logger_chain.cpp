#include <iostream>
#include <string>

class Logger {
protected:
    int logMask;
    Logger* nextLogger;
public:
    static const int INFO = 1;
    static const int DEBUG = 2;
    static const int ERROR = 3;

    Logger(int mask, Logger* next = nullptr) : logMask(mask), nextLogger(next) {}
    
    void message(std::string msg, int severity) {
        if (severity >= logMask) {
            writeMessage(msg);
        }
        if (nextLogger != nullptr) {
            nextLogger->message(msg, severity);
        }
    }
    
    virtual void writeMessage(std::string msg) = 0;
    virtual ~Logger() = default;
};

class ConsoleLogger : public Logger {
public:
    ConsoleLogger(int mask, Logger* next = nullptr) : Logger(mask, next) {}
    void writeMessage(std::string msg) override {
        std::cout << "[CONSOLE LOG]: " << msg << std::endl;
    }
};

class FileLogger : public Logger {
public:
    FileLogger(int mask, Logger* next = nullptr) : Logger(mask, next) {}
    void writeMessage(std::string msg) override {
        std::cout << "[FILE LOG]: " << msg << std::endl;
    }
};

class ErrorLogger : public Logger {
public:
    ErrorLogger(int mask, Logger* next = nullptr) : Logger(mask, next) {}
    void writeMessage(std::string msg) override {
        std::cout << "[ERROR LOG]: " << msg << std::endl;
    }
};

int main() {
 
    ErrorLogger errorLogger(Logger::ERROR);
    FileLogger fileLogger(Logger::DEBUG, &errorLogger);
    ConsoleLogger consoleLogger(Logger::INFO, &fileLogger);
    
    std::cout << "--- send INFO ---" << std::endl;
    consoleLogger.message("server works normal:", Logger::INFO);
    
    std::cout << "\n--- send ERROR ---" << std::endl;
    consoleLogger.message("contact of server cuts!", Logger::ERROR);
    
    return 0;
}
