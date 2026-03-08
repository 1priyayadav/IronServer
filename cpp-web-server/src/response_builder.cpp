#include "response.h"
#include <fstream>
#include <sstream>

HttpResponse ResponseBuilder::build(int statusCode, const std::string& filePath) {
    HttpResponse response;
    response.statusCode = statusCode;
    response.statusMessage = getStatusMessage(statusCode);

    if (statusCode == 200 && !filePath.empty()) {
        bool success = false;
        std::string content = readFileContent(filePath, success);
        
        if (success) {
            response.body = content;
            response.contentType = detectMimeType(filePath);
        } else {
            // File read error, fallback to 404
            response.statusCode = 404;
            response.statusMessage = getStatusMessage(404);
            response.body = "<html><body><h1>404 Not Found</h1></body></html>";
            response.contentType = "text/html";
        }
    } else {
        // Construct basic error pages based on status code
        response.contentType = "text/html";
        if (statusCode == 400) {
            response.body = "<html><body><h1>400 Bad Request</h1><p>Invalid request or path traversal detected.</p></body></html>";
        } else if (statusCode == 404) {
            response.body = "<html><body><h1>404 Not Found</h1></body></html>";
        } else if (statusCode == 500) {
            response.body = "<html><body><h1>500 Internal Server Error</h1></body></html>";
        } else {
            response.body = "<html><body><h1>" + std::to_string(statusCode) + " " + response.statusMessage + "</h1></body></html>";
        }
    }

    // Build the raw HTTP response string
    std::ostringstream raw;
    raw << "HTTP/1.1 " << response.statusCode << " " << response.statusMessage << "\r\n";
    raw << "Server: CppWebServer/1.0\r\n";
    raw << "Content-Type: " << response.contentType << "\r\n";
    raw << "Content-Length: " << response.body.size() << "\r\n";
    raw << "Connection: close\r\n"; // Simple implementation, close connection after response
    raw << "\r\n"; // Blank line indicates end of headers
    raw << response.body;

    response.rawResponse = raw.str();
    return response;
}

std::string ResponseBuilder::getStatusMessage(int statusCode) {
    switch (statusCode) {
        case 200: return "OK";
        case 400: return "Bad Request";
        case 404: return "Not Found";
        case 500: return "Internal Server Error";
        default: return "Unknown";
    }
}

std::string ResponseBuilder::detectMimeType(const std::string& filePath) {
    size_t dotPos = filePath.find_last_of('.');
    if (dotPos == std::string::npos) {
        return "application/octet-stream"; // Default for unknown
    }
    
    std::string ext = filePath.substr(dotPos);
    
    // Explicit MIME map handling
    if (ext == ".html") return "text/html";
    if (ext == ".css") return "text/css";
    if (ext == ".js") return "application/javascript";
    if (ext == ".png") return "image/png";
    if (ext == ".jpg" || ext == ".jpeg") return "image/jpeg";
    if (ext == ".gif") return "image/gif";
    if (ext == ".json") return "application/json";
    if (ext == ".txt") return "text/plain";
    
    return "application/octet-stream";
}

std::string ResponseBuilder::readFileContent(const std::string& filePath, bool& success) {
    std::ifstream file(filePath, std::ios::binary);
    if (!file) {
        success = false;
        return "";
    }
    
    std::ostringstream ss;
    ss << file.rdbuf();
    success = true;
    return ss.str();
}
