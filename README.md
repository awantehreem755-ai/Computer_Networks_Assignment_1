# Computer Networks — Assignment 1

Institute:Institute of Space Technology (IST)  
Course:Computer Networks  
Assignment:Assignment 1 (C++ Network Programming & Multi-User Chat System)

## Group Members
- Member 1: Haiqa Tamkeen — 250201042
- Member 2: Faiza Ansar — 250201042
- Member 3: Wajiha Batool — 250201026
- Member 4: Tehreem Jabbar — 250201042
- Member 5: Hijab Fatima — 250201054

## Overview
This repository contains our group's implementation and execution results for **Assignment 1**, covering C++ client-server socket programs, the portable `net.hpp` layer, output screenshots, and the multi-user chat system (`chat_server` and `chat_client`).

## Repository Structure
- `src/` — C++ source files (`.cpp`), `net.hpp`, and `www/` static files for `web_server`.
- `screenshots/` — Screenshots of compiled/executed servers, clients, and test outputs.
- `bonus/` — Optional bonus script/code to crash the daytime or web server (if attempted).

## Environment & Tools
- **Operating System:** [Windows / Linux]
- **Compiler:** [e.g., `g++` C++17 / Visual Studio / MinGW]
- **Test Tools:** `nc` / `ncat`, `telnet`, `curl`, web browser

## How to Compile and Run

### Example Commands (Linux `g++` — C++17)
```bash
g++ -std=c++17 -Wall -Wextra -o daytime_server daytime_server.cpp
g++ -std=c++17 -Wall -Wextra -o daytime_client daytime_client.cpp
g++ -std=c++17 -Wall -Wextra -o echo_server echo_server.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -o echo_client echo_client.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -pthread -o web_server web_server.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -o frame_server frame_server.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -o frame_client frame_client.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -pthread -o thread_server thread_server.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -pthread -o chat_server chat_server.cpp net.hpp
g++ -std=c++17 -Wall -Wextra -pthread -o chat_client chat_client.cpp net.hpp
```
*(If using Windows MinGW, add `-lws2_32` where required; if using Visual Studio, set C++17 and link `ws2_32.lib`.)*

### Running the Multi-User Chat System
1. Start the chat server:
   ```bash
   ./chat_server 6000
   ```
2. Connect clients from separate terminals:
   ```bash
   ./chat_client 127.0.0.1 6000
   ```
3. Test chat functionality and commands (`/nick`, `/who`, `/quit`) with multiple clients.

## Screenshots & Bonus
- **Screenshots:** Saved inside `screenshots/`.
