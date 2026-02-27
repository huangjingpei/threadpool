#ifndef CPP_THREAD_POOL_H
#define CPP_THREAD_POOL_H

#include <functional>
#include <memory>
#include "CThreadPool.h"

class CPPThreadPool {
public:
    /**
     * @brief Construct a new CPPThreadPool object
     * 
     * @param thread_count Number of threads in the pool
     */
    explicit CPPThreadPool(int thread_count);

    /**
     * @brief Destroy the CPPThreadPool object
     * 
     * Waits for currently active threads to finish and then destroys the pool.
     */
    ~CPPThreadPool();

    /**
     * @brief Add a task to the thread pool
     * 
     * @param task The task to execute (as a std::function or lambda)
     */
    void addTask(std::function<void()> task);

    /**
     * @brief Wait for all queued jobs to finish
     */
    void wait();

    /**
     * @brief Pause all threads immediately
     */
    void pause();

    /**
     * @brief Resume all threads if paused
     */
    void resume();

    void setBarrier(int count);

    void barrierWait();

    /**
     * @brief Get the number of currently working threads
     * 
     * @return int Number of working threads
     */
    int getWorkingThreadCount();

    // Delete copy constructor and assignment operator to prevent double free
    CPPThreadPool(const CPPThreadPool&) = delete;
    CPPThreadPool& operator=(const CPPThreadPool&) = delete;

    // Allow move constructor and assignment
    CPPThreadPool(CPPThreadPool&& other) noexcept : m_pool(other.m_pool) {
        other.m_pool = nullptr;
    }

    CPPThreadPool& operator=(CPPThreadPool&& other) noexcept {
        if (this != &other) {
            if (m_pool) {
                thpool_destroy(m_pool);
            }
            m_pool = other.m_pool;
            other.m_pool = nullptr;
        }
        return *this;
    }

private:
    threadpool m_pool;
};

#endif // CPP_THREAD_POOL_H
