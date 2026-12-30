#include "sender/sender.h"
#include<unistd.h>


int main() {

    open_sender();

    char buffer[10] = "11110000";

    for (int i=0; i<8; i++) {
        send_bit(buffer[i]);
    }

    close_sender();

    return 0;

}
