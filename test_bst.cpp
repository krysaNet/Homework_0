#include "doctest.h"
#include <stdexcept>
#include <vector>
import my_set;
using namespace std;

TEST_CASE("BST") {
    /*
     * template<typename T> class Set
     *  public functions:
     *    size_t size() const
     *    bool empty() const
     *    void clear()
     *    void insert(T x)
     *    Set<T>::iterator begin() const
     *    Set<T>::iterator end() const
     *    void erase(Set<T>::iterator it)
     *    Set<T>::iterator find(const T& x) const
     *    void erase(const T& x)
     *    bool contains(const T& x) const
     *
     *  there is iterator with public functions:
     *    const T& operator * () const
     *    bool operator == (const Set<T>::iterator& x) const
     *    Set<T>::iterator operator ++ ()
     */

    Set<int> st;
    Set<int> other;

    SUBCASE("Empty set") {
        {
            INFO("size, empty");
            CHECK(st.empty());
            CHECK(st.size() == 0);
        }

        {
            INFO("clear");
            st.clear();
            CHECK(st.empty());
        }

        {
            INFO("iterator related");
            CHECK(st.begin() == st.end());
            CHECK_THROWS_AS(st.erase(st.end()), invalid_argument);
            CHECK_THROWS_AS(st.erase(other.end()), invalid_argument);
        }

        {
            INFO("value related");
            CHECK_THROWS_AS(st.erase(52), out_of_range);
            CHECK(st.find(52) == st.end());
            CHECK(!st.contains(52));
        }
    }

    SUBCASE("Normal") {
        {
            INFO("insert");
        #define Insert(x) CHECK_NOTHROW(st.insert(x))
            /// inserting numbers of 1..=9
            Insert(7);
            Insert(1);
            Insert(8);
            Insert(4);
            Insert(3);
            Insert(6);
            Insert(1);
            Insert(4);
            Insert(8);
            Insert(1);
            Insert(3);
            Insert(7);
            Insert(2);
            Insert(4);
            Insert(5);
            Insert(9);
        #undef Insert
        }

        {
            INFO("erase");
            CHECK_NOTHROW(st.erase(1));
            CHECK_NOTHROW(st.erase(3));
            CHECK_THROWS_AS(st.erase(1), out_of_range);
            CHECK_NOTHROW(st.erase(st.begin()));

            CHECK_THROWS_AS(st.erase(other.end()), invalid_argument);

            other.insert(10);
            CHECK_THROWS_AS(st.erase(other.begin()), invalid_argument);
        }

        {
            INFO("find");
            CHECK(st.find(1) == st.end());
            CHECK(st.find(4) == st.begin());
        }

        {
            INFO("iterator operators");
            vector<int> v;
            for (auto el : st) { // it is test of begin, end, ++ and != or ==
                v.emplace_back(el);
            }
            CHECK(v == vector{4, 5, 6, 7, 8, 9});
            auto it = st.end();
            CHECK_THROWS_AS(++it, out_of_range);

            CHECK_THROWS_AS(*st.end(), out_of_range);
        }

        {
            INFO("size, empty");
            CHECK(st.size() == 6);
            CHECK(!st.empty());
        }

        {
            INFO("clear");
            st.clear();
            CHECK(st.empty());
            CHECK(st.size() == 0);

            CHECK_NOTHROW(st.insert(533)); // tree is alive
        }
    }
}