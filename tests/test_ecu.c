#include <stdio.h>
#include <assert.h>
#include "ecu.h"

void test_ecu_init(void){
    ECU ecu = {0};

    bool result = ecu_init(&ecu, 1001);

    assert(result == true);
    assert(ecu.ecu_id == 1001);
    assert(ecu.status == ECU_STATUS_OK);
    assert(ecu.initialized == true);

    //null check
    assert(ecu_init(NULL, 1001) == false);

    printf("ecu init test passed:\n");
}

void test_ecu_set_status(void){
    ECU ecu = {0};

    assert(ecu_set_status(&ecu, ECU_STATUS_WARNING) != false);

    bool result  = ecu_init(&ecu, 1001);
    assert(result == true);

    result = ecu_set_status(&ecu, ECU_STATUS_WARNING);
    assert(result == true);
    assert(ecu.status == ECU_STATUS_WARNING);

    assert(ecu_set_status(&ecu, (ECUStatus)99) == false);

    assert(ecu_set_status(NULL, ECU_STATUS_WARNING) == false);

    printf("ECU set status passed:\n");
}

void test_ecu_get_status(void){
    ECU ecu = {0};

    assert(ecu_get_status(&ecu) == ECU_STATUS_FAULT);

    // init ecu
    bool result = ecu_init(&ecu, 1001);
    assert(result == true);

    assert(ecu_get_status(&ecu) == ECU_STATUS_OK);

    result = ecu_set_status(&ecu, ECU_STATUS_FAULT);
    assert(result == true);

    assert(ecu_get_status(&ecu) == ECU_STATUS_FAULT);

    assert(ecu_get_status(NULL) == ECU_STATUS_FAULT);

    printf("test ecu get status passed\n");

}

void test_ecu_is_initialized(void){
    ECU ecu = {0};

    assert(ecu_is_initialized(&ecu) == false);

    bool result = ecu_init(&ecu, 1001);
    assert(result == true);

    assert(ecu_is_initialized(&ecu) == true);

    assert(ecu_is_initialized(NULL) == false );

    printf("testing ecu initiaqlized passed: \n");
}

int main(){
    printf("Testing ecu started....");

    test_ecu_init();
    test_ecu_set_status();
    test_ecu_get_status();
    test_ecu_is_initialized();

    printf("test ecu is passed\n");

    return 0;
}