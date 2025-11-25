#include "RLClient.h"

RLClient::RLClient(const std::string& ip, int port)
    : m_ip(ip), m_port(port), m_socket(INVALID_SOCKET) {}

RLClient::~RLClient() {
    closeConnection();
}

bool RLClient::connectServer() {
    WSADATA wsaData;
    if (WSAStartup(MAKEWORD(2, 2), &wsaData) != 0) return false;

    m_socket = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
    if (m_socket == INVALID_SOCKET) return false;

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(m_port);
    inet_pton(AF_INET, m_ip.c_str(), &serverAddr.sin_addr);

    if (connect(m_socket, (sockaddr*)&serverAddr, sizeof(serverAddr)) == SOCKET_ERROR) {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
        return false;
    }
    std::cout << "Connected to Python RL server at " << m_ip << ":" << m_port << std::endl;
    return true;
}

void RLClient::closeConnection() {
    if (m_socket != INVALID_SOCKET) {
        closesocket(m_socket);
        m_socket = INVALID_SOCKET;
    }
    WSACleanup();
}

bool RLClient::sendAll(const char* data, int len) {
    int total = 0;
    while (total < len) {
        int sent = send(m_socket, data + total, len - total, 0);
        if (sent <= 0) return false;
        total += sent;
    }
    return true;
}

bool RLClient::recvAll(char* data, int len) {
    int total = 0;
    while (total < len) {
        int rec = recv(m_socket, data + total, len - total, 0);
        if (rec <= 0) return false;
        total += rec;
    }
    return true;
}

bool RLClient::sendJson(const Json::Value& jsonData) {
    Json::FastWriter writer;
    std::string jsonStr = writer.write(jsonData);
    uint32_t len = (uint32_t)jsonStr.size();

    char header[4] = {
        (char)((len >> 24) & 0xFF),
        (char)((len >> 16) & 0xFF),
        (char)((len >> 8) & 0xFF),
        (char)(len & 0xFF)
    };

    if (!sendAll(header, 4)) return false;
    if (!sendAll(jsonStr.c_str(), len)) return false;
    return true;
}

Json::Value RLClient::recvJson() {
    char header[4];
    if (!recvAll(header, 4)) return Json::Value();

    uint32_t len = ((unsigned char)header[0] << 24) |
        ((unsigned char)header[1] << 16) |
        ((unsigned char)header[2] << 8) |
        (unsigned char)header[3];

    std::string jsonStr(len, '\0');
    if (!recvAll(&jsonStr[0], len)) return Json::Value();

    Json::Value root;
    Json::Reader reader;
    if (!reader.parse(jsonStr, root)) return Json::Value();
    return root;
}

bool RLClient::sendState(const Json::Value& state) {
    Json::Value msg;
    msg["type"] = "STATE";
    msg["data"] = state;
    return sendJson(msg);
}

Json::Value RLClient::recvAction() {
    Json::Value msg = recvJson();
    if (!msg.isNull() && msg.get("type", "") == "ACTION") {
        return msg["data"];
    }
    return Json::Value();
}

bool RLClient::sendEpisodeEnd() {
    Json::Value msg;
    msg["type"] = "EPISODE_END";
    msg["data"] = Json::objectValue;
    return sendJson(msg);
}

bool RLClient::sendQuit() {
    Json::Value msg;
    msg["type"] = "QUIT";
    msg["data"] = Json::objectValue;
    return sendJson(msg);
}
