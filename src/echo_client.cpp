// echo_client.cpp - read lines from keyboard, send them, show the echo
#include <iostream>
#include <string>
#include "net.hpp"

int main(int argc, char** argv) {
    const char* host = (argc > 1) ? argv[1] : "127.0.0.1";
    const char* port = (argc > 2) ? argv[2] : "5000";
    try {
        net::Runtime runtime;
        net::Socket s = net::tcp_connect(host, port);
        std::cout << "Connected to " << host << ":" << port << ". Type lines, Ctrl+C to quit.\n";
        std::string line;
        while (std::getline(std::cin, line)) {
            line += "\n";
            if (!net::send_all(s.get(), line.data(), line.size())) {
                std::cerr << "send failed\n";
                break;
            }
            char buf[1024];
            long long n = net::recv_some(s.get(), buf, sizeof buf);
            if (n <= 0) {
                std::cout << "Server closed connection\n";
                break;
            }
            std::cout.write(buf, n);
            std::cout.flush();
        }
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
}