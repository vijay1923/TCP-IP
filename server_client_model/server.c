// Concurent TCP server in C
// This server can handle multiple clients concurrently using fork() system call.
// execute with ./s server_ip server_port
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/wait.h>

void sort_data(char *s) 
{
    int i, j;
    char temp;
    int len = strlen(s);
    for (i = 0; i < len - 1; i++)
    {
        for (j = 0; j < len - i - 1; j++)
        {
            if(s[i]>s[j])
            {
                temp = s[j];
                s[j] = s[j+1];
                s[j+1] = temp;
            }

        }
    }
}
int main(int argc , char ** argv)
{
    if (argc!=3)
    {
        printf("Usage: %s <IP_ADDRESS> <PORT>\n", argv[0]);
        return -1;
    }
    int server_fd, new_socket;
    struct sockaddr_in server_addr;
    char s[100];

    //// create socket
    if ((server_fd = socket(AF_INET, SOCK_STREAM, 0)) == 0)
    {
        perror("socket : ");
    }

    server_addr.sin_family = AF_INET; // IPv4
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);  // Convert IP address from string to binary
    server_addr.sin_port = htons(atoi(argv[2])); // Convert port number from string to integer and then to network byte order
    int len = sizeof(server_addr); // Size of the server address structure

    ///  Bind
    int b = (bind(server_fd, (struct sockaddr *)&server_addr, len));
    if (b < 0)
    {
        perror("bind : ");
        return -1;
    }
    // Listen for incoming connections
    int l = listen(server_fd, 3);
    if (l < 0)
    {
        perror("listen : ");
        return -1;
    }
    printf("Server is listening on %s:%s\n", argv[1], argv[2]);     

    // accept incoming connections
    while (1)
    {
        printf("wating for connections...\n");
        int nsfd = accept(server_fd, (struct sockaddr *)&server_addr, (socklen_t *)&len);
        if (nsfd < 0)
        {
            printf("Error accepting connection\n");
        }
        printf("Clien t request accepted\n");
        if(fork==0)
        {
            while(1)
            {
                read(nsfd, s, 100);
                printf("Client says: %s\n", s);
                if (strcmp(s, "exit") == 0)
                {
                    break;
                }
                sort_data(s);
                write(nsfd, s, strlen(s)+1); //   
            }

        }
                                   

    }
   
}
