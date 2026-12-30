#include<stdio.h>
#include<fcntl.h>
#include<unistd.h>

char ip_str[16];

static short ip[4];

static int fd;

void read_ip() {
    fd = open("/tmp/ip", O_CREAT | O_RDWR, 0666);

    read(fd, ip_str, 16);

    sscanf(ip_str, "%hd.%hd.%hd.%hd", &ip[0], &ip[1], &ip[2], &ip[3]);

}

int increase() {
    int current = 3;
    
    while(ip[current] + 1 > 255) {
        if (current == 0 && (ip[0] + 1) > 255) {
            printf("No addresses available");
            return -1;
        }

        current -= 1;
    }

    ip[current] += 1;

    for (int i=current+1; i<4; i++) {
        ip[i] = 0;
    }

    return 1;

}

char* get_ip() {

    read_ip();

    static char current_ip[16];

    int valid_increase = increase();

    if (valid_increase == -1) {
        return "0.0.0.0";
    }

    sprintf(current_ip, "%d.%d.%d.%d", ip[0], ip[1], ip[2], ip[3]);

    lseek(fd, 0, SEEK_SET);
    write(fd, current_ip, 16);


    return current_ip;

}