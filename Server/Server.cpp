#include <iostream>
#include <fstream>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

#define PORT 5000
#define BUFFER_SIZE 1024

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr));

    cout << "UDP Server started on port " << PORT << endl;

    char buffer[BUFFER_SIZE];

    sockaddr_in clientAddr{};
    int clientLen = sizeof(clientAddr);

    // Отримуємо ім'я файлу
    int bytesReceived = recvfrom(
        serverSocket,
        buffer,
        BUFFER_SIZE,
        0,
        (sockaddr*)&clientAddr,
        &clientLen
    );

    buffer[bytesReceived] = '\0';

    string fileName = "received_" + string(buffer);

    ofstream file(fileName, ios::binary);

    if (!file)
    {
        cout << "Cannot create file\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Receiving file: " << fileName << endl;

    while (true)
    {
        bytesReceived = recvfrom(
            serverSocket,
            buffer,
            BUFFER_SIZE,
            0,
            (sockaddr*)&clientAddr,
            &clientLen
        );

        if (bytesReceived <= 0)
            break;

        // Кінець передачі
        if (strncmp(buffer, "END", 3) == 0)
            break;

        file.write(buffer, bytesReceived);
    }

    file.close();

    cout << "File received successfully!" << endl;

    closesocket(serverSocket);
    WSACleanup();

    return 0;
}