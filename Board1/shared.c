#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

// 1. Shared Resources
volatile int  a = 0; 
pthread_mutex_t lock;


// Thread similiar to M4

void* incrementer_thread(void* arg){
    while(1){
        sleep(3);

        pthread_mutex_lock(&lock);
        a++;
        printf(" M4 thread incremented a to %d\r\n",a);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

void* M7_thread(void* arg){
    while(1){
        sleep(7);

        pthread_mutex_lock(&lock);
        a= a*2;
        printf("M7 thread calculation 2*a = %d\r\n",a);
        pthread_mutex_unlock(&lock);
    }
    return NULL;
}

int main(){
    printf("Hello");
    pthread_t t_m4, t_m7;

    if(pthread_mutex_init(&lock,NULL)!=0){
        printf("Mutex initialization failed");
        return 1;
    }

    pthread_create(&t_m4,NULL,incrementer_thread,NULL);
    pthread_create(&t_m7,NULL,M7_thread,NULL);

    pthread_join(t_m4,NULL);
    pthread_join(t_m7,NULL);

    pthread_mutex_destroy(&lock);
    return 0;
}