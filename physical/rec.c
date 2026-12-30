#include <stdio.h>
#include <unistd.h>
#include "receiver/receiver.h"

int main() {
    open_receiver();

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