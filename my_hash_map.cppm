module;

#include <stdexcept>
#include <forward_list>
#include <map>
#include <string> // for string hash
#include <utility>
#include <variant>
#include <vector>

export module my_hash_map;

/// вообще лучше использовать хэш-функцию из STL.
/// для типов, где есть преобразования в size_t сойдет
export template<typename T>
auto Hash(const T& val) noexcept {
    return static_cast<size_t>(val);
}
template<>
auto Hash(const std::string& val) noexcept {
    size_t h = 0;
    for (auto c : val) {
        h = h * 67 + c;
    }
    return h;
}


template<typename X, typename Y>
class SmallBucket {
    std::forward_list<std::pair<X, Y>> data;
/// это односвязный список. Он пишется легче двусвязного (двусвязный у меня реализован),
///  а std::forward_list не уступает самодельному аналогу

public:
    Y* find(const X& key) {
        auto it = std::ranges::find_if(data, [&key](const auto& el) {
            return el.first == key;
        });
        return it != data.end() ? &it->second : nullptr;
    }

    const Y* find(const X& key) const {
        auto it = std::ranges::find_if(data, [&key](const auto& el) {
            return el.first == key;
        });
        return it != data.end() ? &it->second : nullptr;
    }

    auto push(std::pair<X, Y> val) {
        if (find(val.first) != nullptr) {
            return false;
        }
        data.push_front(std::move(val));
        return true;
    }

    std::pair<X, Y> pop() {
        auto x = std::move(data.front());
        data.pop_front();
        return x;
    }

    auto empty() const noexcept {
        return data.empty();
    }

    auto erase(const X& key) {
        return std::erase_if(data, [&key](const auto& el) {
            return el.first == key;
        }) > 0;
    }

    template<typename Func>
    void for_each(Func&& f) const {
        for (const auto& el : data) {
            f(el);
        }
    }
};

template<typename X, typename Y>
class LargeBucket {
    std::map<X, Y, std::less<>> data;
/// std::map это бинарное дерево, примерно такое же как я реализовал
/// но у map из коробки поддерживается поиск по ключу (а не по паре ключ-значение), что идеально подходит для решаемой задачи
/// можно было конечно использовать например set со своим компаратором, но использование map ничем не хуже, и удобнее

public:
    template<typename K>
    Y* find(const K& key) {
        auto it = data.find(key);
        return it != data.end() ? &it -> second : nullptr;
    }

    template<typename K>
    const Y* find(const K& key) const {
        auto it = data.find(key);
        return it != data.end() ? &(it -> second) : nullptr;
    }

    bool push(std::pair<X, Y> val) {
        return data.emplace(std::move(val)).second;
    }

    std::pair<X, Y> pop() {
        auto node = data.extract(data.begin());
        return std::make_pair(std::move(node.key()), std::move(node.mapped()));
    }

    auto empty() const noexcept {
        return data.empty();
    }

    template<typename K>
    bool erase(const K& key) {
        return data.erase(key) > 0;
    }

    template<typename Func>
    void for_each(Func&& f) const {
        for (const auto& el : data) {
            f(el);
        }
    }
};

template<typename X, typename Y>
class Bucket {
    static constexpr size_t UPGRADE_THRESHOLD = 8; /// срабатывает только если строго больше/меньше порога
    static constexpr size_t DOWNGRADE_THRESHOLD = 6;

    std::variant<SmallBucket<X, Y>, LargeBucket<X, Y>> data;
    size_t count = 0;

    void upgrade_to_large() {
        auto& small = std::get<SmallBucket<X, Y>>(data);
        LargeBucket<X, Y> large;
        while (!small.empty()) {
            large.push(small.pop());
        }
        data = std::move(large);
    }

    void downgrade_to_small() {
        auto& large = std::get<LargeBucket<X, Y>>(data);
        SmallBucket<X, Y> small;
        while (!large.empty()) {
            small.push(large.pop());
        }
        data = std::move(small);
    }

public:
    Bucket() = default;

    Y* find(const X& key) {
        return std::visit([&key](auto& b) -> Y* {
            return b.find(key);
        }, data);
    }

    const Y* find(const X& key) const {
        return std::visit([&key](const auto& b) -> const Y* {
            return b.find(key);
        }, data);
    }

    bool push(std::pair<X, Y> val) {
        bool inserted = std::visit([&val](auto& b) {
            return b.push(std::move(val));
        }, data);

        if (inserted) {
            ++count;

            if (count > UPGRADE_THRESHOLD
            && std::holds_alternative<SmallBucket<X, Y>>(data)) {
                upgrade_to_large();
            }

            if (count < DOWNGRADE_THRESHOLD
            && std::holds_alternative<LargeBucket<X, Y>>(data)) {
                downgrade_to_small();
            }
        }
        return inserted;
    }

