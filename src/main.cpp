#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <string>
#include <thread>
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

    // Stores received bytes that haven't been processed yet
    string buffer;

public:

    BufferedReceiver(int fd) : socketFD(fd) {}

    bool receiveLine(string& message) {

        while (true) {

            // Check whether a complete message already exists
            size_t newlinePos = buffer.find('\n');

            if (newlinePos != std::string::npos) {

                // Extract message before newline
                message = buffer.substr(0, newlinePos);

                // Remove message and delimiter from buffer
                buffer.erase(0, newlinePos + 1);

                return true;
            }

            // No complete message available.
            // Read a chunk from the socket.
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

            // Append received bytes to persistent buffer
            buffer.append(tempBuffer, bytesReceived);
        }
    }
};


void handleClient(int clientSocket) {

    cout << "Client handler started. Socket: "<< clientSocket << '\n';

    BufferedReceiver receiver(clientSocket);

    string message;

    while (true) {

        if (!receiver.receiveLine(message)) {

            cout << "Client disconnected. Socket: "<< clientSocket << '\n';

            break;
        }

        cout << "Client [" << clientSocket<< "]: " << message << '\n';

        if (message == "exit") {
            cout << "Client requested disconnection.\n";
            break;
        }

        string response = "Message received!";

        if (!sendAll(clientSocket, response + "\n")) {
            perror("Send failed");
            break;
        }

        cout << "Server [" << clientSocket << "]: " << response << '\n';
    }

    close(clientSocket);

    cout << "Connection closed for socket: " << clientSocket << '\n';
}



int main()
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if(serverSocket == -1){
        perror("Socket creation failed...");
        return 1;
    }

    cout<<"Socket created sucessfully!...\n";
    //cout<<"Socket Descriptor: "<<serverSocket<<"\n";


    //Define server Address
    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = INADDR_ANY;


    //Bind the socket to the address
    int result = bind(
        serverSocket, 
        (struct sockaddr*)&serverAddress,
        sizeof(serverAddress)
    );

    if(result == -1){
        perror("Bind failed!!!\n");
        close(serverSocket);
        return 1;
    }

    cout<<"Socket Bound successfully!!!\n";


    //Listen to the incoming request
    result = listen(serverSocket, 5);

    if(result == -1){
        cout<<"Listen failed!!!!";
        close(serverSocket);
        return 1;
    }

    cout<<"Server is listening on port 8080....\n";

    
    // Continuously accept multiple clients

    while (true) {

        int clientSocket = accept(
            serverSocket,
            nullptr,
            nullptr
        );

        if (clientSocket == -1) {
            perror("Accept failed");
            continue;
        }

        cout << "New client connected! Socket: " << clientSocket << '\n';

        // Create a separate thread for this client

        thread clientThread(handleClient, clientSocket);

        // Allow the thread to execute independently

        clientThread.detach();
    }
}