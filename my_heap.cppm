module;

#include <iostream>
#include <memory>
#include <algorithm>
#include <stdexcept>

export module my_heap;
using namespace std;

export enum class heap_type {min_heap, max_heap};

export template <typename T, heap_type type>
class Heap {
    static bool compare(const T& parent, const T& child) {
        if constexpr (type == heap_type::max_heap) return child > parent;
        else return child < parent;
    }

    struct node : enable_shared_from_this<node> {
        T data;
        shared_ptr<node> left = nullptr;
        shared_ptr<node> right = nullptr;
        weak_ptr<node> parent;

        node() = default;
        explicit node(T x) : data(std::move(x)) {}
        explicit node(T x, shared_ptr<node> p) : data(std::move(x)), parent(std::move(p)) {}

        void sift_up() {
            auto p = parent.lock();
            if (!p) return;

            if (compare(p -> data, data)) {
                swap(p -> data, data);
                p -> sift_up();
            }
        }

        void sift_down() {
            shared_ptr<node> target = this -> shared_from_this();

            if (left && compare(target -> data, left -> data)) {
                target = left;
            }
            if (right && compare(target -> data, right -> data)) {
                target = right;
            }

            if (target.get() != this) {
                swap(target -> data, data);
                target -> sift_down();
            }
        }
    };

    shared_ptr<node> root = nullptr;
    size_t len = 0;

    auto find_last_parent(const size_t index) const {
        if (index <= 1) return std::pair<std::shared_ptr<node>, bool>{nullptr, false};

        size_t depth = 0;
        size_t temp = index;
        while (temp > 1) {
            temp >>= 1;
            ++depth;
        }

        size_t mask = 1ULL << (depth - 1);
        auto curr = root;
        while (mask > 1) {
            if (index & mask) curr = curr -> right;
            else curr = curr -> left;
            mask >>= 1;
        }
        bool is_right = (index & 1);
        return make_pair(curr, is_right);
    }

    void insert_tree(const shared_ptr<node>& nd) {
        if (!nd) return;
        push(nd -> data);
        insert_tree(nd -> left);
        insert_tree(nd -> right);
    }

public:
    Heap() = default;

    Heap(Heap<T, type>&& other) noexcept {
        root = std::move(other.root);
        len = other.len;
        other.len = 0;
    }

    Heap(const Heap<T, type>& other) {
        insert_tree(other.root);
    }

    Heap& operator = (Heap<T, type> other) {
        std::swap(root, other.root);
        std::swap(len, other.len);
        return *this;
    }

    ~Heap() = default;

    [[nodiscard]] size_t size() const noexcept {
        return len;
    }

    [[nodiscard]] bool empty() const noexcept {
        return len == 0;
    }

    const T& top() const {
        if (empty()) {
            throw std::out_of_range("Heap is empty: cannot call top()");
        }
        return root -> data;
    }

    void push(T x) {
        if (!root) {
            root = make_shared<node>(std::move(x));
            len = 1;
        }
        else {
            auto [parent_node, is_right] = find_last_parent(len + 1);
            auto new_node = make_shared<node>(std::move(x), parent_node);

            ++len;

            if (is_right) parent_node -> right = new_node;
            else parent_node -> left = new_node;

            new_node -> sift_up();
        }
    }

    template<heap_type OtherTp>
    void push_other(const Heap<T, OtherTp>& other) {
        insert_tree(other.root);
    }

    template<heap_type OtherTp>
    void push_other(Heap<T, OtherTp>&& other) {
        insert_tree(other.root);
        other.root = nullptr;
        other.len = 0;
    }

    void erase_top() {
        if (empty()) {
            throw std::out_of_range("Heap is empty: cannot call erase_top()");
        }
        if (len == 1) {
            root = nullptr;
            len = 0;
            return;
        }

        auto [last_parent_node, is_right] = find_last_parent(len);
        shared_ptr<node> last_node = is_right ? last_parent_node->right : last_parent_node->left;

        root -> data = std::move(last_node -> data);

        if (is_right) last_parent_node -> right = nullptr;
        else last_parent_node -> left = nullptr;

        --len;
        root -> sift_down();
    }

    T pop() {
        if (empty()) {
            throw std::out_of_range("Heap is empty: cannot call pop()");
        }
        T x = std::move(root -> data);
        erase_top();
        return x;
    }

    friend void swap(Heap& first, Heap& second) noexcept {
        swap(first.root, second.root);
        swap(first.len, second.len);
    }
};