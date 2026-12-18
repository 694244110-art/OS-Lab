#include <iostream>
#include <thread>
#include <mutex>
#include <vector>
#include <chrono>
using namespace std;

const int N = 5; // number of philosophers
mutex forks[N]; // forks are shared resources

void philosopher(int id) {
    int left = id;
    int right = (id + 1) % N;
    for (int i = 0; i < 3; i++) {
        cout << "Philosopher " << id << " is thinking\n";
        this_thread::sleep_for(chrono::milliseconds(200));
        // attempt to pick both forks (may deadlock without std::lock)
        lock(forks[left], forks[right]);
        lock_guard<mutex> lock1(forks[left], adopt_lock);
        lock_guard<mutex> lock2(forks[right], adopt_lock);
        cout << "Philosopher " << id << " is eating\n";
        this_thread::sleep_for(chrono::milliseconds(300));
    }
}

int main() {
    vector<thread> phils;
    for (int i = 0; i < N; i++) {
        phils.emplace_back(philosopher, i);
    }
    for (auto& t : phils) {
        t.join();
    }
    return 0;
}
