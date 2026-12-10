#include "doctest.h"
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
}