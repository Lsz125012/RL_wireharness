#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <string>
#include <json/json.h>

#pragma comment(lib, "Ws2_32.lib")

class RLClient {
public:
    RLClient(const std::string& ip, int port);
    ~RLClient();

    bool connectServer();
    void closeConnection();

    bool sendState(const Json::Value& state);
    Json::Value recvAction();
    bool sendEpisodeEnd();
    bool sendQuit();

private:
    std::string m_ip;
    int m_port;
    SOCKET m_socket;

    bool sendAll(const char* data, int len);
    bool recvAll(char* data, int len);

    bool sendJson(const Json::Value& jsonData);
    Json::Value recvJson();
};
