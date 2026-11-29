#include <iostream>
#include <arpa/inet.h>
#include <unistd.h>
#include <cstring>
#include <string>




using namespace std;



int main()
{


    ///////////////////////// COMMON PART IN BOTH CLIENT AND SERVER //////////////////////////

    // Define a general socket (no children sockets in the client, they are only for servers).
    int socket_fd = socket(AF_INET, SOCK_STREAM, 0); //use IPv4 and TCP (not UDP).


    // Define the IP address that this socket is tied to (it is tied to the same IP as
        // this machine, so no need to state its IP explicitly but AF_INET means to use IPv4)
    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);
    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    //////////////////////////////////////////////////////////////////////////////////////////



    // sending connection request
    connect(socket_fd, (struct sockaddr*)&serverAddress, sizeof(serverAddress));

    // PSK Authentication
    char key[1024] = "CyberChat2026!";

   // ceasar encryption for PSK
   for(int i = 0; key[i]!='\0';i++)
    {
    if(key[i]>='A'&& key[i]<='Z')
        key[i]='A'+(key[i]-'A'+3)%26;

    else if (key[i]>='a'&& key[i] <='z')
        key[i]='a' + (key[i]-'a'+3)%26;
   }


        
    send(socket_fd, key, sizeof(key), 0);

    char buffer[1024] = {};
    recv(socket_fd, buffer, sizeof(buffer), MSG_WAITALL);

    if (strcmp(buffer, "Authentication successful") != 0)
    {
        cout << "Authentication failed!" << endl;
        close(socket_fd);
        return 0;
    }

    cout << "Authenticated!" << endl;

    
    // Alternating communication
    while (true)
    {
        // Sending data
        string message;

        while (true)
        {
            cout << "Client: ";
            getline(cin, message);

            if (message.length() <= 1024)
                break;

            cout << "Message is too long. Message denied." << endl;
        }

        char outgoing[1025] = {};
        memcpy(outgoing, message.c_str(), message.length());

        send(socket_fd, outgoing, sizeof(outgoing), 0);

        if (message == "exit" || message == "bye")
            break;

        char incoming[1025] = {};

        recv(socket_fd, incoming, sizeof(incoming), MSG_WAITALL);

        cout << "Server: " << incoming << endl;

        if (strcmp(incoming, "exit") == 0 || strcmp(incoming, "bye") == 0)
            break;
    }

    // Closing socket
    close(socket_fd);

    return 0;
}
