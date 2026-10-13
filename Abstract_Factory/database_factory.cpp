#include <iostream>
#include <memory>
#include <string>

class IConnection {
public:
    virtual ~IConnection() = default;
    virtual void open() const = 0;
};

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual void execute(const std::string& query) const = 0;
};


class MySQLConnection : public IConnection {
public:
    void open() const override {
        std::cout << "[MySQL] Opening connection to MySQL database...\n";
    }
};

class MySQLCommand : public ICommand {
public:
    void execute(const std::string& query) const override {
        std::cout << "[MySQL] Executing Query: " << query << "\n";
    }
};

class PostgreSQLConnection : public IConnection {
public:
    void open() const override {
        std::cout << "[PostgreSQL] Opening connection to PostgreSQL database...\n";
    }
};

class PostgreSQLCommand : public ICommand {
public:
    void execute(const std::string& query) const override {
        std::cout << "[PostgreSQL] Executing Query: " << query << "\n";
    }
};

class IDatabaseFactory {
public:
    virtual ~IDatabaseFactory() = default;
    virtual std::unique_ptr<IConnection> createConnection() const = 0;
    virtual std::unique_ptr<ICommand> createCommand() const = 0;
};

class MySQLFactory : public IDatabaseFactory {
public:
    std::unique_ptr<IConnection> createConnection() const override {
        return std::make_unique<MySQLConnection>();
    }
    std::unique_ptr<ICommand> createCommand() const override {
        return std::make_unique<MySQLCommand>();
    }
};

class PostgreSQLFactory : public IDatabaseFactory {
public:
    std::unique_ptr<IConnection> createConnection() const override {
        return std::make_unique<PostgreSQLConnection>();
    }
    std::unique_ptr<ICommand> createCommand() const override {
        return std::make_unique<PostgreSQLCommand>();
    }
};


void fetchUsers(const IDatabaseFactory& dbFactory) {
    std::cout << "Starting Database Operations...\n";
    
  
    auto connection = dbFactory.createConnection();
    auto command = dbFactory.createCommand();

    connection->open();
    command->execute("SELECT * FROM users;");
    
    std::cout << "Operations completed.\n\n";
}

int main() {
    std::cout << "--- Testing with MySQL ---\n";
    MySQLFactory mysqlFactory;
    fetchUsers(mysqlFactory);

    std::cout << "--- Testing with PostgreSQL ---\n";
    PostgreSQLFactory pgFactory;
    fetchUsers(pgFactory);

    return 0;
}
