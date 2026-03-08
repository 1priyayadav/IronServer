#ifndef REQUEST_H
#define REQUEST_H

#include <string>
#include <unordered_map>

struct HttpRequest {
    std::string method;
    std::string uri;
    std::string httpVersion;
    std::unordered_map<std::string, std::string> headers;
    bool isValid;
};

class RequestParser {
public:
    static HttpRequest parse(const std::string& rawRequest);
    
private:
    static bool containsPathTraversal(const std::string& uri);
};

#endif // REQUEST_H
