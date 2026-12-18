module;

#include <list>
#include <string>
#include <memory>
#include <set>

export module message_sending;
using namespace std::literals::string_literals;


export enum class MessageType { Letter, Email };

export class Message;
export class User;

class User {
    std::string name_;
    std::list<std::unique_ptr<Message>> inbox_; // because it is quick to add/delete element

public:
    explicit User(std::string name) : name_(std::move(name)) {}
    User(const User&) = delete;
    User& operator = (const User&) = delete;
    ~User();

    [[nodiscard]] const std::string& name() const {
        return name_;
    }

    [[nodiscard]] const auto& inbox() const {
        return inbox_;
    }

    void receive(std::unique_ptr<Message> m);
    void send_message(/* ... */) {}
};

class Message {
    const User* sender_;
    User* recipient_; // recipient cannot be const because he will receive the message
    std::string text_;

public:
    Message(const User& sender, User& recipient, std::string text)
        : sender_(&sender), recipient_(&recipient), text_(std::move(text)) {}

    virtual ~Message() = default;

    [[nodiscard]] const User* sender() const {
        return sender_;
    }
    [[nodiscard]] User* recipient() {
        return recipient_;
    }
    [[nodiscard]] const User* recipient() const {
        return recipient_;
    }
    [[nodiscard]] const std::string& text() const {
        return text_;
    }

    [[nodiscard]] virtual MessageType type() const = 0;
    [[nodiscard]] virtual double cost() const = 0;

    /// only Message attributes are compared!!!
    friend bool operator == (const Message& a, const Message& b) {
        return a.type() == b.type()
            && a.text() == b.text()
            && a.cost() == b.cost()
            && a.sender() == b.sender()
            && a.recipient() == b.recipient();
    }
};

inline User::~User() = default;

inline void User::receive(std::unique_ptr<Message> m) {
    inbox_.push_back(std::move(m));
}



export class Email: public Message {
    std::string subject_;
    static constexpr double email_cost = 0.0;

public:
    Email(const User& sender, User& recipient, std::string text, std::string subject)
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
    Letter(const User& sender, User& recipient, std::string text, std::string address)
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




export class MessageService {
    // list is like std::queue, but we can access any element - we need to calculate the total cost
    // and it is illogical to store and update it (total cost) because it won't be used really often
    std::list<std::unique_ptr<Message>> message_queue;
    std::set<const User*> users;

public:
    auto log_in(const User* u) {
        return users.insert(u).second;
    }

    [[nodiscard]] const auto& get_users() const {
        return users;
    }

    void enqueue(std::unique_ptr<Message> msg) {
        if (!users.contains(msg->recipient())) {
            throw std::logic_error("No such user");
        }
        message_queue.push_back(std::move(msg));
    }

    [[nodiscard]] size_t pending_count() const {
        return message_queue.size();
    }

    [[nodiscard]] double total_cost() const {
        double counter = 0.0;
        for (const auto& message : message_queue) {
            counter += message->cost();
        }
        return counter;
    }

    void deliver_next() {
        if (message_queue.empty()) {
            throw std::logic_error("No message to deliver");
        }
        auto current = std::move(message_queue.front());
        message_queue.pop_front();

        auto recip = current->recipient();
        if (!recip) { /// unreacheable. Just to avoid errors in the future
            throw std::logic_error("recipient is null");
        }
        recip->receive(std::move(current));
    }
};