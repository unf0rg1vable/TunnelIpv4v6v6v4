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

// Recoit les données du client et les écrit dans l'interface tun0
void rcv_tun(int dst, int n, char *hote, int port)
{
    char buffer[BUFSIZE];
    int len;

    while (1)
    {
        len = read(n, buffer, BUFSIZE);
        if (len < 0)
        {
            perror("read");
            exit(EXIT_FAILURE);
        } else if (len == 0)
            break;
        buffer[len] = '\0';
        write(dst, buffer, len);
    }
    // printf("\n[%s:%i]: Connexion terminée \n", hote, port);
    close(n);
}

// Crée un serveur TCP sur le port spécifié et attend une connexion
int server(char *port, int tunfd)
{
    int sfd, s;
    struct sockaddr_storage client_addr;
    struct addrinfo hints, *res, *p;
    socklen_t addr_len;

    memset(&hints, 0, sizeof(hints));
    hints.ai_family = AF_INET6;
    hints.ai_socktype = SOCK_STREAM;
    hints.ai_flags = AI_PASSIVE;

    if (getaddrinfo(NULL, port, &hints, &res) != 0)
    {
        perror("getaddrinfo");
        exit(EXIT_FAILURE);
    }

    for (p = res; p != NULL; p = p->ai_next)
    {
        if ((sfd = socket(p->ai_family, p->ai_socktype, p->ai_protocol)) == -1)
        {
            perror("socket");
            continue;
        }

        int opt = 1;
        if (setsockopt(sfd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) < 0)
        {
            perror("setsockopt");
            exit(EXIT_FAILURE);
        }

        if (bind(sfd, p->ai_addr, p->ai_addrlen) < 0)
        {
            close(sfd);
            perror("bind");
            continue;
        }

        break;
    }

    freeaddrinfo(res);

    if (p == NULL)
    {
        fprintf(stderr, "Could not bind");
        exit(EXIT_FAILURE);
    }

    if (listen(sfd, SOMAXCONN) < 0)
    {
        perror("listen");
        exit(EXIT_FAILURE);
    }

    addr_len = sizeof(client_addr);

    // printf("Serveur en écoute sur le port %s\n", port);
    while (1)
    {
        if ((s = accept(sfd, (struct sockaddr *)&client_addr, &addr_len)) < 0)
        {
            perror("accept");
            exit(EXIT_FAILURE);
        }

        char ip[INET6_ADDRSTRLEN];
        if (client_addr.ss_family == AF_INET)
        {
            struct sockaddr_in *s = (struct sockaddr_in *)&client_addr;
            inet_ntop(AF_INET, &s->sin_addr, ip, sizeof ip);
        }
        else
        {
            struct sockaddr_in6 *s = (struct sockaddr_in6 *)&client_addr;
            inet_ntop(AF_INET6, &s->sin6_addr, ip, sizeof ip);
        }

        // printf("[%s:%i]: Nouvelle connexion\n", ip, ntohs(((struct sockaddr_in *)&client_addr)->sin_port));

        if (!fork())
        {
            close(sfd);
            rcv_tun(tunfd, s, ip, ntohs(((struct sockaddr_in *)&client_addr)->sin_port));
            exit(0);
        }
        close(s);
    }
}
