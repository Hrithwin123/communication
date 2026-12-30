#include <fcntl.h>
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "receiver.h"
#include "../../network/ip-assign/assign.h"

int fd;
char *ip;
int free_list;

void open_receiver() {
    
    free_list = open("/tmp/freelist", O_CREAT | O_RDWR | O_APPEND, 0666);
    ip = get_ip();

    if(strcmp(ip, "0.0.0.0") == 0) {
        printf("Your device cant receive, No IP available");
        return;
    }

    printf("Your device's receiver has started, IP received : %s\n", ip);

    char path[25];

    sprintf(path, "/tmp/%s", ip);

    fd = open(path, O_CREAT | O_RDWR, 0666);
    
    

}

char receive_bit() {

    char bit;

    lseek(fd, 0, SEEK_SET);
    if (read(fd, &bit, 1) <= 0) {
        return '#';
    }

    char c;
    off_t pos = 0;
    while (read(fd, &c, 1) == 1) {
        lseek(fd, pos, SEEK_SET);
        write(fd, &c, 1);
        pos++;
        lseek(fd, pos + 1, SEEK_SET);
    }
    ftruncate(fd, pos);

    return bit;
}

void close_receiver() {
    close(fd);
    write(free_list, ip, 16);
    write(free_list, "\n", 1);
}


