#include "thread_pool.h"
#include "logger.h"
#include "server.h" // Needed to process the client connection
#include <iostream>
#include <unistd.h> // For close()

ThreadPool::ThreadPool(size_t numThreads) : stop(false) {
    for (size_t i = 0; i < numThreads; ++i) {
        workers.emplace_back([this] { workerThread(); });
    }
    LOG("ThreadPool initialized with " + std::to_string(numThreads) + " workers.");
}

ThreadPool::~ThreadPool() {
    shutdown();
}

void ThreadPool::enqueue(int clientSocket) {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        if (stop) {
            close(clientSocket);
            return;
        }
        tasks.push(clientSocket);
    }
    condition.notify_one();
}

void ThreadPool::shutdown() {
    {
        std::unique_lock<std::mutex> lock(queueMutex);
        if (stop) return; // Already stopped
        stop = true;
    }
    
    // Wake up all workers so they can exit gracefully
    condition.notify_all();
    
    // Wait for all workers to finish
    for (std::thread& worker : workers) {
        if (worker.joinable()) {
            worker.join();
        }
    }
    
    // Clean up any remaining sockets in the queue
    std::unique_lock<std::mutex> lock(queueMutex);
    while (!tasks.empty()) {
        int clientSocket = tasks.front();
        tasks.pop();
        if (clientSocket >= 0) {
            close(clientSocket);
        }
    }
}

void ThreadPool::workerThread() {
    while (true) {
        int clientSocket = -1;
        
        {
            std::unique_lock<std::mutex> lock(queueMutex);
            
            // Wait until there's a task or we need to stop
            condition.wait(lock, [this] { return stop || !tasks.empty(); });
            
            // If stopped and queue is empty, exit thread
            if (stop && tasks.empty()) {
                return;
            }
            
            // Grab the socket task
            clientSocket = tasks.front();
            tasks.pop();
        }
        
        // Process the connection outside the mutex lock
        if (clientSocket >= 0) {
            Server::handleClient(clientSocket);
        }
    }
}
