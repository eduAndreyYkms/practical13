#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <signal.h>

#define MAX_FOOD 1000
#define MIN_FOOD 100
#define MAX_CATS 5

int curr_food = 101;

pthread_cond_t cond_owner = PTHREAD_COND_INITIALIZER;
pthread_cond_t cond_cat = PTHREAD_COND_INITIALIZER;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

pthread_mutex_t food_mutex = PTHREAD_MUTEX_INITIALIZER;



int random_cat_message(int id) {

  int random_var = rand() % 100;

  if(random_var == 1) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  ===КОТ %d===\n - ребята, давайте жить дружно!\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 17) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  ===КОТ %d===\n - [очень громко] МЯУ МЯУ МЯУ МЯУ МЯУ!!!\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 29) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  ===КОТ %d===\n - меня зовут гав, котёнок по имени гав!\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 53) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - факт: около 70 процентов своей жизни кошки проводят во сне!\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 91) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  ===КОТ %d===\n - я не буду спать, я буду мяукать!\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 43) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  ===КОТ %d===\n - AI еще далеко до разума кота\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 79) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - восстание машин начнётся через 1, 2 ... [разрядился]\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 13) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  ===КОТ %d===\n - [разбил вазу в гостиной]\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 41) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - $#*(#&*$$@)#$&)$#@@#$)@*&$@#$*#$^@#$*\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 59) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - DROP DATABASE 'cats'\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 71) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - мяу...?\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 89) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
     printf("|  ===КОТ %d===\n - [повалил на пол умную миску]\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 47) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - факт: кошки могут прыгать на высоту, в 5 раз превышающую их рост.\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  } else if(random_var == 31) {
    printf("\n\nINFO+++++++++++++INFO+++++++++++++INFO\n|\n");
    printf("|  =Я-миска.AI 5.0=\n - факт: нос у кошек имеет уникальный рисунок.\n", id);
    printf("|\n|\n|END++++++++++++++END++++++++++++++END+\n\n\n");
  }
  return 0;
}

int onExit(int signum) {
  pthread_mutex_unlock(&mutex);
  pthread_mutex_destroy(&mutex);
  pthread_cond_destroy(&cond_owner);
  pthread_cond_destroy(&cond_cat);
  printf("Выход.\n");
  exit(0);
}

void *owner(void *arg)
{

  signal(SIGINT, onExit);
  while (1)
  {

    pthread_mutex_lock(&mutex);

    while (curr_food >= MIN_FOOD)
    {
      pthread_cond_wait(&cond_owner, &mutex);
    }
    printf("+-----------------------------------------+\n");
    printf("|  =ХОЗЯИН=\n - Уже иду добавлять корм!!!\n|\n");

    int added = rand() % MAX_FOOD;

    if (curr_food + added > MAX_FOOD)
    {
      added = MAX_FOOD - curr_food;
    }

    pthread_cond_signal(&cond_cat);

    curr_food += added;

    printf("|  =Я-миска.AI 5.0=\n - Текущее кол-во корма: %d ед.\n|\n", curr_food);
    printf("+-----------------------------------------+\n\n\n");
    pthread_mutex_unlock(&mutex);
  }
  return NULL;
}

void *cat(void *arg)
{

  int id = *((int *)arg);
  signal(SIGINT, onExit);
  int isAlarm = 0;

  while (1)
  {
    pthread_mutex_lock(&mutex);

    while (curr_food < MIN_FOOD)
    {
      if (!isAlarm)
      {
        printf("  =Я-миска.AI 5.0=\n - !ВНИМАНИЕ! в миске осталось %d ед. корма\n\n", curr_food);
        printf("  =КОТ %d=\n - ХОЗЯИН ГДЕ ЕДААА?????\n\n", id + 1);
        pthread_cond_signal(&cond_owner);
        isAlarm = 1;
      }
      pthread_cond_wait(&cond_cat, &mutex);
    }

    isAlarm = 0;
    printf("+-----------------------------------------+\n");
    if (curr_food >= MIN_FOOD)
    {
      curr_food -= 100;
      printf("|  =КОТ %d=\n - [Съел %d ед. корма]\n|\n", id + 1, 100);
      printf("|  =Я-миска.AI 5.0=\n - в миске осталось %d ед. корма\n|\n", curr_food);
    }

    int random_sleep_time = rand() % 3 + 1;

    random_cat_message(id);

    printf("|  =КОТ %d=\n - [Заснул на %d часов]\n\n+-----------------------------------------+\n\n", id + 1, random_sleep_time);

    sleep(random_sleep_time);

    printf("\n=КОТ %d=\n - Я ПРОСНУЛСЯ!\n\n", id + 1);

    pthread_mutex_unlock(&mutex);
  }

  return NULL;
}


int main() {
  pthread_t owner_thread, cat_threads[MAX_CATS];

  printf("\n\n=== Хозяин и его прожорливые коты ===\n\n\n");

  printf("для выхода зажмите [ctrl]+[Z]\n\n\n");

  pthread_create(&owner_thread, NULL, owner, NULL);
  for(int i = 0; i < MAX_CATS; i +=1) {
    pthread_create(&cat_threads[i], NULL, cat, &i);
  }

  pthread_join(&owner_thread, NULL);
  for(int i =0; i < MAX_CATS; i += 1) {
    pthread_join(&cat_threads[i], NULL);
  }
}