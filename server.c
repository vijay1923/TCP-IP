#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int main(int argc, char **argv)
{
    if (argc != 3) {
        printf("Usage: ./server <port> <ip>\n");
        return 0;
    }

    int sfd, nsfd, len;
    struct sockaddr_in s_id, c_id;

    // socket
    sfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sfd < 0) {
        perror("socket");
        return 0;
    }

    s_id.sin_family = AF_INET;
    s_id.sin_port = htons(atoi(argv[1]));
    s_id.sin_addr.s_addr = inet_addr(argv[2]);

    len = sizeof(s_id);

    // bind
    if (bind(sfd, (struct sockaddr *)&s_id, len) < 0) {
        perror("bind");
        return 0;
    }

    // listen
    if (listen(sfd, 5) < 0) {
        perror("listen");
        return 0;
    }

    printf("Server waiting for connection...\n");

    socklen_t clen = sizeof(c_id);

    // accept
    nsfd = accept(sfd, (struct sockaddr *)&c_id, &clen);
    if (nsfd < 0) {
        perror("accept");
        return 0;
    }

    printf("Client connected!\n");
    printf("Client IP : %s\n", inet_ntoa(c_id.sin_addr));
    printf("Client Port: %d\n", ntohs(c_id.sin_port));

    // receive data
    char s[100] = {0};
    read(nsfd, s, sizeof(s));

    printf("REC DATA: %s\n", s);

    close(nsfd);
    close(sfd);

    return 0;
}