    std::pair<X, Y> pop() {
        if (count == 0) throw std::out_of_range("Bucket is empty");

        std::pair<X, Y> res = std::visit([](auto& b) {
            return b.pop();
        }, data);

        --count;
        return res;
    }

    auto erase(const X& key) {
        bool erased = std::visit([&key](auto& b) {
            return b.erase(key);
        }, data);

        if (erased) {
            --count;
        }
        return erased;
    }

    auto empty() const noexcept {
        return count == 0;
    }
    auto size() const noexcept {
        return count;
    }

    template<typename Func>
    void for_each(Func&& f) const {
        std::visit([&f](const auto& b) {
            b.for_each(std::forward<Func>(f));
        }, data);
    }
};



/// было бы странно писать в типе hash-функцию т.к.
///  вряд ли эта самописная структура будет использоваться в 'реальных' проектах.
/// а в учебных несложно зайти в этот файл и дописать
export template<typename K, typename V>
class HashMap { /// структура не называется unordered_map, чтобы не перепутать ее с аналогом из STL
    static constexpr size_t init_buc_count = 8;
    std::vector<Bucket<K, V>> buckets = std::vector<Bucket<K, V>>(init_buc_count);
    size_t len = 0;
/// load_factor=1.0*len/buckets.size() не нужен - можно просто сравнивать len и buckets.size()

    size_t bucket_index(const K& key) const {
        return Hash(key) % buckets.size();
    }

    void rehash() {
        if (len <= buckets.size()) return;

        auto buc_old = std::move(buckets); // buckets is empty now

        buckets.resize(buc_old.size() * 2);

        for (auto& el : buc_old) {
            while (!el.empty()) {
                auto x = el.pop();
                if (!buckets[bucket_index(x.first)].push(std::move(x))) {
                    throw std::out_of_range("Error: element already exists");
                    /// просто защита от дурака. При нормальной работе оно не сработает
                    /// нужно выбрасывать исключения там, где они нужны, и если это исключение после переписывания кода будет thrown, это будет индикатором того, что все очень плохо
                }
            }
        }
    }

public:
    HashMap() = default;  // вот конструктор
    ~HashMap() = default; // vector и size_t очистятся сами - в деструкторе это писать не надо
/// писать деструктор у других структур не было предложено, да и не нужно т.к. контейнеры STL не нужно освобождать вручную


    auto size() const noexcept { return len; }
    auto capacity() const noexcept { return buckets.size(); }
    auto empty() const noexcept { return len == 0; }

    bool insert(std::pair<K, V> p) {
        size_t idx = bucket_index(p.first);
        if (buckets[idx].push(std::move(p))) {
            ++len;
            rehash();
            return true;
        }
        return false;
    }

    template<typename X, typename Y>
    bool emplace(X&& k, Y&& v) {
        return insert(std::make_pair(std::forward<X>(k), std::forward<Y>(v)));
    }

    bool contains(const K& key) const {
        if (buckets.empty()) return false; /// на всякий случай
        return buckets[bucket_index(key)].find(key) != nullptr;
    }

    V* find(const K& key) {
        if (buckets.empty()) return nullptr;
        return buckets[bucket_index(key)].find(key);
    }

    const V* find(const K& key) const {
        if (buckets.empty()) return nullptr;
        return buckets[bucket_index(key)].find(key);
    }

    /// вот эти 2 функции это просто удобные обертки
    const V& get_elem(const K& key) const {
        auto ptr = find(key);
        if (!ptr) {
            throw std::out_of_range("Error: element not found");
        }
        return *ptr;
    }
    void set_elem(const K& key, V val) {
        auto ptr = find(key);
        if (!ptr) {
            emplace(key, std::move(val));
        } else {
            *ptr = std::move(val);
        }
    }

    template<typename Func>
    void for_each(Func&& f) const {
        for (const auto& bucket : buckets) {
            bucket.for_each(std::forward<Func>(f));
        }
    }

    bool erase_bool(const K& key) {
        if (buckets.empty()) return false;
        if (buckets[bucket_index(key)].erase(key)) {
            --len;
            return true;
        }
        return false;
    }

    // мне кажется, что функция возвращающая bool это удобнее, но one с исключением тоже может пригодиться
    void erase(const K& key) {
        if (!erase_bool(key)) {
            throw std::out_of_range("Error: element not found");
        }
    }

    /// очистить всю мапу это вероятно вернуть ее к исходному состоянию. Ну иначе есть деструктор
    void clear() {
        buckets = std::vector<Bucket<K, V>>(init_buc_count);
        len = 0;
    }
};




/// ПРИМИТИВНАЯ МАПА ВЫГЛЯДИТ ТАК:
/*
    template<typename K, typename V>
    class PrimitiveHashMap {
        std::vector<SmallBucket<K, V>> buckets;
    ДАЛЬШЕ COPY-PASTE
*/
/// ПРОСТО ЗАМЕНИЛИ Bucket НА SmallBucket