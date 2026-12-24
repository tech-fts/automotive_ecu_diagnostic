#include <stdio.h>
#include "ecu.h"

int main(){
    ECU ecuengine = {0};

    if(!ecu_init(&ecuengine, 1001)){
        printf("ECU initialization failed!\n");
        return 1;
    }

    printf("ECU initialized successfully!\n");

    if(ecu_is_initialized(&ecuengine)){
        printf("ECU is ready.\n");
    }else{
        printf("ECU is not initialized.\n");
        return 1;
    }

    if(ecu_set_status(&ecuengine, ECU_STATUS_WARNING)){
        printf("Failed to update ECU status!\n");
        return 1;
    }

    printf("ECU status updated successfully.\n");

    ECUStatus currrent_status;

    currrent_status = ecu_get_status(&ecuengine);

    switch(currrent_status){

        case ECU_STATUS_OK:
            printf("ECU status: OK\n");
            break;
        
        case ECU_STATUS_WARNING:
            printf("ECU status : Warning\n");
            break;
        
        case ECU_STATUS_FAULT:
            printf("ECU status : FAULT\n");
            break;
        
        default:
            printf("ECU status : Invalid\n");
            break;
    }

    printf("ECU ID: %u\n", ecuengine.ecu_id);

    return 0;
}