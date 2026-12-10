#include "doctest.h"
#include <stdexcept>
import my_list;
using namespace std;

TEST_CASE("List") {
    /*
    * template<typename T> class List
    *
    * public functions:
    *   void push_back(T val)
    *   void push_front(T val)
    *   void clear()
    *   void pop_back()
    *   void pop_front()
    *   List<T>::iterator begin()
    *   List<T>::iterator end()
    *   List<T>::iterator last()
    *   List<T>::iterator it(const std::size_t idx)
    *   void erase(iterator& it)
    *   void erase(const std::size_t idx)
    *   void insert_before(T val, iterator it)
    *   void insert_before(T val, const std::size_t idx)
    *   size_t size() const
    *   bool empty() const
    *
    * iterator functions:
    *   bool operator == (const iterator& it) const
    *   void erase()
    *   T& operator * ()
    *   List<T>::iterator operator ++ ()
    *   List<T>::iterator operator -- ()
    *   void push_after_this(T val)
    */

    List<int> lst;
    List<int> other;

    SUBCASE("Empty List") {
        {
            INFO("size, empty");
            CHECK(lst.empty());
            CHECK(lst.size() == 0);
        }
        {
            INFO("clear");
            lst.clear();
            CHECK(lst.empty());
        }
        {
            INFO("iterator related");
            CHECK(lst.begin() == lst.end());
            auto it = lst.end();
            CHECK_THROWS_AS(lst.erase(it), out_of_range);
            // iterator is forwarded by const ref!!!
            CHECK_THROWS_AS(other.erase(it), invalid_argument);

            CHECK_THROWS_AS(lst.last(), out_of_range);
        }
        {
            INFO("index related");
            CHECK_THROWS_AS(lst.erase(0), out_of_range);
        }
    }
}