// receiver.cpp (Windows)

#include <iostream>
#include <winsock2.h>
#include <ws2tcpip.h>
#include <sstream>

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

    SOCKET server_fd, client_socket;
    struct sockaddr_in address;
    int addrlen = sizeof(address);
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(8080);

    bind(server_fd, (struct sockaddr*)&address, sizeof(address));
    listen(server_fd, 3);

    cout << "Waiting for connection...\n";

    client_socket = accept(server_fd, (struct sockaddr*)&address, &addrlen);

    while (true) {
        memset(buffer, 0, sizeof(buffer));
        int bytesReceived = recv(client_socket, buffer, 1024, 0);

        if (bytesReceived <= 0)
            break;

        string encryptedPacket(buffer, bytesReceived);
        string packet = encryptDecrypt(encryptedPacket);

        cout << "\nReceived (Decrypted): " << packet << endl;

        stringstream ss(packet);
        string senderID, seq, auth, payload, checksumStr;

        getline(ss, senderID, '|');
        getline(ss, seq, '|');
        getline(ss, auth, '|');
        getline(ss, payload, '|');
        getline(ss, checksumStr, '|');

        string dataWithoutChecksum = senderID + "|" + seq + "|" + auth + "|" + payload;

        int receivedChecksum = stoi(checksumStr);
        int calculatedChecksum = generateChecksum(dataWithoutChecksum);

        if (auth == "SECRET123" && receivedChecksum == calculatedChecksum) {
            cout << "Packet Verified | Payload: " << payload << endl;
        } else {
            cout << "Packet Corrupted or Unauthorized!" << endl;
        }
    }

    closesocket(client_socket);
    closesocket(server_fd);
    WSACleanup();

    return 0;
}