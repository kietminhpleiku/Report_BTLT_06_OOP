// Name: Đặng Tuấn Kiệt - Student ID: 25120085
#include <cctype>
#include <iostream>
#include <memory>
#include <string>
#include <vector>
using namespace std;

class Channel {
public:
    virtual ~Channel() = default;
    virtual void send(const string& to, const string& msg) const = 0;
};

class EmailChannel : public Channel {
public:
    void send(const string& to, const string& msg) const override {
        cout << "[EMAIL] to " << to << ": " << msg << "\n";
    }
};

class SmsChannel : public Channel {
public:
    void send(const string& to, const string& msg) const override {
        cout << "[SMS]   to " << to << ": " << msg << "\n";
    }
};

class PushChannel : public Channel {
public:
    void send(const string& to, const string& msg) const override {
        cout << "[PUSH]  to " << to << ": " << msg << "\n";
    }
};

class ChannelDecorator : public Channel {
protected:
    unique_ptr<Channel> inner;
public:
    explicit ChannelDecorator(unique_ptr<Channel> c) : inner(move(c)) {}
};

class UrgentDecorator : public ChannelDecorator {
public:
    using ChannelDecorator::ChannelDecorator;
    void send(const string& to, const string& msg) const override {
        inner->send(to, "!!! URGENT !!! " + msg);
    }
};

class EncryptedDecorator : public ChannelDecorator {
public:
    using ChannelDecorator::ChannelDecorator;
    void send(const string& to, const string& msg) const override {
        string enc = msg;
        for (char& ch : enc) {
            if (isalpha((unsigned char)ch)) {
                ch = (ch - 'a' + 3) % 26 + 'a';
            }
        }
        inner->send(to, "<enc>" + enc);
    }
};

class LoggingDecorator : public ChannelDecorator {
public:
    using ChannelDecorator::ChannelDecorator;
    void send(const string& to, const string& msg) const override {
        cout << "(log) sending to " << to << "\n";
        inner->send(to, msg);
    }
};

class Notifier {
    unique_ptr<Channel> channel;
public:
    explicit Notifier(unique_ptr<Channel> c) : channel(move(c)) {}
    void setChannel(unique_ptr<Channel> c) { channel = move(c); }
    void notify(const string& to, const string& msg) const { channel->send(to, msg); }
};

int main() {
    cout << "Name: Đặng Tuấn Kiệt | ID: 25120085\n";
    Notifier n(make_unique<EmailChannel>());
    n.notify("an@example.com", "hello");

    n.setChannel(make_unique<UrgentDecorator>(make_unique<SmsChannel>()));
    n.notify("0901234567", "server down");

    n.setChannel(make_unique<LoggingDecorator>(
        make_unique<EncryptedDecorator>(
            make_unique<UrgentDecorator>(make_unique<PushChannel>()))));
    n.notify("device-42", "abc xyz");
    return 0;
}
