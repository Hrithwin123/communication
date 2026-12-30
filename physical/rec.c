#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>
#include <signal.h>
#include "receiver/receiver.h"

void interrupt_handler(int sig) {
    close_receiver();
    exit(0);
}

int main() {
    open_receiver();

    signal(SIGINT, interrupt_handler);

    while(1) {
        char bit = receive_bit();
        if(bit == '#') {
            continue;
        }
        else {
            printf("%c ", bit);
            fflush(stdout);
        }
        usleep(100000);
    }
   
    close_receiver();

    return 0;

}