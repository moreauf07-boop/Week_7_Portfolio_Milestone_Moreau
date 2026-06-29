/*
 * main.cpp
 *
 *  Created on: June 28, 2026
 *      Author: Moreau
 */

#include <atomic>
#include <condition_variable>
#include <iostream>
#include <mutex>
#include <thread>

std::mutex m;
std::condition_variable cv;
bool reached20 = false;

void countUp() {
    for (int i = 0; i <= 20; ++i) {
        {
            std::lock_guard<std::mutex> lg(m);
            std::cout << "Up: " << i << '\n';
            if (i == 20) reached20 = true;
        }
        if (i == 20) cv.notify_one();
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

void countDown() {
    std::unique_lock<std::mutex> lk(m);
    cv.wait(lk, []{ return reached20; }); // wait until up thread finishes
    lk.unlock();
    for (int i = 20; i >= 0; --i) {
        std::cout << "Down: " << i << '\n';
        std::this_thread::sleep_for(std::chrono::milliseconds(50));
    }
}

int main() {
    std::thread t1(countUp);
    std::thread t2(countDown);
    t1.join();
    t2.join();
    return 0;
}



