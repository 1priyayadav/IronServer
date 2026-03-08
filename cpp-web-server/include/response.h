#ifndef RESPONSE_H
#define RESPONSE_H

#include <string>

struct HttpResponse {
    int statusCode;
    std::string statusMessage;
    std::string contentType;
    std::string body;
    std::string rawResponse; // The fully formed HTTP response string
};

class ResponseBuilder {
public:
    static HttpResponse build(int statusCode, const std::string& filePath = "");
    
private:
    static std::string detectMimeType(const std::string& filePath);
    static std::string getStatusMessage(int statusCode);
    static std::string readFileContent(const std::string& filePath, bool& success);
};

#endif // RESPONSE_H
