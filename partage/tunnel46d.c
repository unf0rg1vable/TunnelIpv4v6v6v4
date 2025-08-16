#include "tunalloc.c"
#include "extremite.c"
#include "testConnectivity.c"
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <unistd.h>

typedef struct config
{
    char *tun;
    char *inip;
    char *inport;
    char *options;
    char *outip;
    char *outport;
} config;

// Lit le fichier de configuration et retourne une structure config avec les valeurs lues
config read_config_file() {
    // Attention, le fichier de configuration doit posséder une ligne vide à la fin
    FILE* file = fopen("/vagrant/tunnel46dConfig", "r");

    config c;
    c.tun = malloc(5);
    c.inip = malloc(16);
    c.inport = malloc(6);
    c.options = malloc(20);
    c.outip = malloc(16);
    c.outport = malloc(6);

    while (1) {
        char* line = malloc(100);
        fgets(line, 100, file);
        if (feof(file)) {
            break;
        }
        char* sign = strtok(line, "=");
        char* value = strtok(NULL, "=");
        if (strcmp(sign, "tun") == 0) {
            strcpy(c.tun, value);
            c.tun[strlen(c.tun) - 1] = '\0';
        } else if (strcmp(sign, "inip") == 0) {
            strcpy(c.inip, value);
            c.inip[strlen(c.inip) - 1] = '\0';
        } else if (strcmp(sign, "inport") == 0) {
            strcpy(c.inport, value);
            c.inport[strlen(c.inport) - 1] = '\0';
        } else if (strcmp(sign, "options") == 0) {
            strcpy(c.options, value);
            c.options[strlen(c.options) - 1] = '\0';
        } else if (strcmp(sign, "outip") == 0) {
            strcpy(c.outip, value);
            c.outip[strlen(c.outip) - 1] = '\0';
        } else if (strcmp(sign, "outport") == 0) {
            strcpy(c.outport, value);
            c.outport[strlen(c.outport) - 1] = '\0';
        }
    }
    fclose(file);
    return c;
}

int main(int argc, char **argv)
{
    config c = read_config_file();
    int tunfd = tun_alloc(c.tun);

    pthread_t server;
    pthread_t client;
    params *p = malloc(sizeof(params));
    p->hote = c.outip;
    p->port = c.outport;
    p->tunfd = tunfd;

    pthread_create(&server, NULL, (void *)ext_out, p);
    // printf("Press enter to start client\n");
    // getchar();
    while (1)
    {
        int test = test_connectivity(c.outip, c.outport);
        if (test == 0) {
            break;
        }
        sleep(1);
    }
    
    pthread_create(&client, NULL, (void *)ext_in, p);

    pthread_join(server, NULL);
    pthread_join(client, NULL);
    return 1;
}
