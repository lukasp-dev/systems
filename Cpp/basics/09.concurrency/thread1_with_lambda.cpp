/**
 * CONCURRANCY: Multiple things can happen at once, the order matters, and sometimes taks have to wait on shared resources.
 * PARALLELISM: Tasks execute at the same time (e.g. on multiple cores). They still take time and may need to synchronize and wait.
 */

 #include <iostream>
 #include <thread> // include the thread library



 int main() {

    // lambda function
    auto lambda=[](int x) {
        std::cout << "hello from the thread " << x << std::endl;
        std::cout << "argument passed to the thread: " << x << std::endl;
    };

    // createa new thread and pass one parameter
    // pass the lambda function to the thread
    // pass the lambda by value: a lambda is a closure object, not a pointer
    // (&lambda would not compile; use std::ref(lambda) to pass by reference)
    std::thread t1(lambda, 100); 
    // join with the main thread, which is the same as
    // hey, ain thread, --wait until t1 is finished
    t1.join(); // main thread will wait for t1 to finish

    // continue executing the main thread
    std::cout << "hello from my main thread" << std::endl;

    return 0;
 }