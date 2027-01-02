#include <stdio.h>
#include <stdbool.h>
#include "fault_code.h"

FILE *getfile(const char *filename, const char *mode){
    if(filename == NULL || mode == NULL){
        return NULL;
    }

    FILE *fptr = fopen(filename, mode);
    if (fptr == NULL){
        printf("Failed to open file.\n");
        return NULL;
    }

    return fptr;
}

bool fault_save_csv(const FaultCode *fault, size_t count, const char *filename){
    if(fault == NULL || count == 0 || filename == NULL){
        return false;
    }

    FILE *fptr = getfile(filename, "w");
    if(fptr == NULL){
        return false;
    }

    if (fprintf(fptr, "fault_id,fault_code,description,status,detected_at\n") < 0){
        fclose(fptr);
        return false;
    }

    for(size_t i = 0; i < count; i++){
        if (fprintf(fptr,
            "%u,%s,%s,%d,%lld\n",
            fault[i].fault_id,
            fault[i].fault_code,
            fault[i].description,
            fault[i].status,
            (long long)fault[i].detected_at) < 0){
            fclose(fptr);
            return false;
        }
    }
    return fclose(fptr) == 0;
}
