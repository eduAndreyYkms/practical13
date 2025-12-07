#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_RANDOM 1024

int random_num;

int loaded = 0;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t cond_producer = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_consumer = PTHREAD_COND_INITIALIZER;

void *thread_first(void *arg)
{

  while (1)
  {

    pthread_mutex_lock(&mutex);

    while (loaded)
    {
      pthread_cond_wait(&cond_producer, &mutex);
    }

    random_num = rand() % MAX_RANDOM;

    loaded = 1;

    pthread_cond_broadcast(&cond_consumer);

    printf("Отправлено число: %d\n", random_num);

    pthread_mutex_unlock(&mutex);

    sleep(3);
  }
  return NULL;
}

void *thread_second(void *arg)
{

  while (1)
  {
    pthread_mutex_lock(&mutex);

    while(!(loaded && random_num % 2 == 0)) {
      pthread_cond_wait(&cond_consumer, &mutex);
    }

    printf("Квадрат числа: %d\n\n", random_num * random_num);

    loaded = 0;

    pthread_cond_signal(&cond_producer);

    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

void *thread_third(void *arg)
{

  while (1)
  {
    pthread_mutex_lock(&mutex);

    while(!(loaded && random_num % 2 != 0)) {
      pthread_cond_wait(&cond_consumer, &mutex);
    }

    printf("Куб числа: %d\n\n", random_num * random_num * random_num);

    loaded = 0;

    pthread_cond_signal(&cond_producer);

    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}

int main()
{
  pthread_t producer_thread, consumer_thread1, consumer_thread2;

  printf("\n\n>>>РАНДОМНОЕ ЧИСЛО<<<\n\n");
  printf("Для выхода зажмите ctrl + c\n\n\n");

  pthread_create(&producer_thread, NULL, thread_first, NULL);
  pthread_create(&consumer_thread1, NULL, thread_second, NULL);
  pthread_create(&consumer_thread2, NULL, thread_third, NULL);

  pthread_join(producer_thread, NULL);
  pthread_join(consumer_thread1, NULL);
  pthread_join(consumer_thread2, NULL);

  pthread_mutex_unlock(&mutex);

  printf("Работа завершена\n");

  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond_producer);
  pthread_cond_destroy(&cond_consumer);

  return 0;
}