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

bool fault_load_csv(FaultCode *faults, size_t capacity, size_t *count, const char *filename){
    if(faults == NULL || capacity == 0 || count == NULL || filename == NULL){
        return false;
    }

    FILE *fptr = getfile(filename, "r");
    if(fptr == NULL){
        return false;
    }

    *count = 0;
    char data[500];

    /* Skip the header. */
    if(fgets(data, sizeof(data), fptr) == NULL){
        fclose(fptr);
        return false;
    }

    while(fgets(data, sizeof(data), fptr) != NULL){
        if(*count >= capacity){
            fclose(fptr);
            return false;
        } //why check this ?

        FaultCode record = {0};
        int status;
        long long detected_at;
        char extra;

        /* Limit string widths to keep the destination arrays safe. */
        int fields = sscanf(data, "%u,%7[^,],%99[^,],%d,%lld %c",
                            &record.fault_id, record.fault_code,
                            record.description, &status, &detected_at, &extra);

        if(fields != 5 || record.fault_id == 0 ||
           (status != FAULT_STATUS_ACTIVE && status != FAULT_STATUS_CLEARED)){
            fclose(fptr);
            return false;
        } // why check this?

        record.status = (FaultStatus)status;
        record.detected_at = (time_t)detected_at;
        if((long long)record.detected_at != detected_at){
            fclose(fptr);
            return false;
        }

        faults[*count] = record;
        (*count)++;
    }

    if(ferror(fptr)){
        fclose(fptr);
        return false;
    }

    return fclose(fptr) == 0;
}

/* Use a separate filename when exporting a copy of the records. */
bool fault_export_csv(const FaultCode *faults, size_t count, const char *filename){
    return fault_save_csv(faults, count, filename);
}

void fault_print_all(const FaultCode *faults, size_t count){
    if(faults == NULL || count == 0){
        printf("No fault records to display.\n");
        return;
    }

    for(size_t i = 0; i < count; i++){
        printf("---------- Fault %zu ----------\n", i + 1);
        printf("Fault ID: %u\n", faults[i].fault_id);
        printf("Fault code: %s\n", faults[i].fault_code);
        printf("Description: %s\n", faults[i].description);

        if(faults[i].status == FAULT_STATUS_ACTIVE){
            printf("Status: ACTIVE\n");
        }else if(faults[i].status == FAULT_STATUS_CLEARED){
            printf("Status: CLEARED\n");
        }else{
            printf("Status: UNKNOWN\n");
        }

        printf("Detected at (Unix timestamp): %lld\n",
               (long long)faults[i].detected_at);
    }
}
