#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netdb.h>
#include <fcntl.h>

#define BUFSIZE 2048

// Recoit les données de l'interface tun0 et les envoie au serveur
int send_tun(int src, int dst)
{
    char buffer[BUFSIZE];
    int len;
    while (1)
    {
        len = read(src, buffer, BUFSIZE);
        if (len == -1)
        {
            perror("read tun");
            return EXIT_FAILURE;
        }
        write(dst, buffer, len);
    }
    return EXIT_SUCCESS;
}

// Crée un client TCP et se connecte au serveur
int client(char *hote, char *port, int tunfd)
{
    int s;
    struct addrinfo hints, *res, *p;
    size_t len;
    ssize_t nread;
    char buffer[BUFSIZE];

    memset(&hints, 0, sizeof(struct addrinfo));
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    if (getaddrinfo(hote, port, NULL, &res) != 0)
    {
        perror("getaddrinfo");
        exit(EXIT_FAILURE);
    }

    for (p = res; p != NULL; p = p->ai_next)
    {
        if ((s = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1)
        {
            perror("socket");
            exit(EXIT_FAILURE);
        }

        if (connect(s, p->ai_addr, p->ai_addrlen) == -1)
        {
            close(s);
            perror("connect");
            exit(EXIT_FAILURE);
        }

        break;
    }

    if (p == NULL)
    {
        fprintf(stderr, "Could not bind\n");
        exit(EXIT_FAILURE);
    }

    freeaddrinfo(res);

    // printf("Connected to %s %s\n", hote, port);

    send_tun(tunfd, s);
}
