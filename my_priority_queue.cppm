module;

#include <utility>

export module my_priority_queue;
import my_heap;

export template <typename T>
class PriorityQueue {
    Heap<T, heap_type::max_heap> h;
    /// здесь выбрана бинарная куча т.к. она обеспечивает быстрое нахождение максимума,
    /// быстрое извлечение максимума, быстрое удаление максимума

    /// к сожалению куча на классах (как того требовало задание),
    /// поэтому из-за cache misses не так оптимальна, как на массиве

public:
    PriorityQueue() = default;
    ~PriorityQueue() = default;

    PriorityQueue(const PriorityQueue& other) : h(other.h) {}

    PriorityQueue(PriorityQueue&& other) noexcept : h(std::move(other.h)) {}

    PriorityQueue& operator = (PriorityQueue other) {
        swap(h, other.h);
        return *this;
    }

    [[nodiscard]] auto size() const noexcept {
        return h.size();
    }
    [[nodiscard]] bool empty() const noexcept {
        return h.empty();
    }

    [[nodiscard]] const auto& top() const {
        return h.top();
    }

    void push(T x) {  h.push(std::move(x));  }

    void push_other(PriorityQueue<T> other) {
        h.push_other(std::move(other.h));
    }

    void erase_top() {  h.erase_top();  }

    auto pop() {  return h.pop();  }
};