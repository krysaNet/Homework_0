#include "doctest.h"
#include <stdexcept>
#include <vector>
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
            INFO("size, empty, clear");
            CHECK(lst.empty());
            CHECK(lst.size() == 0);
            lst.clear();
            CHECK(lst.empty());
        }
        {
            INFO("pop on empty");
            CHECK_THROWS_AS(lst.pop_back(), out_of_range);
            CHECK_THROWS_AS(lst.pop_front(), out_of_range);
        }
        {
            INFO("iterator related");
            CHECK(lst.begin() == lst.end());
            auto it = lst.end();
            CHECK_THROWS_AS(lst.erase(it), out_of_range);
            CHECK_THROWS_AS(other.erase(it), invalid_argument);
            CHECK_THROWS_AS(lst.last(), out_of_range);

            // Вставка в конец (перед end) должна работать даже на пустом списке
            lst.insert_before(10, it);
            CHECK(lst.size() == 1);
            CHECK(*lst.begin() == 10);
            lst.clear();

            CHECK_THROWS_AS(lst.insert_before(10, other.end()), invalid_argument);
        }
        {
            INFO("index related");
            CHECK_THROWS_AS(lst.erase(0), out_of_range);
            CHECK(lst.it(0) == lst.end());
            CHECK_THROWS_AS(lst.insert_before(10, 1), out_of_range);

            lst.insert_before(10, 0);
            CHECK(lst.size() == 1);
            lst.clear();
        }
    }

    SUBCASE("Normal") {
        {
            INFO("push_back, push_front, size, empty");
            /// pushing numbers of 1..=4 and 6
            lst.push_back(3);
            lst.push_back(4);
            lst.push_back(6);
            lst.push_front(2);
            lst.push_front(1);
            CHECK_FALSE(lst.empty());
            CHECK(lst.size() == 5);
        }
        {
            INFO("insert_before by index and iterator");
            auto e = lst.end();
            lst.insert_before(7, e);
            lst.insert_before(5, lst.size() - 2);
            lst.insert_before(0, 0);

            // now list is 0..=7

            CHECK(lst.size() == 8);
            CHECK(*lst.it(0) == 0);
            CHECK(*lst.it(1) == 1);
            CHECK(*lst.it(lst.size() - 1) == 7);
            CHECK_THROWS_AS(*lst.it(52), out_of_range);

            CHECK_THROWS_AS(lst.insert_before(5, other.end()), invalid_argument);
        }
        {
            INFO("iterator operators");
            vector<int> v;
            for (auto el : lst) {
                v.push_back(el);
            }

            auto it = lst.end();
            while (true) {
                if (it == lst.begin()) break;
                CHECK_NOTHROW(--it);
                v.push_back(*it);
            }

            CHECK(v == vector{0, 1, 2, 3, 4, 5, 6, 7, 7, 6, 5, 4, 3, 2, 1, 0});

            auto b = lst.begin();
            auto e = lst.end();

            CHECK_THROWS_AS(*e, out_of_range);
            CHECK_THROWS_AS(++e, out_of_range);
            CHECK_THROWS_AS(--b, out_of_range);
        }
        {
            INFO("it(idx) access");

            CHECK(*lst.it(0) == 0);
            CHECK(*lst.it(1) == 1);
        }

        {
            INFO("iterator methods: push_after_this");
            auto it = lst.last();
            it.push_after_this(9);
            it.push_after_this(8);

            CHECK(*lst.it(lst.size() - 2) == 8);
            CHECK(*lst.it(lst.size() - 1) == 9);

            auto it2 = lst.end();

            CHECK_THROWS_AS(it2.push_after_this(52), invalid_argument);
            /// list is 0..=9
        }
        {
            INFO("erase");
            CHECK_NOTHROW(lst.erase(0));

            auto b = lst.begin();
            ++b;
            CHECK_NOTHROW(lst.erase(b));

            CHECK_NOTHROW(lst.begin().erase());

            /// list is 3..=9
            CHECK(*lst.it(0) == 3);

            auto e = lst.end();
            CHECK_THROWS_AS(lst.erase(e), out_of_range);
            CHECK_THROWS_AS(lst.end().erase(), out_of_range);

            CHECK_NOTHROW(lst.last().erase());
            CHECK(*(--lst.end()) == 8);

            auto l = lst.last();
            CHECK_NOTHROW(lst.erase(l));
            CHECK(*lst.last() == 7);

            // list is 3..=7
        }
        {
            INFO("some functions to pop");

            CHECK_NOTHROW(lst.pop_back());
            CHECK(*lst.last() == 6);

            CHECK_NOTHROW(lst.pop_front());
            CHECK(*lst.begin() == 4);

            CHECK(lst.size() == 3);
        }
        {
            INFO("clear");
            lst.clear();
            CHECK(lst.empty());
            CHECK(lst.size() == 0);
            CHECK(lst.begin() == lst.end());
        }
    }
}