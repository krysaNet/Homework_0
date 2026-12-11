#include "doctest.h"
#include <stdexcept>
#include <vector>
import my_priority_queue;
using namespace std;

TEST_CASE("Priority Queue") {
    /*
     * template <typename T> class PriorityQueue
     *  public functions:
     *    PriorityQueue(const PriorityQueue& other)
     *    PriorityQueue(PriorityQueue&& other)
     *    PriorityQueue& operator = (PriorityQueue other)
     *    size_t size() const
     *    bool empty() const
     *    const T& top() const
     *    void push(T x)
     *    void push_other(PriorityQueue<T> other)
     *    void erase_top()
     *    T pop()
     */

    PriorityQueue<int> pq;
    PriorityQueue<int> pq2;

    SUBCASE("Empty") {
        {
            INFO("copy, size and empty");

            CHECK(pq.empty());
            CHECK_NOTHROW(pq = pq);
            CHECK_NOTHROW(pq = pq2);
            CHECK_NOTHROW(pq = std::move(pq2));

            CHECK(pq.empty());
            CHECK(pq.size() == 0);
        }
        {
            INFO("getting exceptions");
            CHECK_THROWS_AS(pq.top(), out_of_range);
            CHECK_THROWS_AS(pq.pop(), out_of_range);
            CHECK_THROWS_AS(pq.erase_top(), out_of_range);
        }
    }

    SUBCASE("Normal") {
        {
            INFO("push - basic");

        #define Push(x) CHECK_NOTHROW(pq.push(x))
            Push(1);
            Push(3);
            Push(4);
            Push(2);
        #undef Push

            CHECK(!pq.empty());
            CHECK(pq.size() == 4);
            CHECK(pq.top() == 4);
        }
        {
            INFO("push - copies, new max");
            CHECK_NOTHROW(pq.push(1));
            CHECK_NOTHROW(pq.push(2));
            CHECK_NOTHROW(pq.push(52));
            /// pq is  52, 4, 3, 2, 2, 1, 1

            CHECK(pq.size() == 7);
            CHECK(pq.top() == 52);
        }
        {
            INFO("pop and erase_top");
            CHECK(pq.pop() == 52);
            CHECK(pq.size() == 6);
            CHECK(pq.top() == 4);

            CHECK_NOTHROW(pq.erase_top());
            CHECK(pq.size() == 5);
            CHECK(pq.top() == 3);
        }
        {
            INFO("Copy and move");
            pq2.push(533);
            pq2.push(239);
            pq2.push(67);

            { // copy
                auto copy = pq2;
                CHECK(copy.pop() == 533); // changing the copy
                CHECK(pq2.top() == 533);
            }

            { // move
                auto tmp = std::move(pq);
                pq = std::move(pq2);
                pq2 = std::move(tmp);
            }

            CHECK(pq.top() == 533);
            CHECK(pq2.top() == 3);

            CHECK_NOTHROW(pq = pq);
            CHECK(pq.top() == 533);
            CHECK(pq.size() == 3);
        }

        PriorityQueue<int> pq1;
        pq1.push(10);
        pq1.push(40);

        PriorityQueue<int> pq3;
        pq3.push(20);
        pq3.push(50);
        pq3.push(30);

        SUBCASE("Merge by copy  (lvalue)") {
            pq1.push_other(pq3);

            CHECK(pq1.size() == 5);
            CHECK(pq3.size() == 3);

            vector<int> result;
            while (!pq1.empty()) {
                result.push_back(pq1.pop());
            }
            CHECK(result == vector{50, 40, 30, 20, 10});
        }

        SUBCASE("Merge by move (rvalue)") {
            pq1.push_other(std::move(pq3));

            CHECK(pq1.size() == 5);
            CHECK(pq1.top() == 50);
            CHECK(pq3.empty());
        }

        SUBCASE("Forwarding empty PQ to push_other") {
            PriorityQueue<int> empty_pq;
            pq1.push_other(empty_pq);

            CHECK(pq1.size() == 2);
            CHECK(pq1.top() == 40);
        }
    }
}