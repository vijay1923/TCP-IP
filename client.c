#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(int argc, char **argv)
{
    if (argc != 3) {
        printf("Usage: ./client <port> <server_ip>\n");
        return 0;
    }

    int sfd;
    struct sockaddr_in s_id;

    // socket
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd < 0) {
        perror("socket");
        return 0;
    }

    s_id.sin_family = AF_INET;
    s_id.sin_port = htons(atoi(argv[1]));
    s_id.sin_addr.s_addr = inet_addr(argv[2]);

    int len = sizeof(s_id);

    // connect
    if (connect(sfd, (struct sockaddr *)&s_id, len) < 0) {
        perror("connect");
        return 0;
    }

    char s[100];

    printf("Enter the data: ");
    fflush(stdout);

    scanf(" %[^\n]", s);

    write(sfd, s, strlen(s) + 1);

    close(sfd);
    return 0;
}
