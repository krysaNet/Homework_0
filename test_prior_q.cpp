#include "doctest.h"
#include <stdexcept>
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
     *    auto pop()
     */

    PriorityQueue<int> pq;
    PriorityQueue<int> pq2;

    SUBCASE("Empty") {
        {
            INFO("copy, size and empty");

            CHECK(pq.empty());
            CHECK_NOTHROW(pq = pq); // ошибка компиляции здесь
            CHECK_NOTHROW(pq = pq2);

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
}