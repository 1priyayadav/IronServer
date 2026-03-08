#include "request.h"
#include <sstream>
#include <vector>
#include <iostream>

HttpRequest RequestParser::parse(const std::string& rawRequest) {
    HttpRequest request;
    request.isValid = false;

    if (rawRequest.empty()) {
        return request;
    }

    std::istringstream stream(rawRequest);
    std::string line;

    // Parse Request Line (e.g., "GET /index.html HTTP/1.1")
    if (std::getline(stream, line)) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        std::istringstream lineStream(line);
        lineStream >> request.method >> request.uri >> request.httpVersion;
        
        if (request.method.empty() || request.uri.empty() || request.httpVersion.empty()) {
            return request; // Invalid request line
        }
    } else {
        return request;
    }

    // Default Directory routing (Rule: `/` -> `/index.html`)
    if (request.uri == "/") {
        request.uri = "/index.html";
    }

    // Path Traversal Security Check
    if (containsPathTraversal(request.uri)) {
        // Will be flagged later by the builder
        request.isValid = false;
        return request;
    }

    // Parse Headers
    while (std::getline(stream, line) && line != "\r" && !line.empty()) {
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        
        size_t colonPos = line.find(':');
        if (colonPos != std::string::npos) {
            std::string key = line.substr(0, colonPos);
            std::string value = line.substr(colonPos + 1);
            
            // Trim leading space from value
            size_t start = value.find_first_not_of(" ");
            if (start != std::string::npos) {
                value = value.substr(start);
            }
            
            request.headers[key] = value;
        }
    }

    request.isValid = true;
    return request;
}

bool RequestParser::containsPathTraversal(const std::string& uri) {
    // Basic protection against directory climbing
    return uri.find("..") != std::string::npos;
}
