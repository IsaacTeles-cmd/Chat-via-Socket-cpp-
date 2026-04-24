#include <iostream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

int main(){

    WSADATA wsaData;
    WSAStartup(MAKEWORD(2, 2), &wsaData);

    SOCKET serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    // Address config.
    sockaddr_in serverAddr;
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY; // Any IP
    serverAddr.sin_port = htons(54000); // Connection port

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    listen(serverSocket, SOMAXCONN);
    cout << "Server waiting for connection on port 54000..." << endl;


    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);
    cout << "Connected client" << endl;

    // Receive and send data.
    char buffer[4096];
    int bytesReceived = recv(clientSocket, buffer, 4096, 0);
    if(bytesReceived > 0){
        cout << "Client says: " << string(buffer, 0, bytesReceived) << endl;
        string response = "Message Received";
        send(clientSocket, response.c_str(), response.size() + 1, 0);
    }

    // Close everything.
    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}