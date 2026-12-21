/**
 * what if in the previous example, I commented out the gLock.unlock();?
* a thread that exits while still owning a std::mutex is undefined behavior.
 * In practice, the other threads hang forever waiting for the lock.
 * (Deadlock usually means a circular wait between locks, or relocking a mutex
 * the thread already holds.)
 * 
 */

#include <iostream>
#include <thread>
#include <vector>
#include <mutex>

static int shared_value = 0;
std::mutex gLock;

void shared_value_increment(){
    // lock_guard is a wrapper around the mutex that ensures the mutex is unlocked when the lock_guard goes out of scope
    // so it's like RAII (Resource Acquisition Is Initialization)
    // without lock_guard, every path out of the function must unlock exactly once:
    // here a single unlock after the catch block (plus one before any early return or rethrow).
    // Unlocking twice is undefined behavior.
    std::lock_guard<std::mutex> lock(gLock);
    // gLock.lock();
    try {
        shared_value = shared_value + 1;
        throw std::runtime_error("Error: test");
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        // gLock.unlock();
    }
    // gLock.unlock();
}

int main() {

    std::vector<std::thread> threads;
    for(int i=0; i<10; i++) {
        threads.push_back(std::thread(shared_value_increment));
    }
    for(auto &t : threads) {
        t.join();
    }

    std::cout << "Shared value: " << shared_value << std::endl;

    return 0;
}