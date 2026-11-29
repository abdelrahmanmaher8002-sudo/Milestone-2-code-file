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
    struct sockaddr_in address{};
    address.sin_family = AF_INET;        // Use IPv4
    address.sin_port = htons(8080);        // this is the listener port
    address.sin_addr.s_addr = INADDR_ANY;    // Means we are listening to connections from ANY foreign address
    int addrlen = sizeof(address);

    //////////////////////////////////////////////////////////////////////////////////////////


    bind(socket_fd, (struct sockaddr*)&address, addrlen);    // Tie the general socket, to the address.

    listen(socket_fd, 3);        // Listen (wait for connection to up to 3 clients at once)

    cout << "Server waiting for connection..." << endl;

    int new_socket = accept(socket_fd, nullptr, nullptr);    // Accept the connection and create a child socket per this connection.

    // PSK Authentication
    const char PSK[1024] = "CyberChat2026!";
    char key[1024] = {};

    recv(new_socket, key, sizeof(key), MSG_WAITALL);

    //ceasar decryption for PSK
     for(int i = 0; key[i]!='\0';i++)
    {
    if(key[i]>='A'&& key[i]<='Z')
        key[i]='A'+(key[i]-'A'-3+26)%26;

    else if (key[i]>='a'&& key[i] <='z')
        key[i]='a' + (key[i]-'a'-3+26)%26;
   }

    if (strcmp(key, PSK) != 0)
    {
        char response[1024] = "Authentication failed";
        send(new_socket, response, sizeof(response), 0);
        close(new_socket);
        close(socket_fd);
        return 0;
    }

    char response[1024] = "Authentication successful";
    send(new_socket, response, sizeof(response), 0);

    cout << "Client authenticated!" << endl;


    // Alternating communication
    while (true)
    {
        char buffer[1025] = {};

        recv(new_socket, buffer, sizeof(buffer), MSG_WAITALL);

        cout << "Client: " << buffer << endl;

        if (strcmp(buffer, "exit") == 0 || strcmp(buffer, "bye") == 0)
            break;

        string message;

        while (true)
        {
            cout << "Server: ";
            getline(cin, message);

            if (message.length() <= 1024)
                break;

            cout << "Message is too long. Message denied." << endl;
        }

        char outgoing[1025] = {};
        memcpy(outgoing, message.c_str(), message.length());

        send(new_socket, outgoing, sizeof(outgoing), 0);

        if (message == "exit" || message == "bye")
            break;
    }

    close(new_socket);
    close(socket_fd);

    return 0;
}
