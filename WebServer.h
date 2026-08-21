#pragma once
#include <string>
#include <vector>
#include <map>
#include <functional>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <thread>
#include <sstream>
#include <chrono>

#pragma comment(lib, "Ws2_32.lib")

static std::string UrlDecode(const std::string& str) {
    std::string result;
    result.reserve(str.size());
    for (size_t i = 0; i < str.size(); ++i) {
        char c = str[i];
        if (c == '+') {
            result += ' ';
        } else if (c == '%' && i + 2 < str.size()) {
            char hex[3] = { str[i + 1], str[i + 2], '\0' };
            result += static_cast<char>(std::strtoul(hex, nullptr, 16));
            i += 2;
        } else {
            result += c;
        }
    }
    return result;
}

class WebServer {
public:
    using Handler = std::function<void(const std::string& method, const std::string& path, const std::map<std::string, std::string>& params, std::string& response)>;

    WebServer(int port) : m_port(port), m_running(false) {
        WSADATA wsaData;
        WSAStartup(MAKEWORD(2, 2), &wsaData);
    }

    ~WebServer() {
        Stop();
        WSACleanup();
    }

    void Get(const std::string& path, Handler handler) {
        m_getHandlers[path] = handler;
    }

    void Post(const std::string& path, Handler handler) {
        m_postHandlers[path] = handler;
    }

    void Start() {
        m_running = true;
        std::thread([this]() { ListenLoop(); }).detach();
    }

    std::string GetLocalIP() {
        char name[255];
        if (gethostname(name, sizeof(name)) == SOCKET_ERROR) return "127.0.0.1";

        struct addrinfo hints = { 0 }, *res = nullptr;
        hints.ai_family = AF_INET;
        hints.ai_socktype = SOCK_STREAM;

        if (getaddrinfo(name, nullptr, &hints, &res) != 0) return "127.0.0.1";

        char ip[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &((struct sockaddr_in*)res->ai_addr)->sin_addr, ip, INET_ADDRSTRLEN);
        freeaddrinfo(res);

        return std::string(ip);
    }

    void Stop() {
        m_running = false;
    }

private:
    int m_port;
    bool m_running;
    std::map<std::string, Handler> m_getHandlers;
    std::map<std::string, Handler> m_postHandlers;

    void ListenLoop() {
        SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
        if (listenSocket == INVALID_SOCKET) return;

        // Habilitar SO_REUSEADDR para permitir reutilizar a porta imediatamente
        int reuseAddr = 1;
        setsockopt(listenSocket, SOL_SOCKET, SO_REUSEADDR, (const char*)&reuseAddr, sizeof(reuseAddr));

        sockaddr_in serverAddr;
        serverAddr.sin_family = AF_INET;
        serverAddr.sin_addr.s_addr = INADDR_ANY;
        serverAddr.sin_port = htons(m_port);

        if (bind(listenSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
            closesocket(listenSocket);
            return;
        }

        if (listen(listenSocket, SOMAXCONN) == SOCKET_ERROR) {
            closesocket(listenSocket);
            return;
        }

        while (m_running) {
            SOCKET clientSocket = accept(listenSocket, nullptr, nullptr);
            if (clientSocket == INVALID_SOCKET) continue;

            std::thread([this, clientSocket]() {
                char buffer[8192];
                int bytesRead = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);
                if (bytesRead > 0) {
                    buffer[bytesRead] = '\0';
                    std::string request(buffer);
                    std::istringstream iss(request);
                    std::string method, fullPath, version;
                    iss >> method >> fullPath >> version;

                    std::string path = fullPath;
                    std::map<std::string, std::string> params;

                    if (path.length() > 1 && path.back() == '/') {
                        path.pop_back();
                    }
                    if (path.empty()) {
                        path = "/";
                    }

                    size_t queryPos = fullPath.find('?');
                    if (queryPos != std::string::npos) {
                        path = fullPath.substr(0, queryPos);
                        std::string queryString = fullPath.substr(queryPos + 1);
                        std::istringstream qss(queryString);
                        std::string pair;
                        while (std::getline(qss, pair, '&')) {
                            size_t eq = pair.find('=');
                            if (eq != std::string::npos) {
                                params[UrlDecode(pair.substr(0, eq))] = UrlDecode(pair.substr(eq + 1));
                            }
                        }
                    }

                    if (method == "POST") {
                        size_t pos = request.find("\r\n\r\n");
                        if (pos != std::string::npos) {
                            std::string body = request.substr(pos + 4);
                            if (!body.empty()) {
                                std::istringstream bss(body);
                                std::string pair;
                                while (std::getline(bss, pair, '&')) {
                                    size_t eq = pair.find('=');
                                    if (eq != std::string::npos) {
                                        params[UrlDecode(pair.substr(0, eq))] = UrlDecode(pair.substr(eq + 1));
                                    }
                                }
                            }
                        }
                    }

                    std::string responseBody;
                    std::string status = "200 OK";
                    std::string contentType = "text/html";

                    bool foundHandler = false;

                    if (method == "GET" && m_getHandlers.count(path)) {
                        m_getHandlers[path](method, path, params, responseBody);
                        foundHandler = true;
                    } else if (method == "POST" && m_postHandlers.count(path)) {
                        m_postHandlers[path](method, path, params, responseBody);
                        foundHandler = true;
                    }

                    if (!foundHandler && path != "/") {
                        if (method == "GET" && m_getHandlers.count("/")) {
                            m_getHandlers["/"](method, "/", params, responseBody);
                            foundHandler = true;
                        } else if (method == "POST" && m_postHandlers.count("/")) {
                            m_postHandlers["/"](method, "/", params, responseBody);
                            foundHandler = true;
                        }
                    }

                    if (!foundHandler) {
                        status = "404 Not Found";
                        responseBody = "<html><body style='background:#050505;color:#fff;display:flex;align-items:center;justify-content:center;height:100vh;font-family:sans-serif;margin:0;'><div><h1 style='font-size:4rem;margin:0;opacity:0.5'>404</h1><p style='opacity:0.3;text-transform:uppercase;letter-spacing:2px'>Not Found</p></div></body></html>";
                    }

                    if (!responseBody.empty() && (responseBody[0] == '{' || responseBody[0] == '[')) {
                        contentType = "application/json";
                    }

                    std::ostringstream oss;
                    oss << "HTTP/1.1 " << status << "\r\n";
                    oss << "Content-Type: " << contentType << "\r\n";
                    oss << "Content-Length: " << responseBody.length() << "\r\n";
                    oss << "Access-Control-Allow-Origin: *\r\n";
                    oss << "Connection: close\r\n\r\n";
                    oss << responseBody;

                    std::string fullResponse = oss.str();
                    send(clientSocket, fullResponse.c_str(), (int)fullResponse.length(), 0);
                }
                closesocket(clientSocket);
            }).detach();
        }

        closesocket(listenSocket);
    }
};
