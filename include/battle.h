//
// Created by noah on 27/04/2026.
//

#include "druid.h"
#include "villager.h"
#include <pthread.h>
#include <stdio.h>
#include  <semaphore.h>
#include <pthread.h>
//#include <bits/pthreadtypes.h>

#ifndef PANO_BATTLE_H
#define PANO_BATTLE_H

typedef struct battle_s {
  unsigned int nb_villagers;
  unsigned int nb_fights;
  unsigned int pot;
  druid_t druid;
  villager_t *villagers;
  unsigned int pot_size;
  pthread_t *threads;
  pthread_t druid_thread;
  pthread_mutex_t mutex;
  sem_t druid_sem;
  sem_t sem_pot_full;
} battle_t;

int run_battle(battle_t *battle);

#endif // PANO_BATTLE_H
