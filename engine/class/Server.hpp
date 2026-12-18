#ifndef SERVER_HPP
    #define SERVER_HPP
    #include <arpa/inet.h>
    #include <csignal>
    #include <cstdio>
    #include <cstring>
    #include <iostream>
    #include <netinet/in.h>
    #include <optional>
    #include <sys/socket.h>
    #include <unistd.h>
    #include <mutex>
    #include <spdlog/spdlog.h>

    class Server{
        public:
            Server(int p) noexcept : port(p) {this->ok = this->create_socketAddr() && this->create_socket();}
            ~Server() noexcept = default;

            bool Start();
        protected:
            bool ok = false;
            sockaddr_in addr{};
            int my_socket = -1;
            std::mutex mtx;

            virtual void Activate() = 0;
        private:
            int port;
            bool create_socketAddr();
            bool create_socket();
    };
#endif