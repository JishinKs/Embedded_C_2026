#include "Fcontrol.h"
#include "Messages.h"


void send_can_frame(CANFrame frame) {
    printf("Tx: ID=0x%X DLC = %d Data=[ ", frame.id, frame.dlc);
    for (uint8 i = 0; i < frame.dlc; i++)
        printf("%02X ", frame.data[i]);
    printf("]\n");
}
void update_frame(CANFrame * frame)
{
    uint8 counter = frame->data[2] & 0x0F;
    counter++;
    if(counter > 0x0F)
        counter = 0x01;
    frame->data[2] = (frame->data[2] & 0xF0) | counter;
    //random de la byte 3
    for(uint8 i=3;i<frame->dlc;i++)
    {
        frame->data[i] = rand()%256;
    }
}

void sendMessages()
{   static DWORD last40 = 0;
    static DWORD last80 = 0;
    DWORD now = GetTickCount();
    if (now - last40 >= 40) {
        update_frame(&CAN_MESSAGES[2]);
        send_can_frame(CAN_MESSAGES[2]);
        last40 = now;
    }

    if (now - last80 >= 80) {
        update_frame(&CAN_MESSAGES[3]);
        send_can_frame(CAN_MESSAGES[3]);
        last80 = now;
    }

    

    Sleep(1);
    
}