module;

#include <list>
#include <string>
#include <memory>

export module message_sending;
using namespace std::literals::string_literals;


export enum class MessageType { Letter, Email };

export class Message;
export class User;

class User {
    std::string name_;
    std::list<std::unique_ptr<Message>> inbox_;

public:
    explicit User(std::string name) : name_(std::move(name)) {}
    User(const User&) = delete;
    User& operator = (const User&) = delete;
    ~User();

    [[nodiscard]] const std::string& name() const {
        return name_;
    }

    void receive(std::unique_ptr<Message> m);
    void send_message(/* ... */) {}
};

class Message {
    const User* sender_;
    const User* recipient_;
    std::string text_;

public:
    Message(const User& sender, const User& recipient, std::string text)
        : sender_(&sender), recipient_(&recipient), text_(std::move(text)) {}

    virtual ~Message() = default;

    [[nodiscard]] const User& sender() const {
        return *sender_;
    }
    [[nodiscard]] const User& recipient() const {
        return *recipient_;
    }
    [[nodiscard]] const std::string& text() const {
        return text_;
    }

    [[nodiscard]] virtual MessageType type() const = 0;
    [[nodiscard]] virtual double cost() const = 0;
};

inline User::~User() = default;

inline void User::receive(std::unique_ptr<Message> m) {
    inbox_.push_back(std::move(m));
}



export class Email: public Message {
    std::string subject_;
    static constexpr double email_cost = 0.0;

public:
    Email(const User& sender, const User& recipient, std::string text, std::string subject)
        : Message(sender, recipient, std::move(text)),
          subject_(std::move(subject)) {}

    [[nodiscard]] MessageType type() const override {
        return MessageType::Email;
    }

    [[nodiscard]] double cost() const override {
        return email_cost;
    }

    [[nodiscard]] const std::string& subject() const {
        return subject_;
    }

    [[nodiscard]] std::string preview() const {
        static constexpr size_t preview_len = 20;
        return text().size() <= preview_len ? text()
            : text().substr(0, preview_len) + "..."s;
    }
};

export class Letter: public Message {
    static constexpr double letter_cost = 100.0;
    std::string address_;

public:
    Letter(const User& sender, const User& recipient, std::string text, std::string address)
        : Message(sender, recipient, std::move(text)), address_(std::move(address)) {}

    [[nodiscard]] MessageType type() const override {
        return MessageType::Letter;
    }

    [[nodiscard]] double cost() const override {
        return letter_cost;
    }

    [[nodiscard]] const std::string& address() const {
        return address_;
    }
};

