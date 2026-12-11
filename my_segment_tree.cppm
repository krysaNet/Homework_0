module;

#include <memory>
#include <utility>
#include <vector>
#include <optional>
#include <stdexcept>

export module my_segment_trie;
using namespace std;

template<typename T>
auto get_nd_data(pair<T, size_t> x, pair<T, size_t> y) {
    return x > y ? x : y;
}

template<typename T>
struct node {
    T data;
    size_t idx;
    size_t l, r;
    shared_ptr<node> left = nullptr;
    shared_ptr<node> right = nullptr;
    node* parent;

    explicit node(T d, size_t i, node* p = nullptr) :
        data(std::move(d)), idx(i), l(i), r(i), parent(p) {}

    explicit node(shared_ptr<node> n, node* p = nullptr) :
        node(n -> data, n -> idx, p) {
        left = std::move(n);
        l = left -> l;
        r = left -> r;
        left -> parent = this;
    }

    explicit node(shared_ptr<node> n1, shared_ptr<node> n2, node* p = nullptr) :
        data(get_nd_data<T>({n1->data, n1->idx}, {n2->data, n2->idx}).first),
        idx (get_nd_data<T>({n1->data, n1->idx}, {n2->data, n2->idx}).second),
        l(n1->l), r(n2->r),
        left(std::move(n1)), right(std::move(n2)), parent(p) {
        left->parent = this;
        right->parent = this;
    }

    void update() {
        if (!parent) return;
        if (parent -> l == parent -> r) {
            parent -> data = data;
        }
        else {
            auto lft =
                make_pair(parent -> left -> data, parent -> left -> idx);
            auto rgh =
                make_pair(parent -> right -> data, parent -> right -> idx);
            auto p = get_nd_data(lft,rgh);
            parent -> data = std::move(p.first);
            parent -> idx = p.second;
        }

        parent -> update();
    }
};


export template<typename T>
class SegmentTree {
    shared_ptr<node<T>> root;

public:
    explicit SegmentTree(const vector<T>& v) {
        if (v.empty()) {
            root = nullptr;
            return;
        }

        vector<shared_ptr<node<T>>> level;
        level.reserve(v.size());

        for (size_t i = 0; i < v.size(); ++i) {
            level.push_back(make_shared<node<T>>(v[i], i));
        }

        while (level.size() > 1) {
            vector<shared_ptr<node<T>>> next;
            next.reserve((level.size() + 1) / 2);

            for (size_t i = 0; i < level.size(); i += 2) {
                if (i + 1 < level.size()) {
                    next.push_back(make_shared<node<T>>(level[i], level[i + 1]));
                } else {
                    next.push_back(make_shared<node<T>>(level[i]));
                }
            }

            level = std::move(next);
        }

        root = level[0];
    }

    [[nodiscard]] pair<T, size_t> get_max(size_t l, size_t r) const {
        if (!root || l > r || l < root -> l || r > root -> r) {
            throw std::out_of_range("SegTree: out of range");
        }
        auto q = query(root, l, r);
        if (q == nullopt) { // unreachable
            throw std::out_of_range("SegTree: out of range");
        }
        return std::move(q.value());
    }

    void update(size_t idx, T val) {
        if (!root || idx < root -> l || idx > root -> r) {
            throw std::out_of_range("SegTree idx is out of range");
        }

        auto curr = root;

        while (curr -> left) {
            if (curr -> right && idx > curr -> left -> r) {
                curr = curr -> right;
            }
            else {
                curr = curr -> left;
            }
        }

        curr -> data = std::move(val);
        curr -> update();
    }

private:
    static optional<pair<T, size_t>>
    query(const shared_ptr<node<T>>& v, const size_t ql, const size_t qr) {
        if (!v || v -> r < ql || v -> l > qr) {
            return nullopt;
        }

        if (ql <= v -> l && v -> r <= qr) {
            return make_pair(v -> data, v -> idx);
        }

        auto left_res  = query(v -> left,  ql, qr);
        auto right_res = query(v -> right, ql, qr);

        if (left_res == nullopt)  return right_res;
        if (right_res == nullopt) return left_res;

        return get_nd_data(std::move(left_res).value(), std::move(right_res).value());
    }
};