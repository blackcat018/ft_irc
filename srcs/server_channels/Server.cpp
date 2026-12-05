#include <sys/socket.h>
#include <arpa/inet.h>
#include <cerrno>
#include <cstring>
#include "Server.hpp"
#include "Utils.hpp"
#include "Validator.hpp"
#include "Socket.hpp"
#include "Exception.hpp"
#include "Logger.hpp"

Server::Server(const std::string& pass):
status(IDLE),
password(pass),
port(0),
serverSocket(NULL),
eventHandler(pass)
{
    Validator::validatePassword(password);
}


Server::~Server()
{
    if (serverSocket)
        delete serverSocket;
}



void Server::listen(const std::string& inPort)
{
    if (status == LISTENING)
        return Logger::getInstance().warn("{server} : server is already listening on port {" + Utils::itoa(port) + "}.");
    port = Validator::validatePort(inPort);
    initServer();
    eventHandler.eventListenerLoop(serverSocket->getFD());
    status = IDLE;
}


void Server::listen(int inPort)
{
    if (status == LISTENING)
        return Logger::getInstance().warn("{server} : server is already listening on port {" + Utils::itoa(port) + "}.");
    port = Validator::validatePort(inPort);
    initServer();
    eventHandler.eventListenerLoop(serverSocket->getFD());
    status = IDLE;
}

void Server::initServer(void)
{
    serverSocket =  new Socket(socket(AF_INET, SOCK_STREAM | SOCK_NONBLOCK, 0));
    if (serverSocket->getFD() < 0)
        throw Exception(std::string("socket: ") + strerror(errno));
    Logger::getInstance().debug("{server} : socket created successfuly.");
    int opt = 1;
    if(setsockopt(serverSocket->getFD(), SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
    {
        serverSocket->closeSocket();
        throw Exception(std::string("setsockopt: ") + strerror(errno));
    }
    Logger::getInstance().debug("{server} : setsockoption reuse address successfuly.");
    struct sockaddr_in addr;
    std::memset(&addr, 0, sizeof(addr));
    addr.sin_family = AF_INET;
    addr.sin_addr.s_addr = INADDR_ANY;
    addr.sin_port = htons(port);
    if (bind(serverSocket->getFD(), (struct sockaddr*)&addr, sizeof(addr)) < 0)
    {
        serverSocket->closeSocket();
        throw Exception(std::string("bind: ") + strerror(errno));
    }
    Logger::getInstance().debug("{server} : socket binding successfuly.");
    if(::listen(serverSocket->getFD(), SOMAXCONN) < 0)
    {
        serverSocket->closeSocket();
        throw Exception(std::string("listen: ") + strerror(errno));
    }
    status = LISTENING;
    Logger::getInstance().debug("{server} : listen successfuly.");
    Logger::getInstance().echo("SERVER IS LISTENING ON PORT {" + Utils::itoa(port) + "}");
}

