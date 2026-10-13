#include <iostream>
#include <memory>

class Expression {
public:
    virtual ~Expression() = default;
    virtual int evaluate() const = 0;
};


class Number : public Expression {
private:
    int value;
public:
    Number(int val) : value(val) {}
    int evaluate() const override {
        return value;
    }
};


class Add : public Expression {
private:
    std::shared_ptr<Expression> left;
    std::shared_ptr<Expression> right;
public:
    Add(std::shared_ptr<Expression> l, std::shared_ptr<Expression> r) : left(l), right(r) {}
    int evaluate() const override {
        return left->evaluate() + right->evaluate();
    }
};

class Multiply : public Expression {
private:
    std::shared_ptr<Expression> left;
    std::shared_ptr<Expression> right;
public:
    Multiply(std::shared_ptr<Expression> l, std::shared_ptr<Expression> r) : left(l), right(r) {}
    int evaluate() const override {
        return left->evaluate() * right->evaluate();
    }
};


int main() {
    std::cout << "Task: Evaluate the expression (5 + 3) * 2\n";

    auto val5 = std::make_shared<Number>(5);
    auto val3 = std::make_shared<Number>(3);
    auto val2 = std::make_shared<Number>(2);

    auto addition = std::make_shared<Add>(val5, val3);

    auto finalExpression = std::make_shared<Multiply>(addition, val2);

    std::cout << "Result = " << finalExpression->evaluate() << "\n";

    return 0;
}
