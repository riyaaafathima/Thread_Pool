#include <stdio.h>

#include <pthread.h>

#include <unistd.h>

pthread_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t condition = PTHREAD_COND_INITIALIZER;
int task_available = 0;
int task_to_producer = 5;

void *worker(void *arg)
{

    for (int i = 0; i < task_to_producer; i++)
    {
        pthread_mutex_lock(&mutex);

        printf("worker: checking for task");

        /*      
          `task_available` wait until the worker get notified by the producer it checks the condition wheather true;
          after wakes it reaquire the var and checks the condition again and then unlock the var;
        */

        while (task_available == 0)
        {
            printf("Worker: no tasks .. going to sleep ...\n");

            pthread_cond_wait(&condition, &mutex);
        }

        pthread_mutex_unlock(&mutex);

        printf("Worker: task recieved! processing it... \n", i + 1);
        task_available = 0;
        printf("Worker: task %d completed \n", i + 1);
    }

    return NULL;
}

void *producer(void *arg)
{

    for (int i = 0; i < task_to_producer; i++)
    {

        /*
       sleep is a function it tells the current thread to stop execution for approx 2 sec
       */
        sleep(2);

        pthread_mutex_lock(&mutex);

        task_available = 1;
        printf("producer: task added \n", i + 1);

        pthread_cond_signal(&condition);
        pthread_mutex_unlock(&mutex);
    }

    return NULL;
}

int main()
{

    pthread_t producer_thread;
    pthread_t worker_thread;
    pthread_create(&worker_thread, NULL, worker, NULL);
    pthread_create(&producer_thread, NULL, producer, NULL);

    pthread_join(worker_thread, NULL);
    pthread_join(producer_thread, NULL);

    return 0;
}