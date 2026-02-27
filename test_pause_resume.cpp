#include "CPPThreadPool.h"
#include <iostream>
#include <chrono>
#include <thread>
#include <atomic>
#include <vector>

// Atomic counter to track completed tasks
std::atomic<int> completed_tasks(0);
std::atomic<int> barrier_arrived(0);
std::atomic<int> barrier_passed(0);

void long_task(int id) {
    // Simulate some work
    for (int i = 0; i < 5; ++i) {
        std::this_thread::sleep_for(std::chrono::milliseconds(200));
        // Use a single printf call to avoid interleaved output
        printf("Task %d: step %d\n", id, i);
    }
    completed_tasks++;
}

int main() {
    int num_threads = 4;
    int num_tasks = 8;
    
    std::cout << "=== Testing Pause/Resume Functionality ===" << std::endl;
    std::cout << "Creating thread pool with " << num_threads << " threads." << std::endl;
    
    CPPThreadPool pool(num_threads);

    std::cout << "Adding " << num_tasks << " tasks..." << std::endl;
    for (int i = 0; i < num_tasks; ++i) {
        pool.addTask([i] {
            long_task(i);
        });
    }

    // Let them run for a bit
    std::cout << "Letting tasks run for 1 second..." << std::endl;
    std::this_thread::sleep_for(std::chrono::seconds(1));

    // Pause
    std::cout << "\n>>> PAUSING POOL (Expect no output for 3 seconds) <<<\n" << std::endl;
    pool.pause();

    // Verify pause by sleeping
    std::this_thread::sleep_for(std::chrono::seconds(3));

    // Resume
    std::cout << "\n>>> RESUMING POOL (Output should continue) <<<\n" << std::endl;
    pool.resume();

    // Wait for all tasks
    pool.wait();

    std::cout << "\nAll tasks completed: " << completed_tasks << "/" << num_tasks << std::endl;
    
    if (completed_tasks == num_tasks) {
        std::cout << "TEST PASSED" << std::endl;
    } else {
        std::cout << "TEST FAILED: Not all tasks completed" << std::endl;
    }

    std::cout << "\n=== Testing Barrier ===" << std::endl;
    pool.setBarrier(num_threads);
    for (int i = 0; i < num_threads; ++i) {
        pool.addTask([&pool] {
            barrier_arrived++;
            pool.barrierWait();
            barrier_passed++;
        });
    }
    pool.wait();
    std::cout << "Barrier arrived: " << barrier_arrived << "/" << num_threads << std::endl;
    std::cout << "Barrier passed: " << barrier_passed << "/" << num_threads << std::endl;
    if (barrier_passed == num_threads) {
        std::cout << "BARRIER TEST PASSED" << std::endl;
    } else {
        std::cout << "BARRIER TEST FAILED" << std::endl;
    }

    return 0;
}
