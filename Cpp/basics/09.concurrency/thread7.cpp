// TOPIC: future and promise

// NOTES:
// 1. std::promise
//      a. Used to set values or exceptions.
// 2. std::future
//      a. Used to get values from promise.
//      b. Ask promise if the value is available.
//      c. Wait for the promise.
// you create tfhe fututre object from the promise object.
// something like this:
/*
std::promise<int> p;
std::future<int> f = p.get_future();

mental model:
promise  ---- result ---->  future
producer                    consumer
*/

#include <future>
#include <iostream>
#include <thread>

int main() {
    std::promise<int> p;
    std::future<int> f = p.get_future();

    std::thread t([&p](){
        p.set_value(10);
    });

    std::cout << f.get() << "\n";

    t.join();

    // 3. std::async
    //      a. Starts a function asynchronously.
    //      b. Automatically gives you a std::future for the result.
    //      c. So you don't have to manually create a promise.
    std::future<int> f2 = std::async(std::launch::async, []() {
        return 42;
    });

    int x = f2.get();
    std::cout << x << "\n";

    /**
     * so in short,
     * `promise` produces a future value, `future` receives it, ans `async` conveniently rurns
     * a function asynchronously and returns a future for its result.
     */
    return 0;
}
