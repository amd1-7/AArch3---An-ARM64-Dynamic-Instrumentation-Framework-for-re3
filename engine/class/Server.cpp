#include "class/Server.hpp"

bool Server::create_socketAddr(){
    this->addr.sin_len = sizeof(this->addr);
    this->addr.sin_family = AF_INET;
    this->addr.sin_port = htons(this->port);

    if(inet_pton(AF_INET,"127.0.0.1",&this->addr.sin_addr) != 1){
        spdlog::error("[Server.cpp] error of initialization of socket's address");
        return false;
    }

    char ip[INET_ADDRSTRLEN];
    inet_ntop(AF_INET,&addr.sin_addr,ip,sizeof(ip));

    spdlog::info("[Server.cpp] sucess of initialization of socket's address:");
    spdlog::info("IP: {}",ip);
    spdlog::info("IP: {}",ntohs(this->addr.sin_port));
    return true;
}

bool Server::create_socket(){
    this->my_socket = socket(AF_INET,SOCK_STREAM,0);
    if(this->my_socket == -1){
        spdlog::error("[Server.cpp] error of initialization of socket:");
        perror("socket");
        return false;
    }

    return true;
}

bool Server::Start(){
    if(!this->ok){
        spdlog::error("[Server.cpp] Error of initialization");
        return false;
    }

    int oui = 1;
    setsockopt(this->my_socket,SOL_SOCKET,SO_REUSEADDR,&oui,sizeof(oui));

    if(bind(this->my_socket,reinterpret_cast<sockaddr*>(&this->addr),sizeof(this->addr)) == -1){
        spdlog::error("[Server.cpp] error of linking address to socket:");
        perror("bind");
        return false;
    }

    if(listen(this->my_socket,3) == -1){
        spdlog::error("[Server.cpp] error of activate listening:");
        perror("listen");
        return false;
    }

    while(true){
        int client = accept(this->my_socket,nullptr,nullptr);
        const char* msg = "well received";
        if(client == -1){
            spdlog::error("[Server.cpp] error of server, the server cannot accept request:");
            perror("accept");
            return false;
        }

        while(true){
            uint8_t octet;
            ssize_t n = recv(client,&octet,sizeof(octet),0);

            if(0 < n){
                this->Activate();
                send(client,msg,std::strlen(msg),0);
                break;
            }
            else if(0 == n){
                break;
            }
             spdlog::error("[Server.cpp] error of input client:");
                perror("recv");
                break;
        }
        close(client);
    }

    close(this->my_socket);
    return true;
}