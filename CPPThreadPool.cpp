#include "CPPThreadPool.h"
#include <stdexcept>
#include <iostream>

// Internal structure to hold the task
struct TaskWrapper {
    std::function<void()> func;
};

// Static wrapper function to execute the task
static void executeTask(void* arg) {
    TaskWrapper* task = static_cast<TaskWrapper*>(arg);
    try {
        if (task && task->func) {
            task->func();
        }
    } catch (const std::exception& e) {
        std::cerr << "Exception in thread pool task: " << e.what() << std::endl;
    } catch (...) {
        std::cerr << "Unknown exception in thread pool task" << std::endl;
    }
    delete task; // Clean up the task wrapper after execution
}

CPPThreadPool::CPPThreadPool(int thread_count) {
    if (thread_count <= 0) {
        throw std::invalid_argument("Thread count must be positive");
    }
    m_pool = thpool_init(thread_count);
    if (!m_pool) {
        throw std::runtime_error("Failed to initialize thread pool");
    }
}

CPPThreadPool::~CPPThreadPool() {
    if (m_pool) {
        thpool_destroy(m_pool);
        m_pool = nullptr;
    }
}

void CPPThreadPool::addTask(std::function<void()> task) {
    if (!m_pool) {
        throw std::runtime_error("Thread pool is not initialized");
    }
    
    TaskWrapper* wrapper = new TaskWrapper{std::move(task)};
    if (thpool_add_work(m_pool, executeTask, wrapper) != 0) {
        delete wrapper; // Clean up if adding work failed
        throw std::runtime_error("Failed to add work to thread pool");
    }
}

void CPPThreadPool::wait() {
    if (m_pool) {
        thpool_wait(m_pool);
    }
}

void CPPThreadPool::pause() {
    if (m_pool) {
        thpool_pause(m_pool);
    }
}

void CPPThreadPool::resume() {
    if (m_pool) {
        thpool_resume(m_pool);
    }
}

void CPPThreadPool::setBarrier(int count) {
    if (m_pool) {
        thpool_barrier_set(m_pool, count);
    }
}

void CPPThreadPool::barrierWait() {
    if (m_pool) {
        thpool_barrier_wait(m_pool);
    }
}

int CPPThreadPool::getWorkingThreadCount() {
    if (m_pool) {
        return thpool_num_threads_working(m_pool);
    }
    return 0;
}
