#include <iostream>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
using namespace std;

bool sendAll(int socket, const std::string& message) {
    size_t totalSent = 0;

    while (totalSent < message.size()) {
        ssize_t bytesSent = send(
            socket,
            message.c_str() + totalSent,
            message.size() - totalSent,
            MSG_NOSIGNAL
        );

        if (bytesSent <= 0) {
            return false;
        }

        totalSent += bytesSent;
    }

    return true;
}



class BufferedReceiver {

private:
    int socketFD;
    std::string buffer;

public:
    BufferedReceiver(int fd) : socketFD(fd) {}

    bool receiveLine(std::string& message) {

        while (true) {

            size_t newlinePos = buffer.find('\n');

            if (newlinePos != std::string::npos) {

                message = buffer.substr(0, newlinePos);

                buffer.erase(0, newlinePos + 1);

                return true;
            }

            char tempBuffer[1024];

            ssize_t bytesReceived = recv(
                socketFD,
                tempBuffer,
                sizeof(tempBuffer),
                0
            );

            if (bytesReceived <= 0) {
                return false;
            }

            buffer.append(tempBuffer, bytesReceived);
        }
    }
};


int main() {

    // Step 1: Create client socket
    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket == -1) {
        perror("Client socket creation failed");
        return 1;
    }

    cout << "Client socket created successfully!\n";

    // Step 2: Define server address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    // Convert IP address from text to binary format
    if (inet_pton(AF_INET, "127.0.0.1", &serverAddress.sin_addr) <= 0) {
        perror("Invalid server IP address");
        close(clientSocket);
        return 1;
    }


    // Step 3: Connect to server
    int result = connect(
        clientSocket,
        (struct sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    if (result == -1) {
        perror("Connection failed");
        close(clientSocket);
        return 1;
    }

    cout << "Connected to server successfully!\n";

    BufferedReceiver receiver(clientSocket);

    //Connection continuous
    string message;
    string response;

    while (true) {

        cout << "\nYou: ";

        if (!getline(cin, message)) {
            break;
        }

        // Send message with newline delimiter
        if (!sendAll(clientSocket, message + "\n")) {
            perror("Send failed");
            break;
        }

        if (message == "exit") {
            cout << "Disconnecting...\n";
            break;
        }

        // Receive server response
        if (!receiver.receiveLine(response)) {
            cout << "Server disconnected or receive failed.\n";
            break;
        }

        cout << "Server: " << response << '\n';
    }

    // 5. Cleanup
    close(clientSocket);

    cout << "Client disconnected.\n";

    return 0;
}