#include "doctest.h"
#include <memory>
#include <stdexcept>
import message_sending;
using namespace std;

TEST_CASE("User, Message, Email and Letter") {
    /*
     * class User
     *  public functions to test:
     *     explicit User(std::string name)
     *     const std::string& name() const
     *     void receive(std::unique_ptr<Message> m);
     */

    User u("username"s);
    User u2{"username2"s};

    {
        INFO("User");
        CHECK(u.name() == "username"s);
    }

    /*
     * class Message
     *  public functions:
     *     Message(const User& sender, const User& recipient, std::string text)
     *     const User& sender() const
     *     const User& recipient() const
     *     const std::string& text() const
     *     virtual std::string type() const = 0
     *     virtual double cost() const = 0
     *
     * class Email: public Message
     *     const std::string& subject() const
     *     std::string preview() const
     *
     * class Letter: public Message
     *     const std::string& address() const
     */

    {
        INFO("Email");
        auto msg = "msg"s;
        auto subj = "subj"s;
        unique_ptr<Message> email = make_unique<Email>(u, u, msg, subj);
        CHECK(email -> type() == MessageType::Email);

        CHECK_NOTHROW(u.receive(std::move(email)));
        CHECK_NOTHROW(u.receive(make_unique<Email>(u, u, msg, subj)));

        Email e1{u, u, msg, subj};
        CHECK(e1.type() == MessageType::Email);
        CHECK(e1.subject() == subj);
        CHECK(e1.text() == msg);
        CHECK(e1.sender() == &u);
        CHECK(e1.recipient() == &u);
        CHECK(e1.preview() == msg);
        CHECK(e1.cost() == 0.0);

        auto msg2 = "msg2_ISUVCBNIU:BVNci:ZSUPHNcIOJhuihnzvuinconuvs;euhrfsnb"s;
        Email e2{u, u2, msg2, subj};
        CHECK(e2.text() == msg2);
        CHECK(e2.sender() == &u);
        CHECK(e2.recipient() == &u2);
        CHECK(e2.preview() == msg2.substr(0, 20)+"..."s);
    }
    {
        INFO("Letter");
        unique_ptr<Message> letter = make_unique<Letter>(u, u, "msg"s, "sddr"s);
        CHECK(letter -> type() == MessageType::Letter);

        CHECK_NOTHROW(u.receive(std::move(letter)));
        CHECK_NOTHROW(u.receive(make_unique<Letter>(u, u, "msg"s, "sddr"s)));

        Letter l{u, u2, "msg"s, "sddr"};
        CHECK(l.type() == MessageType::Letter);
        CHECK(l.address() == "sddr"s);
        CHECK(l.text() == "msg"s);
        CHECK(l.sender() == &u);
        CHECK(l.recipient() == &u2);
        CHECK(l.cost() == 100.0);
    }
}


TEST_CASE("MessageService") {
    MessageService m;
    User u("username"s);

    {
        INFO("Empty");

        CHECK(m.pending_count() == 0);
        CHECK(m.total_cost() == 0);
        CHECK(m.get_users().empty());

        auto msg = make_unique<Letter>(u, u, "msg"s, "sddr"s);
        CHECK_THROWS_AS(m.enqueue(std::move(msg)), std::logic_error);

        auto msg2 = make_unique<Email>(u, u, "msg"s, "subj"s);
        CHECK_THROWS_AS(m.enqueue(std::move(msg2)), std::logic_error);
    }
    {
        INFO("Normal");

        CHECK(m.log_in(&u));
        CHECK(!m.log_in(&u)); // the user is already logged in

        CHECK(m.get_users().size() == 1);
        CHECK(m.get_users().contains(&u));
        CHECK(m.pending_count() == 0);

        auto msg = make_unique<Letter>(u, u, "msg"s, "sddr"s);
        CHECK_NOTHROW(m.enqueue(std::move(msg)));

        auto msg2 = make_unique<Email>(u, u, "msg"s, "subj"s);
        CHECK_NOTHROW(m.enqueue(std::move(msg2)));

        CHECK(m.pending_count() == 2);
        CHECK(m.total_cost() == 0.0+100.0);
        CHECK(m.get_users().size() == 1);
    }
}