#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include "list"
#include <vector>
#include <string>

template <typename T, typename Container = std::list<T>>
class Queue
{
    public:
        using value_type = typename Container::value_type;
        using size_type = typename Container::size_type;
        using reference = typename Container::reference;
        using const_reference = typename Container::const_reference;

        constexpr Queue() = default;

        constexpr explicit Queue(const Container& cont) : cont_{cont} {}
        constexpr explicit Queue(Container&& cont) : cont_{std::move(cont)} {}

        constexpr Queue(const Queue& other) = default;
        constexpr Queue(Queue&& other) noexcept = default;

        ~Queue() = default;

        constexpr Queue& operator=(const Queue& other) = default;
        constexpr Queue& operator=(Queue&& other) noexcept = default;


        constexpr reference front() { return cont_.front(); }
        constexpr const_reference front() const { return cont_.front(); }

        constexpr reference back() { return cont_.back(); }
        constexpr const_reference back() const { return cont_.back(); }


        constexpr bool empty() const { return cont_.empty(); }
        constexpr size_t size() const { return cont_.size(); }


        constexpr void push(const value_type& value) { cont_.push_back(value); }
        constexpr void push(value_type&& value) { cont_.push_back(std::move(value)); }
    
        template <class ...Args>
        constexpr void emplace(Args&&...args) { cont_.emplace_back(std::forward<Args>(args)...); }   
            
        constexpr void pop() { cont_.pop_front(); }


        constexpr void swap(Queue& other) noexcept 
        {
            using std::swap;
            swap(cont_, other.cont_);
        }

    private:
        Container cont_;
};


#include <cassert>
#include <iostream>
#include <queue>
#include <random>
#include <vector>
#include <string>

// assume Queue is defined above

int main() {
    Queue<int> q;

    // -----------------------------
    // 1. FIFO correctness test
    // -----------------------------
    const int N = 1'000'000;

    for (int i = 0; i < N; i++) {
        q.push(i);
    }

    assert(q.size() == N);

    for (int i = 0; i < N; i++) {
        assert(q.front() == i);
        q.pop();
    }

    assert(q.empty());
    std::cout << "FIFO stress passed\n";

    // -----------------------------
    // 2. Random operations stress
    // -----------------------------
    std::mt19937 rng(123);
    std::uniform_int_distribution<int> dist(0, 2);

    for (int i = 0; i < 300000; i++) {
        int op = dist(rng);

        if (op == 0) {
            q.push(i);
        }
        else if (op == 1 && !q.empty()) {
            q.pop();
        }
        else if (op == 2 && !q.empty()) {
            volatile int x = q.front();
            (void)x;
        }
    }

    std::cout << "Random stress passed\n";

    // -----------------------------
    // 3. Copy / Move stress
    // -----------------------------
    Queue<int> a;
    for (int i = 0; i < 50000; i++) a.push(i);

    Queue<int> b = a;            // copy
    Queue<int> c = std::move(a); // move

    assert(b.size() == 50000);
    assert(c.size() == 50000);

    std::cout << "Copy/move stress passed\n";

    // -----------------------------
    // 4. Swap stress
    // -----------------------------
    Queue<int> x;
    Queue<int> y;

    for (int i = 0; i < 10000; i++) x.push(i);
    for (int i = 0; i < 30000; i++) y.push(i);

    x.swap(y);

    assert(x.size() == 30000);
    assert(y.size() == 10000);

    assert(x.front() == 0);
    assert(y.front() == 0);

    std::cout << "Swap stress passed\n";

    // -----------------------------
    // 5. Emplace test
    // -----------------------------
    Queue<std::pair<int,int>> qp;

    for (int i = 0; i < 20000; i++) {
        qp.emplace(i, i * 10);
    }

    assert(qp.front().first == 0);
    assert(qp.back().first == 19999);

    std::cout << "Emplace stress passed\n";

    std::cout << "ALL QUEUE TESTS PASSED 🚀\n";

    return 0;
}