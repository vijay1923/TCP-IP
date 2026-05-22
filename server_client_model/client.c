// Simple TCP client in C
// This client connects to a TCP server, sends a string, and receives the sorted string back.
// execute with ./c server_ip server_port
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char **argv)
{
    if (argc != 3)
    {
        printf("Usage: %s <IP_ADDRESS> <PORT>\n", argv[0]);
        return-1;
    }
    int sock;
    struct sockaddr_in server_addr;
    char buffer[100];

    // Create socket
    if ((sock = socket(AF_INET, SOCK_STREAM, 0)) == -1)
    {
        perror("socket : ");
        return -1;
    }

    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = inet_addr(argv[1]); // Convert IP address from string to binary
    server_addr.sin_port = htons(atoi(argv[2])); // Convert port number from string to integer and then to network byte order

    // Connect to the server
    if (connect(sock, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1)
    {
        perror("connect : ");
        return -1;
    }

    printf("Connected to the server. Enter a string: ");
    // fgets(buffer, sizeof(buffer), stdin);
    scanf("%s", buffer);
    
    // Send data to the server
    // send(sock, buffer, strlen(buffer), 0);
    write(sock, buffer, strlen(buffer));

    // Receive sorted data from the server
    read(sock, buffer, sizeof(buffer));
    printf("Sorted string from server: %s\n", buffer);
    
    close(sock);
    return 0;
}