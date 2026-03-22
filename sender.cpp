// sender.cpp (Windows)

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

string encryptDecrypt(string data) {
    char key = 'K';
    for (int i = 0; i < data.size(); i++)
        data[i] ^= key;
    return data;
}

int generateChecksum(string data) {
    int sum = 0;
    for (char c : data)
        sum += c;
    return sum;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock;
    struct sockaddr_in serv_addr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(8080);
    serv_addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(sock, (struct sockaddr*)&serv_addr, sizeof(serv_addr));

    string senderID = "Device01";
    string auth = "SECRET123";

    for (int i = 1; i <= 5; i++) {
        string payload = "FRAME_" + to_string(i);

        string packet = senderID + "|" + to_string(i) + "|" + auth + "|" + payload;

        int checksum = generateChecksum(packet);
        packet += "|" + to_string(checksum);

        string encryptedPacket = encryptDecrypt(packet);

        send(sock, encryptedPacket.c_str(), encryptedPacket.size(), 0);

        cout << "Sent: " << packet << endl;
        Sleep(1000); // 1 sec delay
    }

    closesocket(sock);
    WSACleanup();
    return 0;
}