#pragma once
#include <winsock2.h>
#include <ws2tcpip.h>
#include <iostream>
#include <thread>
#include <mutex>
#include <queue>
#include <functional>
#include <json/json.h>

#pragma comment(lib, "Ws2_32.lib")

class LayoutSocketServer {
public:
    LayoutSocketServer(int port);
    ~LayoutSocketServer();

    bool startServer();
    void stopServer();

    // RL 接口
    void SendState(const Json::Value& state);
    Json::Value ReceiveWeights();
    void SendViolation(double violationCount, const std::string& type = "VIOLATION");
    void SendEpisodeEnd();

    // 可设置布局数据回调（初始化布局用）
    void setLayoutDataCallback(std::function<void(const Json::Value&)> callback) {
        m_dataCallback = callback;
    }

private:
    std::mutex m_mutex;
    std::condition_variable m_cv;
    std::queue<Json::Value> m_weightsQueue;


    int m_port;
    SOCKET m_serverSocket;
    SOCKET m_clientSocket;
    bool m_running = false;
    std::thread m_serverThread;

    // 权重接收
    Json::Value m_lastWeights;
    bool m_hasWeights = false;

    // 布局回调
    std::function<void(const Json::Value&)> m_dataCallback;

    void serverThread();
    bool handleClient(SOCKET clientSocket);

    // JSON 发送/接收
    bool SendJson(const Json::Value& jsonData);
    Json::Value receiveJsonMessage(SOCKET clientSocket);

    // 辅助函数
    bool sendAll(SOCKET sock, const char* data, int len);
    bool recvAll(SOCKET sock, char* data, int len);
};
