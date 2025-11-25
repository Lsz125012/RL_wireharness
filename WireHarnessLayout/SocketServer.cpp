#include "SocketServer.h"
#include <chrono>
#include <thread>

LayoutSocketServer::LayoutSocketServer(int port)
    : m_port(port), m_serverSocket(INVALID_SOCKET), m_clientSocket(INVALID_SOCKET) {}

LayoutSocketServer::~LayoutSocketServer() {
    stopServer();
}

bool LayoutSocketServer::startServer() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) {
        std::cerr << "WSAStartup failed\n"; return false;
    }

    m_serverSocket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_serverSocket == INVALID_SOCKET) {
        std::cerr << "Socket creation failed: " << WSAGetLastError() << std::endl;
        WSACleanup(); return false;
    }

    int opt = 1;
    setsockopt(m_serverSocket, SOL_SOCKET, SO_REUSEADDR, (char*)&opt, sizeof(opt));

    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(m_port);

    if (bind(m_serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        std::cerr << "Bind failed: " << WSAGetLastError() << std::endl;
        closesocket(m_serverSocket); WSACleanup(); return false;
    }

    if (listen(m_serverSocket, 5) == SOCKET_ERROR) {
        std::cerr << "Listen failed: " << WSAGetLastError() << std::endl;
        closesocket(m_serverSocket); WSACleanup(); return false;
    }

    std::cout << "Socket服务器启动成功，端口: " << m_port << std::endl;
    m_running = true;
    m_serverThread = std::thread(&LayoutSocketServer::serverThread, this);
    return true;
}

void LayoutSocketServer::stopServer() {
    m_running = false;
    if (m_serverSocket != INVALID_SOCKET) closesocket(m_serverSocket);
    if (m_serverThread.joinable()) m_serverThread.join();
    WSACleanup();
    std::cout << "Socket服务器已停止\n";
}

void LayoutSocketServer::serverThread() {
    while (m_running) {
        sockaddr_in clientAddr;
        int clientAddrLen = sizeof(clientAddr);
        SOCKET clientSocket = accept(m_serverSocket, (sockaddr*)&clientAddr, &clientAddrLen);
        if (clientSocket == INVALID_SOCKET) continue;

        char clientIP[INET_ADDRSTRLEN];
        inet_ntop(AF_INET, &clientAddr.sin_addr, clientIP, INET_ADDRSTRLEN);
        std::cout << "接收到Python客户端连接: " << clientIP << std::endl;

        m_clientSocket = clientSocket;
        handleClient(clientSocket);
    }
}

bool LayoutSocketServer::handleClient(SOCKET clientSocket) {
    if (clientSocket == INVALID_SOCKET) return false;
    std::cout << "客户端连接建立，等待布局数据...\n";

    while (true) {
        Json::Value msg = receiveJsonMessage(clientSocket);
        if (msg.isNull()) {
            std::cout << "客户端断开或接收失败\n";
            break;
        }
        //std::cout << "DEBUG 收到完整JSON: " << msg.toStyledString() << std::endl;

        std::string msgType = msg.get("type", "").asString();
        if (msgType == "INIT_LAYOUT") {
            std::cout << "收到 INIT_LAYOUT\n";
            if (m_dataCallback) m_dataCallback(msg["data"]);
        }
        else if (msgType == "ACTION") {
            {
                std::lock_guard<std::mutex> lock(m_mutex);
                m_weightsQueue.push(msg["data"]);
            }
            m_cv.notify_one();
            //std::cout << "收到 ACTION 权重: " << msg["data"].toStyledString() << std::endl;
        }

        else if (msgType == "QUIT") {
            std::cout << "客户端请求断开连接\n";
            break;
        }
        else {
            std::cout << "未知消息类型: " << msgType << std::endl;
        }
    }

    closesocket(clientSocket);
    std::cout << "客户端连接已关闭\n";
    return true;
}

// ----------------- JSON 发送/接收 -----------------
bool LayoutSocketServer::sendAll(SOCKET sock, const char* data, int len) {
    int total = 0;
    while (total < len) {
        int sent = send(sock, data + total, len - total, 0);
        if (sent <= 0) return false;
        total += sent;
    }
    return true;
}

bool LayoutSocketServer::recvAll(SOCKET sock, char* data, int len) {
    int total = 0;
    while (total < len) {
        int rec = recv(sock, data + total, len - total, 0);
        if (rec == 0) {
            std::cout << "DEBUG recv 0 bytes => 连接关闭\n";
            return false;
        }
        if (rec < 0) {
            int err = WSAGetLastError();
            if (err == WSAEWOULDBLOCK || err == WSAEINTR) {
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
                continue;
            }
            std::cout << "DEBUG recv 错误: " << err << std::endl;
            return false;
        }
        total += rec;
    }
    return true;
}


// SendJson
bool LayoutSocketServer::SendJson(const Json::Value& jsonData) {
    Json::FastWriter writer;  // 老版本用 FastWriter
    std::string jsonStr = writer.write(jsonData);

    uint32_t len = (uint32_t)jsonStr.size();
    char header[4] = {
        (char)((len >> 24) & 0xFF),
        (char)((len >> 16) & 0xFF),
        (char)((len >> 8) & 0xFF),
        (char)(len & 0xFF)
    };

    if (!sendAll(m_clientSocket, header, 4)) return false;
    if (!sendAll(m_clientSocket, jsonStr.c_str(), len)) return false;
    return true;
}

// receiveJsonMessage
Json::Value LayoutSocketServer::receiveJsonMessage(SOCKET clientSocket) {
    char header[4];
    if (!recvAll(clientSocket, header, 4)) return Json::Value();

    uint32_t len = ((unsigned char)header[0] << 24) |
        ((unsigned char)header[1] << 16) |
        ((unsigned char)header[2] << 8) |
        (unsigned char)header[3];

    std::string jsonStr(len, '\0');
    if (!recvAll(clientSocket, &jsonStr[0], len)) return Json::Value();

    Json::Value root;
    Json::Reader reader;  // 老版本用 Reader
    if (!reader.parse(jsonStr, root)) {
        std::cerr << "JSON解析失败: " << jsonStr << std::endl;
        return Json::Value();
    }
    /*std::cout << "DEBUG header length=" << len << std::endl;
    std::cout << "DEBUG 接收的数据=" << jsonStr << std::endl;*/

    return root;
}


// ----------------- RL 接口 -----------------
void LayoutSocketServer::SendState(const Json::Value& state) {
    Json::Value msg;
    msg["type"] = "STATE";
    msg["data"] = state;
    SendJson(msg);
}

Json::Value LayoutSocketServer::ReceiveWeights() {
    std::unique_lock<std::mutex> lock(m_mutex);
    m_cv.wait(lock, [this] { return !m_weightsQueue.empty(); }); // 等待 ACTION 到达
    Json::Value weights = m_weightsQueue.front();
    m_weightsQueue.pop();
    return weights;
}


void LayoutSocketServer::SendViolation(double violationCount, const std::string& type) {
    Json::Value msg;
    msg["type"] = type;
    msg["data"]["count"] = violationCount;
    SendJson(msg);
}

void LayoutSocketServer::SendEpisodeEnd() {
    Json::Value msg;
    msg["type"] = "EPISODE_END";
    msg["data"] = Json::objectValue;
    SendJson(msg);
}
