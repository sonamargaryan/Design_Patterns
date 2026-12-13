#include <iostream>
#include <vector>
#include <string>

class Observer {
public:
    virtual void update(const std::string& news) = 0;
    virtual ~Observer() = default;
};

class Subscriber : public Observer {
private:
    std::string name;
public:
    Subscriber(std::string n) : name(n) {}
    void update(const std::string& news) override {
        std::cout << "[" << name << "] received new. " << news << std::endl;
    }
};

class NewsPublisher {
private:
    std::vector<Observer*> subscribers;
    std::string latestNews;
public:
    void subscribe(Observer* obs) {
        subscribers.push_back(obs);
    }
    
    void notifyAll() {
        for (Observer* obs : subscribers) {
            obs->update(latestNews);
        }
    }
    
    void addNews(const std::string& news) {
        latestNews = news;
        notifyAll();
    }
};

int main() {
    NewsPublisher publisher;
    
    Subscriber sub1("Aram");
    Subscriber sub2("Anna");
    
    publisher.subscribe(&sub1);
    publisher.subscribe(&sub2);
    
    publisher.addNews("Expect rain tomorrow");
    
    return 0;
}
