#ifndef SERVER_H
#define SERVER_H

#include <string>
#include <atomic>

class Server {
public:
    Server(int port);
    ~Server();

    void start();
    void stop();

    // Used by ThreadPool workers
    static void handleClient(int clientSocket);

private:
    int port;
    int serverSocket;
    std::atomic<bool> isRunning;

    // Performance Metrics
    static std::atomic<int> total_requests;
    static std::atomic<int> active_connections;

    void setupSocket();
    void listenLoop(class ThreadPool& pool);
};

#endif // SERVER_H
