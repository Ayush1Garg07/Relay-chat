#include <bits/stdc++.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main()
{
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if(serverSocket == -1){
        perror("Socket creation failed...");
        return 1;
    }

    cout<<"Socket created sucessfully!...\n";
    cout<<"Socket Descriptor: "<<serverSocket<<"\n";

    close(serverSocket);

    return 0;
}