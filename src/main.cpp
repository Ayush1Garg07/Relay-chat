#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
#include <cstring>
#include <string>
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


// Receive one complete newline-terminated message
bool receiveLine(int socket, std::string& message) {

    message.clear();

    char ch;

    while (true) {

        ssize_t bytesReceived = recv(socket, &ch, 1, 0);

        if (bytesReceived <= 0) {
            return false;
        }

        if (ch == '\n') {
            return true;
        }

        message += ch;
    }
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


    //Accept the client request
    int clientSocket = accept(serverSocket, nullptr, nullptr);

    if(clientSocket == -1){
        perror("Accept failed!!!\n");
        close(clientSocket);
        return 1;
    }

    cout<<"Request Accepted!!\n";


    // Step 6: Receive message from client
    string message;

    while (true) {

        if (!receiveLine(clientSocket, message)) {
            cout << "Client disconnected or receive failed.\n";
            break;
        }

        cout << "Client: " << message << '\n';

        if (message == "exit") {
            cout << "Client requested disconnection.\n";
            break;
        }

        string response = "Message received!";

        if (!sendAll(clientSocket, response + "\n")) {
            perror("Send failed");
            break;
        }

        cout << "Server: " << response << '\n';
    }

    // 8. Cleanup
    close(clientSocket);
    close(serverSocket);

    cout << "Server shut down.\n";

    return 0;
}