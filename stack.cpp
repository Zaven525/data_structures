#include <cassert>
#include <iostream>
#include <vector>
#include <string>
#include <random>
#include <chrono>

template <typename T, typename Container = std::vector<T>>
class Stack
{
    public:
        using value_type = typename Container::value_type;
        using size_type = typename Container::size_type;
        using reference = typename Container::reference;
        using const_reference = typename Container::const_reference;

        constexpr Stack() = default;

        constexpr explicit Stack(const Container& cont) : cont_{cont} {}
        constexpr explicit Stack(Container&& cont) : cont_{std::move(cont)} {}

        constexpr Stack(const Stack& other) = default;
        constexpr Stack(Stack&& other) noexcept = default;

        ~Stack() = default;

        constexpr Stack& operator=(const Stack& other) = default;
        constexpr Stack& operator=(Stack&& other) noexcept = default;


        constexpr reference top() { return cont_.back(); }
        constexpr const_reference top() const { return cont_.back(); }
        

        constexpr bool empty() const { return cont_.empty(); }
        constexpr size_type size() const { return cont_.size(); }
        

        constexpr void push(const value_type& value) { cont_.push_back(value); }
        constexpr void push(value_type&& value) { cont_.push_back(std::move(value)); }

        template <class ...Args>
        constexpr void emplace(Args...args) { cont_.emplace_back(std::forward<Args>(args)...); }        

        constexpr void pop() { cont_.pop_back(); }


        constexpr void swap(Stack& other) noexcept 
        {
            using std::swap;
            swap(cont_, other.cont_);
        }


    private:
        Container cont_;
};

int main() {
    Stack<int> s;

    // -----------------------------
    // 1. Massive push/pop stress
    // -----------------------------
    const int N = 1'000'000;

    for (int i = 0; i < N; i++) {
        s.push(i);
    }

    assert(s.size() == N);

    for (int i = N - 1; i >= 0; i--) {
        assert(s.top() == i);
        s.pop();
    }

    assert(s.empty());

    std::cout << "Push/pop stress passed\n";

    // -----------------------------
    // 2. Randomized operations
    // -----------------------------
    std::mt19937 rng(42);
    std::uniform_int_distribution<int> dist(0, 1000);

    for (int i = 0; i < 200000; i++) {
        int op = dist(rng) % 3;

        if (op == 0) {
            s.push(dist(rng));
        } 
        else if (op == 1 && !s.empty()) {
            s.pop();
        } 
        else if (op == 2 && !s.empty()) {
            volatile int x = s.top();
            (void)x;
        }
    }

    std::cout << "Random stress passed\n";

    // -----------------------------
    // 3. Copy / Move stress
    // -----------------------------
    Stack<int> a;
    for (int i = 0; i < 10000; i++) a.push(i);

    Stack<int> b = a;              // copy
    Stack<int> c = std::move(a);   // move

    assert(b.size() == 10000);
    assert(c.size() == 10000);

    std::cout << "Copy/move stress passed\n";

    // -----------------------------
    // 4. Swap stress
    // -----------------------------
    Stack<int> x;
    Stack<int> y;

    for (int i = 0; i < 5000; i++) x.push(i);
    for (int i = 0; i < 2000; i++) y.push(i);

    x.swap(y);

    assert(x.size() == 2000);
    assert(y.size() == 5000);

    std::cout << "Swap stress passed\n";

    // -----------------------------
    // 5. Emplace test
    // -----------------------------
    Stack<std::pair<int,int>> sp;

    for (int i = 0; i < 10000; i++) {
        sp.emplace(i, i * 2);
    }

    assert(sp.top().first == 9999);

    std::cout << "Emplace stress passed\n";

    std::cout << "ALL TESTS PASSED 🚀\n";
}