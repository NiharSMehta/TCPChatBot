#define _WIN32_WINNT 0x0600
#include <winsock2.h>
#include <ws2tcpip.h>
#include <tchar.h>
#include <bits/stdc++.h>
#include <thread>

// #include <arpa/inet.h>

using namespace std;
#pragma comment(lib, "ws2_32.lib")


bool Initialise(){
    WSADATA data;
    return (WSAStartup(MAKEWORD(2, 2), &data) == 0);
}


void InteractWithClient(SOCKET clientSocket, vector<SOCKET> &clients){
    // send / receive
    cout << "Client connected" << endl;

    char buffer[4096];
    while(1){
        int bytesrecvd = recv(clientSocket, buffer, sizeof(buffer), 0);

        if(bytesrecvd <= 0){
            cout << "client Disconnected!" << endl;
            break;
        }

        string message(buffer, bytesrecvd);
        cout << "Message from client: " << message << endl;

        for(auto client: clients){
            if(client != clientSocket)
                send(client, message.c_str(), message.length(), 0);
        }
    }

    auto it = find(clients.begin(), clients.end(), clientSocket);
    if(it != clients.end())
        clients.erase(it);

    closesocket(clientSocket);
}

int main(){
    if(!Initialise()){
        cout << "Winsock initialization failed!" << endl;
        exit(0);
    }

    // Creating a socket
    // AF_INET - IPv4, AF_INET6 - IPv6, 
    // SOCK_STREAM - TCP protocol
    // 0 - lets service provider decide protocol to use

    SOCKET listenSocket = socket(AF_INET, SOCK_STREAM, 0);
    // Always check if socket is created properly or not
    if(listenSocket == INVALID_SOCKET){
        cout << "Socket Creation Failed" << endl;
        exit(0);
    }

    // create address strcuture
    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;

    int port = 12345;
    serveraddr.sin_port = htons(port);
    // serveraddr.sin_addr.s_addr = INADDR_ANY;

    // convert the ipaddress (0.0.0.0) put it inside the sin_family in binary form
    if(inet_pton(AF_INET, ("0.0.0.0"), &serveraddr.sin_addr) != 1){
        cout << "setting address structure failed" << endl;
        closesocket(listenSocket);
        WSACleanup();
        exit(0);
    }

    // bind
    if(bind(listenSocket, reinterpret_cast<sockaddr*>(&serveraddr), sizeof(serveraddr)) == SOCKET_ERROR){
        cout << "binding failed" << endl;
        closesocket(listenSocket);
        WSACleanup();
        exit(0);
    }

    if(listen(listenSocket, SOMAXCONN) == SOCKET_ERROR){
        cout << "listening failed" << endl;
        closesocket(listenSocket);
        WSACleanup();
        exit(0);
    }

    cout << "server has started listening at port " << port;
    vector<SOCKET> clients;

    while(1){
        //accept
        SOCKET clientSocket = accept(listenSocket, nullptr, nullptr);
        if(clientSocket == INVALID_SOCKET)
            cout << "invalid client socket" << endl;

        clients.push_back(clientSocket);
        thread t1(InteractWithClient, clientSocket, ref(clients));

        t1.detach();

    }

    
    
    closesocket(listenSocket);

    WSACleanup();
}