#define _WIN32_WINNT 0x0600
#include <winsock2.h>
#include <ws2tcpip.h>
#include <tchar.h>
#include <bits/stdc++.h>

// #include <arpa/inet.h>

using namespace std;
#pragma comment(lib, "ws2_32.lib")


bool Initialise(){
    WSADATA data;
    return (WSAStartup(MAKEWORD(2, 2), &data) == 0);
}

void SendMsg(SOCKET s){
    cout << "Enter your chat name: " << endl;
    string name;
    getline(cin, name);

    string message;

    while(1){
        getline(cin, message);
        string msg = name + " : " + message;
        int bytesent = send(s, msg.c_str(), msg.length(), 0);

        if(bytesent == SOCKET_ERROR){
            cout << "Error sending message!" << endl;
            break;
        }

        if(message == "quit"){
            cout << "Stopping the application" << endl;
            break;
        }
    }

    closesocket(s);
    WSACleanup();

}

void ReceiveMsg(SOCKET s){
    char buffer[4096];
    int recvlength;
    string msg = "";
    
    while(1){
        recvlength = recv(s, buffer, sizeof(buffer), 0);
        if(recvlength <= 0){
            cout << "Disconnected from Server!" << endl;
            break; 
        }
        else{
            msg = string(buffer, recvlength);
            cout << msg << endl;
        }
    }

}

int main(){
    if(!Initialise()){
        cout << "Winsock initialization failed!" << endl;
        exit(0);
    }

    SOCKET s;
    s = socket(AF_INET, SOCK_STREAM, 0);
    if(s == INVALID_SOCKET){
        cout << "invalid socket created" << endl;
        exit(0);
    }

    string serveraddress = "127.0.0.1";
    int port = 12345;

    sockaddr_in serveraddr;
    serveraddr.sin_family = AF_INET;
    serveraddr.sin_port = htons(port);
    inet_pton(AF_INET, serveraddress.c_str(), &(serveraddr.sin_addr));

    if(connect(s, reinterpret_cast<sockaddr*>(&serveraddr), sizeof(serveraddr)) == SOCKET_ERROR){
        cout << "Not able to connect to server!" << endl;
        closesocket(s);
        WSACleanup();
        exit(0);
    }

    cout << "Successfully connected to server!" << endl;

    thread senderthread(SendMsg, s);
    thread receiverthread(ReceiveMsg, s);

    senderthread.join();
    receiverthread.join();


    //send
    // string message = "hello there!";
    // int bytesent;
    // bytesent = send(s, message.c_str(), message.length(), 0);

    // if(bytesent == SOCKET_ERROR){
    //     cout << "Send failed" << endl;
    // }

    // closesocket(s);

    // WSACleanup();
}