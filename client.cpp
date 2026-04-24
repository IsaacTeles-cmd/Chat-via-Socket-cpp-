#include <iostream>
#include <winsock2.h>
#include <string>
#pragma  comment(lib, "ws2_32.lib")

using namespace std;

int main(){

    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    sockaddr_in hint;
    hint.sin_family = AF_INET;
    hint.sin_port = htons(54000);
    hint.sin_addr.S_un.S_addr = inet_addr("127.0.0.1"); // Loopback

    if(connect(sock, (sockaddr*)&hint, sizeof(hint)) != SOCKET_ERROR){
        string userInput;
        cout << "> ";
        getline(cin, userInput);

        send(sock, userInput.c_str(), userInput.size() + 1, 0);

        char buffer[4096];
        int bytesReceived = recv(sock, buffer, 4096, 0);
        if(bytesReceived > 0){
            cout << "SERVER: " << string(buffer, 0, bytesReceived) << endl;
        }
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}