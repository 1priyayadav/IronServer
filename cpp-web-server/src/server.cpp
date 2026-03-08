#include "server.h"
#include "logger.h"
#include "thread_pool.h"
#include "request.h"
#include "response.h"

#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <csignal>
#include <thread>
#include <chrono>

std::atomic<int> Server::total_requests{0};
std::atomic<int> Server::active_connections{0};

// Global pointer for signal handler
Server* globalServer = nullptr;

void signalHandler(int signum) {
    if (globalServer && signum == SIGINT) {
        LOG("Received SIGINT! Gracefully shutting down...");
        globalServer->stop();
    }
}

Server::Server(int port) : port(port), serverSocket(-1), isRunning(false) {
    globalServer = this;
    std::signal(SIGINT, signalHandler);
}

Server::~Server() {
    stop();
}

void Server::setupSocket() {
    serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (serverSocket < 0) {
        LOG("Error creating socket");
        exit(1);
    }

    int opt = 1;
    if (setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt))) {
        LOG("Error setting socket options");
        exit(1);
    }

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(port);

    if (bind(serverSocket, (struct sockaddr*)&serverAddress, sizeof(serverAddress)) < 0) {
        LOG("Error binding socket to port " + std::to_string(port));
        exit(1);
    }

    if (listen(serverSocket, 100) < 0) {
        LOG("Error listening on socket");
        exit(1);
    }

    LOG("Server listening on port " + std::to_string(port));
}

void Server::start() {
    setupSocket();
    isRunning = true;
    
    // Start Thread Pool
    size_t numThreads = std::thread::hardware_concurrency();
    if (numThreads == 0) numThreads = 4; // fallback
    ThreadPool pool(numThreads);

    // Metrics tracking thread
    std::thread metricsThread([this]() {
        while (isRunning) {
            std::this_thread::sleep_for(std::chrono::seconds(10));
            if (isRunning) {
                LOG("METRICS | Requests served: " + std::to_string(total_requests.load()) + " | Active connections: " + std::to_string(active_connections.load()));
            }
        }
    });

    listenLoop(pool);

    pool.shutdown();
    if (metricsThread.joinable()) {
        metricsThread.join();
    }
    LOG("Server completely shut down.");
}

void Server::stop() {
    isRunning = false;
    if (serverSocket >= 0) {
        close(serverSocket);
        serverSocket = -1;
    }
}

void Server::listenLoop(ThreadPool& pool) {
    while (isRunning) {
        sockaddr_in clientAddress{};
        socklen_t clientLen = sizeof(clientAddress);

        int clientSocket = accept(serverSocket, (struct sockaddr*)&clientAddress, &clientLen);
        
        if (!isRunning) {
            if (clientSocket >= 0) close(clientSocket);
            break;
        }

        if (clientSocket < 0) {
            LOG("Failed to accept client connection.");
            continue;
        }

        char clientIP[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &(clientAddress.sin_addr), clientIP, INET_ADDRSTRLEN);
        
        LOG("New connection accepted from " + std::string(clientIP));
        pool.enqueue(clientSocket);
    }
}

void Server::handleClient(int clientSocket) {
    active_connections++;
    
    char buffer[4096] = {0};
    ssize_t bytesRead = read(clientSocket, buffer, sizeof(buffer) - 1);
    std::string clientIP = "Unknown"; // In a real system, you might pass clientIP through the queue as well

    if (bytesRead > 0) {
        total_requests++;
        
        std::string rawRequest(buffer);
        HttpRequest req = RequestParser::parse(rawRequest);

        HttpResponse res;
        if (!req.isValid) {
            res = ResponseBuilder::build(400); // Bad Request (or Path Traversal)
            LOG_REQUEST(clientIP, req.method.empty() ? "UNKNOWN" : req.method, req.uri.empty() ? "/" : req.uri, 400);
        } else {
            // Serve static resources map
            std::string filePath = "static" + req.uri;
            res = ResponseBuilder::build(200, filePath);
            
            // Log exactly as requested
            LOG_REQUEST(clientIP, req.method, req.uri, res.statusCode);
        }

        std::string responseStr = res.rawResponse;
        write(clientSocket, responseStr.c_str(), responseStr.size());
    }
    
    close(clientSocket);
    active_connections--;
}

int main(int argc, char* argv[]) {
    int port = 8080;
    if (argc > 1) {
        port = std::stoi(argv[1]);
    }

    Server server(port);
    server.start();

    return 0;
}
