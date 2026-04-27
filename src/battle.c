//
// Created by noah on 27/04/2026.
//

#include <semaphore.h>
#include "battle.h"

void *druid_thread_func(void *arg) {
  battle_t *battle = (battle_t *)arg;

  printf("%s", DRUID_START);
  while (battle->druid.refills > 0) {
    sem_wait(&battle->druid_sem);
    pthread_mutex_lock(&battle->mutex);
    battle->pot = battle->pot_size;
    battle->druid.refills--;
    printf("Druid: Ah! Yes, yes, I'm awake! Working on it! Beware I can only "
           "make %i more refills after this one.\n",
           battle->druid.refills);
    pthread_mutex_unlock(&battle->mutex);
    sem_post(&battle->sem_pot_full);
  }
  printf("%s", DRUID_END);
  return NULL;
}

void *villager_thread_func(void *arg) {
  villager_t *v = (villager_t *)arg;

  printf("Villager %d: %s", v->id, VILLAGER_START);
  pthread_mutex_lock(&v->battle->mutex);
  while (v->nb_fights > 0) {
    printf("Villager %d: I need a drink... I see %d servings left.\n", v->id,
           v->battle->pot);
    if (v->battle->pot == 0 && v->battle->druid.refills == 0)
      break;
    if (v->battle->pot == 0) {
      printf("Villager %i: Hey Pano wake up! We need more potion.\n", v->id);
      sem_post(&v->battle->druid_sem);
      pthread_mutex_unlock(&v->battle->mutex);
      sem_wait(&v->battle->sem_pot_full);
      continue;
    }
    v->battle->pot--;
    v->nb_fights--;
    printf("Villager %i: Take that roman scum! Only %i left.\n", v->id,
           v->nb_fights);
    pthread_mutex_unlock(&v->battle->mutex);
  }
  printf("%s", VILLAGER_END);
  return NULL;
}

int run_battle(battle_t *battle) {
  pthread_create(&battle->druid_thread, NULL, druid_thread_func, battle);
  for (unsigned int i = 0; i < battle->nb_villagers; i++) {
    pthread_create(&battle->threads[i], NULL, villager_thread_func,
                   &battle->villagers[i]);
  }
  for (unsigned int i = 0; i < battle->nb_villagers; i++) {
    pthread_join(battle->threads[i], NULL);
  }
  return 0;
}