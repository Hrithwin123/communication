#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include "sender.h"

int fd;


void open_sender() {
    char ip[16];
    printf("Enter dest ip : ");
    scanf("%s", ip);

    char path[50];
    sprintf(path, "/tmp/%s", ip);
    fd = open(path, O_CREAT | O_WRONLY | O_APPEND, 0666);
}

void send_bit(char bit) {
    write(fd, &bit, 1);
}

void close_sender() {
    close(fd);
}
