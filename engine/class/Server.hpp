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

    class Server{
        public:
            Server(int p) port(p) noexcept: {this.ok = this->create_socketAddr() && this->create_socket();}
            ~Server noexcept = default;

            bool Start();
        protected:
            bool ok = false;
            sockaddr_in addr{};
            int my_socket;
            std::mutex mtx;
        private:
            int port;
            bool create_socketAddr(int port);
            bool create_socket();
            virtual void Activate() = 0;
            

    }