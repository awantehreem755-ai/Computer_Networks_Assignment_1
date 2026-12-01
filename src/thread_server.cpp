// thread_server.cpp - Sir wale frame_server ko multi-client banaya
#include <algorithm>
#include <cctype>
#include <iostream>
#include <atomic>
#include <windows.h>
#include "net.hpp"

static std::atomic<int> g_active{0};
static CRITICAL_SECTION g_log_cs;

static void log_msg(const std::string& s) {
    EnterCriticalSection(&g_log_cs);
    std::cout << s << "\n";
    LeaveCriticalSection(&g_log_cs);
}

static DWORD WINAPI handle_client(LPVOID param) {
    net::Socket* p = (net::Socket*)param;
    net::Socket client = std::move(*p);
    delete p;

    g_active++;
    log_msg("Active clients: " + std::to_string(g_active.load()));

    std::string msg;
    while (net::recv_msg(client.get(), msg)) {
        log_msg("Got " + std::to_string(msg.size()) + " bytes");
        std::transform(msg.begin(), msg.end(), msg.begin(),
            [](unsigned char c) { return static_cast<char>(std::toupper(c)); });
        if (!net::send_msg(client.get(), msg)) break;
    }

    g_active--;
    log_msg("Client left. Active clients: " + std::to_string(g_active.load()));
    return 0;
}

int main(int argc, char** argv) {
    const char* port = (argc > 1) ? argv[1] : "5001";
    InitializeCriticalSection(&g_log_cs);
    try {
        net::Runtime runtime;
        net::Socket listener = net::tcp_listen(port);
        std::cout << "Thread server on port " << port << "\n";
        for (;;) {
            net::Socket client(accept(listener.get(), nullptr, nullptr));
            if (!client.valid()) continue;
            net::Socket* p = new net::Socket(std::move(client));
            HANDLE h = CreateThread(nullptr, 0, handle_client, p, 0, nullptr);
            if (h) CloseHandle(h);
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}
