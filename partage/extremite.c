#define _GNU_SOURCE
#include "server.c"
#include "client.c"

typedef struct params
{
    char *hote;
    char *port;
    int tunfd;
} params;

void ext_out(params *p)
{
    server(p->port, p->tunfd);
}

void ext_in(params *p)
{
    client(p->hote, p->port, p->tunfd);
}
