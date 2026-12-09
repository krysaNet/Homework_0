#define DOCTEST_CONFIG_IMPLEMENT_WITH_MAIN
#include "doctest.h"
#include <string>
import my_hash_map;

TEST_CASE("HashMap") {
    /*
     * template<typename K, typename V> class HashMap
     * functions:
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
    HashMap<int, std::string> map;
}
