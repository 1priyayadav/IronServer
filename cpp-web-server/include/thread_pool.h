#ifndef THREAD_POOL_H
#define THREAD_POOL_H

#include <vector>
#include <queue>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <functional>
#include <atomic>

class ThreadPool {
public:
    ThreadPool(size_t numThreads);
    ~ThreadPool();

    // Enqueue a new connection (client socket file descriptor) to be processed
    void enqueue(int clientSocket);

    // Stop all threads gracefully
    void shutdown();

private:
    void workerThread();

    std::vector<std::thread> workers;
    std::queue<int> tasks;
    
    std::mutex queueMutex;
    std::condition_variable condition;
    std::atomic<bool> stop;
};

#endif // THREAD_POOL_H
