/**
 * Lambda Expressions are a way to create anonymous functions.
 * 
 * [capture](parameters) -> return type {
 *    // body
 * }
 * 
 * 보통 return type은 생략할 수 있다.
 * 또한, parameters는 생략할 수 있다.
 * 그러면, 아래와 같이 사용할 수 있다.
 * auto f = [](int x) {
 *    return x + 1;
 * };
 * 
 * [] // no capture => 바깥 local variable을 하나도 capture하지 않는다는 뜻.
 * [x] // capture x by value
 * [&x] // capture x by reference
 * [=] // capture all by value
 * [&] // capture all by reference
 * 
 */

#include <iostream>
#include <thread>

int main() {
    int x = 10;

    auto f1 = [x](int y) {
        return x + y;
    };

    x = 20;

    std::cout << f1(5) << std::endl; // 15
    /**
     * [x] in the lambda menas
     * that x is captured by value. It's like a copy of x.
     * 
     * So, when we change x, it doesn't affect the value of x in the lambda.
     * 
     * But if it was [&x]?
     * -> It would be 25 because it's captured by reference.
     * So, when we change x, it affects the value of x in the lambda.
     */

     int a = 3;
     int b = 4;

     auto f2 = [=]() {
        return a + b;
     };

     a = 10;
     b = 20;

     std::cout << f2() << "\n";

    /**
     * this prints out 7 because it's [=] which is to capture all by value.
     * 
     * So, when we change a, it doesn't affect the value of a in the lambda.
     * 
     * But if it was [&]?
     * -> It would be 30 because it's captured by reference.
     * So, when we change a, it affects the value of a in the lambda.
     */

     int y = 5;

     auto f3 = [y]() mutable {
        y = 10 + y;
        return y;
     };

     std::cout << f3() << "\n";
     std::cout << y << "\n";

     /**
      * this prints out 15 and 5 because it's mutable.
      * 
      * utable allows the lambda to modify its captured copy of y. 
      * Since y was captured by value, the original y outside the lambda is not changed.
      */

    // Example with thread
    int z = 0;

    std::thread t([&]() {
        z++;
    });

    t.join();

    std::cout << z << "\n"; // 1

     return 0;
}