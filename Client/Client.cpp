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

    SOCKET clientSocket = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in serverAddr{};
    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    string fileName = "test.exe";

    ifstream file(fileName, ios::binary);

    if (!file)
    {
        cout << "Cannot open file\n";
        closesocket(clientSocket);
        WSACleanup();
        return 1;
    }

    // Надсилаємо ім'я файлу
    sendto(
        clientSocket,
        fileName.c_str(),
        fileName.size(),
        0,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr)
    );

    char buffer[BUFFER_SIZE];

    while (!file.eof())
    {
        file.read(buffer, BUFFER_SIZE);

        int bytesRead = file.gcount();

        sendto(
            clientSocket,
            buffer,
            bytesRead,
            0,
            (sockaddr*)&serverAddr,
            sizeof(serverAddr)
        );

        cout << "Sent " << bytesRead << " bytes" << endl;
    }

    // Кінець передачі
    sendto(
        clientSocket,
        "END",
        3,
        0,
        (sockaddr*)&serverAddr,
        sizeof(serverAddr)
    );

    file.close();

    cout << "File sent successfully!" << endl;

    closesocket(clientSocket);
    WSACleanup();

    return 0;
}