#include <stdio.h>
#include <stdint.h>

#define BUFFER_SIZE 8

void ringbuf_init(void);
int ringbuf_write(uint8_t data);
int ringbuf_read(uint8_t *data);
uint8_t ringbuf_count(void);
int ringbuf_is_full(void);
int ringbuf_is_empty(void);

uint8_t buffer[BUFFER_SIZE];
uint8_t head = 0;
uint8_t tail = 0;
uint8_t count = 0;

int main(){

    ringbuf_init();

    for(uint8_t i = 0x41; i <= 0x48; i++){
        if(ringbuf_write(i)){
            printf("[WRITE] 0X%02X (COUNT: %d)\n", i, ringbuf_count());
        }
    }
    if(ringbuf_write(0x99)){
        printf("[WRITE] 0x99 -> PASS\n");
    }
    else{
        printf("[WRITE] 0x99 -> FAIL [BUFFER FULL]\n");
    }
    uint8_t data;
    for(int i = 0; i < 3; i++){
        if(ringbuf_read(&data)){
            printf("[READ] 0x%02X (COUNT: %d)\n", data, ringbuf_count());
        }
    }

    for(uint8_t i = 0x49; i <= 0x4B; i++){
        if(ringbuf_write(i)){
            printf("[WRITE] 0x%02X (COUNT: %d)\n", i, ringbuf_count());
        }
    }

    for(int i = 0; i < BUFFER_SIZE; i++){
        if(ringbuf_read(&data)){
            printf("[READ] 0x%02X (COUNT: %d)\n", data, ringbuf_count());
        }
    }

    printf("Count: %d\n", ringbuf_count());
    if(ringbuf_is_full()){
        printf("Buffer is full\n");
    }else{
        printf("Buffer is empty\n");
    }

    if(ringbuf_read(&data)){
        printf("[READ] 0x%02X (COUNT: %d)\n", data, ringbuf_count());
    }
    else{
        printf("[READ FAILED] Buffer is empty\n");
    }
    return 0;
}

void ringbuf_init(void){
    head = 0;
    tail = 0;
    count = 0;
}

int ringbuf_write(uint8_t data){
    if(count == BUFFER_SIZE){
        return 0;
    }

    buffer[head] = data;
    head = (head + 1) & (BUFFER_SIZE - 1);
    count++;

    return 1;
}

int ringbuf_read(uint8_t *data){
    if(count == 0){
        return 0;
    }

    *data = buffer[tail];
    tail = (tail + 1) & (BUFFER_SIZE - 1);
    count--;

    return 1;
}

uint8_t ringbuf_count(void){
    return count;
}

int ringbuf_is_full(void){
    if(count == BUFFER_SIZE){
        return 1;
    }
    else{
        return 0;
    }
}

int ringbuf_is_empty(void){
    if(count == 0){
        return 1;
    }
    else{
        return 0;
    }
}