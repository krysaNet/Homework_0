#include "doctest.h"
#include <stdexcept>
import my_stack;
using namespace std;

TEST_CASE("Stack") {
    /*
     * template<typename T> class Stack
     *  public functions:
     *     void push(T x)
     *     void pop()
     *     T& top()
     *     const T& top() const
     *     size_t size() const
     *     bool empty() const
     */
}

TEST_CASE("Stack") {
    Stack<int> s;

    {
        INFO("Initial");
        CHECK(s.empty());
        CHECK(s.size() == 0);
        CHECK_THROWS_AS(s.pop(), out_of_range);
        CHECK_THROWS_AS(s.top(), out_of_range);
    }
    {
        INFO("push");
        s.push(10);
        CHECK(!s.empty());
        CHECK(s.size() == 1);
        CHECK(s.top() == 10);

        s.push(20);
        CHECK(s.size() == 2);
        CHECK(s.top() == 20);

        s.push(30);
    }
    {
        INFO("pop");
        CHECK(s.top() == 30);
        s.pop();
        CHECK(s.size() == 2);
        CHECK(s.top() == 20);

        s.pop();
        CHECK(s.size() == 1);
        CHECK(s.top() == 10);

        s.pop();
        CHECK(s.size() == 0);
        CHECK(s.empty());


        CHECK_THROWS_AS(s.pop(), out_of_range);
        CHECK_THROWS_AS(s.top(), out_of_range);
    }

    {
        INFO("T& top");
        s.push(5);
        s.push(10);

        s.top() = 99;
        CHECK(s.top() == 99);
        CHECK(s.size() == 2);
    }
    {
        INFO("const T& top()");
        Stack<int> s1;
        s1.push(42);
        s1.push(100);

        const Stack<int>& const_s = s1;
        CHECK(!const_s.empty());
        CHECK(const_s.size() == 2);
        CHECK(const_s.top() == 100);
    }
}