#include "doctest.h"
#include <string>
import my_trie;
using namespace std;

TEST_CASE("Trie: main testcase") {
    /*
     * class Trie
     *  public functions:
     *     size_t size() const
     *     bool empty() const
     *     insert(const string& s)
     *     bool starts_with(const string& s) const
     *     bool contains(const string& s) const
     */

    Trie trie;

    {
        INFO("Initial");
        CHECK(trie.empty());
        CHECK(trie.size() == 0);
        CHECK(trie.starts_with(""s)); // anything starts with empty string
        CHECK_FALSE(trie.contains(""s));
        CHECK_FALSE(trie.contains("a"s));
        CHECK_FALSE(trie.starts_with("a"s));
    }

    {
        INFO("insert, contains");
        trie.insert("apple"s);

        CHECK_FALSE(trie.empty());
        CHECK(trie.size() == 1);
        CHECK(trie.contains("apple"));
        CHECK_FALSE(trie.contains("app"));
        CHECK_FALSE(trie.contains("apples"));


        trie.insert("apple");
        trie.insert("apple");

        CHECK(trie.size() == 1);
        CHECK(trie.contains("apple"));


        trie.insert("cat");
        trie.insert("dog");
        trie.insert("bird");

        CHECK(trie.size() == 4);
        CHECK(trie.contains("cat"));
        CHECK(trie.contains("dog"));
        CHECK(trie.contains("bird"));
        CHECK_FALSE(trie.contains("fish"));
    }

    {
        INFO("starts_with");
        {
            INFO("Initial starts_with");

            CHECK(trie.starts_with(""));
            CHECK(trie.starts_with("a"));
            CHECK(trie.starts_with("ap"));
            CHECK(trie.starts_with("app"));
            CHECK(trie.starts_with("appl"));
            CHECK(trie.starts_with("apple"));

            CHECK_FALSE(trie.starts_with("apples"));
            CHECK_FALSE(trie.starts_with("z"));
        }

        {
            INFO("starts_with; inserting some prefix");

            trie.insert("app");
            CHECK(trie.size() == 5);
            CHECK(trie.contains("app"));
            CHECK(trie.contains("apple"));
            CHECK(trie.starts_with("app"));
        }

        {
            INFO("starts_with; inserting some postfix");

            trie.insert("application");
            CHECK(trie.size() == 6);
            CHECK(trie.contains("apple"));
            CHECK(trie.contains("application"));
            CHECK_FALSE(trie.contains("applic"));
            CHECK(trie.starts_with("applic"));
        }
    }
}

TEST_CASE("Trie: boundary conditions") {
    Trie trie;

    SUBCASE("Empty string") {
        trie.insert("");

        CHECK_FALSE(trie.empty());
        CHECK(trie.size() == 1);
        CHECK(trie.contains(""));
        CHECK(trie.starts_with(""));
    }

    SUBCASE("One simbol strings, and register") {
        trie.insert("a");
        trie.insert("A");

        CHECK(trie.size() == 2);
        CHECK(trie.contains("a"));
        CHECK(trie.contains("A"));
        CHECK_FALSE(trie.contains("b"));
    }

    SUBCASE("Digits, etc.") {
        trie.insert("hello world!");
        trie.insert("123-456");

        CHECK(trie.size() == 2);
        CHECK(trie.contains("hello world!"));
        CHECK(trie.starts_with("hello "));
        CHECK(trie.contains("123-456"));
        CHECK(trie.starts_with("123-"));
    }
}
