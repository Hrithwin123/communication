#include <fcntl.h>
#include <unistd.h>
#include "config.h"

void physical_config(char *path) {
    int fd = open(path, O_CREAT | O_RDWR, 0666);
    close(fd);
}

