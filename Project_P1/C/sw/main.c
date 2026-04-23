#include "Fcontrol.h"
#include "Messages.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>



/*Pentru build: CTRL+SHIFT+B*/
int main(void) {
    srand(time(NULL));
    initializeMessages();
   

    printf("Sending messages: \n");
    for(;;) {
        sendMessages();
    }
    return 0;
}