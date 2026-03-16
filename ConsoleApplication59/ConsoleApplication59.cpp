#include <iostream>
#include <string>
#include <algorithm>
#include <memory>

class IMessage {
public:
    virtual ~IMessage() = default;
    virtual std::string get() const = 0;
};

class SMessage : public IMessage {
    std::string text;
public:
    SMessage(std::string t) : text(t) {}
    std::string get() const override { return text; }
};

class MessageDecorator : public IMessage {
protected:
    std::unique_ptr<IMessage> wrapper;
public:
    MessageDecorator(std::unique_ptr<IMessage> msg) : wrapper(std::move(msg)) {}
};


class ImportantMessage : public MessageDecorator {
public:
    using MessageDecorator::MessageDecorator;
    std::string get() const override { return "{Important} " + wrapper->get(); }
};
class SignedMessage : public MessageDecorator {
public:
    using MessageDecorator::MessageDecorator;
    std::string get() const override { return wrapper->get() + " --Admin"; }

};
class UpperCaseMessage : public MessageDecorator {
public:
    using MessageDecorator::MessageDecorator;
    std::string get() const override {
        std::string s = wrapper->get();
        std::transform(s.begin(), s.end(), s.begin(), ::toupper);
        return s;
    }
};
class StarMessage : public MessageDecorator {
public:
    using MessageDecorator::MessageDecorator;
    std::string get() const override {
        std::string s = wrapper->get();
        for (char& c : s) if (std::isalpha(c)) c = '*';
        return s;
    }
};

class BracketMessage : public MessageDecorator {
public:
    using MessageDecorator::MessageDecorator;
    std::string get() const override { return "[" + wrapper->get() + "]"; }
};




int main() {
    std::unique_ptr<IMessage> msg = std::make_unique<SMessage>("Server is down");
    msg = std::make_unique<ImportantMessage>(std::move(msg));
    msg = std::make_unique<SignedMessage>(std::move(msg));
    std::cout << "Base + Important + Signed: " << msg->get() << std::endl;

    msg = std::make_unique<UpperCaseMessage>(std::move(msg));
    msg = std::make_unique<BracketMessage>(std::move(msg));
    std::cout << "Full decorated: " << msg->get() << std::endl;

}