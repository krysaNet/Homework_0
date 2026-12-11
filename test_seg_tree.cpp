#include "doctest.h"
#include <vector>
#include <stdexcept>
import my_segment_trie;
using namespace std;

TEST_CASE("SegmentTree") {
    /*
     * template<typename T> class SegmentTree
     *  public functions / constructors:
     *     explicit SegmentTree(const vector<T>& v)
     *     pair<T, size_t> get_max(size_t l, size_t r) const
     *     void update(size_t idx, T val)
     */

    /// IT IS A SEGMENT TREE TO FIND MAX!!!

    SUBCASE("Empty") {
        SegmentTree seg{vector<int>()};
        CHECK_THROWS_AS(seg.update(0, 52), out_of_range);
        CHECK_THROWS_AS(seg.update(52, 52), out_of_range);
        CHECK_THROWS_AS(seg.get_max(0, 0), out_of_range);
        CHECK_THROWS_AS(seg.get_max(0, 52), out_of_range);
    }

    SUBCASE("Query") {
        vector data{-1, 0, 1, 2, 3, 4, 5, 4, 3, 2, 1, 0};
        SegmentTree seg{data};

        {
            INFO("Usual query");

            CHECK(seg.get_max(0, 11) == pair<int, size_t>(5, 5+1));

            CHECK(seg.get_max(0, 5+1) == pair<int, size_t>(5, 5+1));
            CHECK(seg.get_max(5+1, 10+1) == pair<int, size_t>(5, 5+1));
            CHECK(seg.get_max(2+1, 7+1) == pair<int, size_t>(5, 5+1));
            CHECK_THROWS_AS(seg.get_max(4+1, 1+1), out_of_range);
            CHECK(seg.get_max(1, 3) == pair<int, size_t>(2, 2+1));
        }
        {
            INFO("Query of single elements");
            for (size_t i = 0; i < data.size(); ++i) {
                CHECK(seg.get_max(i, i) == pair<int, size_t>(data[i], i));
            }
        }
    }
    SUBCASE("Update") {
        vector data = {1, 2, 3, 4, 5};
        SegmentTree st{data};

        st.update(2, 100);
        CHECK(st.get_max(0, 4) == pair<int, size_t>(100, 2uz));
        CHECK(st.get_max(0, 1) == pair<int, size_t>(2, 1uz));

        st.update(2, -10);
        CHECK(st.get_max(0, 4) == pair<int, size_t>(5, 4uz));
        CHECK(st.get_max(1, 3) == pair<int, size_t>(4, 3uz));

        st.update(0, 50);
        CHECK(st.get_max(0, 4) == pair<int, size_t>(50, 0uz));

        st.update(4, 60);
        CHECK(st.get_max(0, 4) == pair<int, size_t>(60, 4uz));
    }
    SUBCASE("Boundary conditions and negative numbers") {
        SUBCASE("One element") {
            vector single = {-42};
            SegmentTree st(single);

            CHECK(st.get_max(0, 0) == pair<int, size_t>(-42, 0uz));
            st.update(0, -10);
            CHECK(st.get_max(0, 0) == pair<int, size_t>(-10, 0uz));
        }

        SUBCASE("Only negative") { // you may ask: maybe neutral element is 0?
            vector data = {-100, -50, -200, -10, -30};
            SegmentTree st{data};

            CHECK(st.get_max(0, 2) == pair<int, size_t>(-50, 1uz));
            CHECK(st.get_max(0, 4) == pair<int, size_t>(-10, 3uz));
        }
    }
    SUBCASE("Equal maxes") {
        vector data = {5, 10, 10, 5, 10};
        SegmentTree st{data};

        auto res = st.get_max(0, 4);
        CHECK(res.first == 10);
        bool valid_index = (res.second == 1 || res.second == 2 || res.second == 4);
        CHECK(valid_index);
        CHECK(data[res.second] == 10);
    }
}