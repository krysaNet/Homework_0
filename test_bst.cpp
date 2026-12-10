#include "doctest.h"
#include "stdexcept"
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
            INFO("size, etc.");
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
}