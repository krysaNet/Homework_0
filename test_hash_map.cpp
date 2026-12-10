#include "doctest.h"
#include <string>
#include <set>
#include <stdexcept>
import my_hash_map;
using namespace std;

TEST_CASE("HashMap") {
    /*
     * template<typename K, typename V> class HashMap
     * public functions:
     *   size_t size() const
     *   size_t capacity() const
     *   bool empty() const
     *   bool insert(std::pair<K, V> p)
     *   template<typename X, typename Y> bool emplace(X&& k, Y&& v)
     *   bool contains(const K& key) const
     *   V* find(const K& key)
     *   V* find(const K& key) const
     *   const V& get_elem(const K& key) const
     *   void set_elem(const K& key, V val)
     *   template<typename Func> void for_each(Func&& f) const
     *   bool erase_bool(const K& key)
     *   void erase(const K& key)
     *   void clear()
     */
    HashMap<int, string> map;

    SUBCASE("Empty") {
        {
            INFO("size, etc.");

            CHECK(map.empty());
            CHECK(map.size() == 0);
            CHECK(map.capacity() == 8);
            // Default capacity is 8 (see HashMap module)
        }

        {
            INFO("find, etc.");

            CHECK(map.find(52) == nullptr);
            CHECK_THROWS_AS(map.get_elem(52), out_of_range);
        }

        {
            INFO("erase, etc.");

            CHECK(!map.erase_bool(52));
            CHECK_THROWS_AS(map.get_elem(52), out_of_range);
        }

        {
            INFO("clear for empty map");

            CHECK_NOTHROW(map.clear());
            CHECK(map.empty());
            CHECK(map.size() == 0);
            CHECK(map.capacity() == 8);
        }

        {
            INFO("for_each for empty map");

            set<pair<int, string>> set;

            map.for_each([&](const auto& pr) {  set.insert(pr);  });

            CHECK(set.size() == map.size());
        }
    }

    SUBCASE("Normal") {
        {
            INFO("emplace and insert");

            map.emplace(1, "1"s);
            map.emplace(2, "2"s);
            map.emplace(3, "3"s);

            map.insert(make_pair(4, "4"s));
            map.insert(make_pair(5, "5"));

            CHECK(!map.empty());
            CHECK(map.size() == 5);
            CHECK(map.capacity() == 8);
        }

        {
            INFO("emplace cstring");

            map.emplace(9, "9");
            map.emplace(7, "7");
            map.emplace(6, "6");
            map.emplace(8, "8");

            CHECK(map.size() == 9);
            CHECK(map.capacity() == 16);
        }

        {
            INFO("erase and erase_bool"); // there is one for empty map

            CHECK_NOTHROW(map.erase(2));
            CHECK(map.size() == 8);
            CHECK_THROWS_AS(map.erase(52), out_of_range);

            CHECK(map.erase_bool(2) == false);
            CHECK(map.size() == 8);

            CHECK(map.erase_bool(3) == true);
            CHECK(map.size() == 7);
            CHECK(map.capacity() == 16);
        }

        {
            INFO("contains");

            CHECK(map.contains(4));
            CHECK(map.contains(5));
            CHECK(!map.contains(2));
        }

        {
            INFO("find");

            if (auto* p = map.find(4)) CHECK(*p == "4"s);
            else FAIL("find(4) returned nullptr");

            CHECK(map.find(2) == nullptr);
        }

        {
            INFO("get_elem");

            CHECK(map.get_elem(5) == "5"s);

            CHECK_THROWS_AS(map.get_elem(52), out_of_range);
        }

        {
            INFO("set_elem");

            auto val = "533"s;
            map.set_elem(9, val);
            CHECK(map.get_elem(9) == val);

            map.set_elem(9, "9"); // to help for_each test

            map.set_elem(10, "10");
            CHECK(map.get_elem(10) == "10"s);
        }

         {
            INFO("for_each"); // there is one for empty map (after clear)

             set<pair<int, string>> set;

             map.for_each([&](const auto& pr) {  set.insert(pr);  });

             CHECK(set.size() == map.size());

            auto contains_num = [&](int n) {
                return set.contains(std::make_pair(n, std::to_string(n)));
            };

            CHECK(contains_num(1));
            CHECK(!contains_num(2));
            CHECK(!contains_num(3));
            CHECK(contains_num(4));
            CHECK(contains_num(5));
            CHECK(contains_num(6));
            CHECK(contains_num(7));
            CHECK(contains_num(8));
            CHECK(contains_num(9));
            CHECK(contains_num(10));
        }

        {
            INFO("clear");

            map.clear();
            CHECK(map.empty());
            CHECK(map.size() == 0);
            CHECK(map.capacity() == 8);
        }
    }
}
