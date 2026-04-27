//
// Created by noah on 27/04/2026.
//

#include "../include/battle.h"
#include "../include/druid.h"
#include "../include/villager.h"
#include <ctype.h>
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

bool check_args(int argc, char *argv[]) {
  int len = 0;

  if (argc != 5)
    return false;
  for (int i = 1; i < 5; i++) {
    if (strcmp(argv[i], "0") == 0)
      continue;
    len = strlen(argv[i]);
    for (int j = 1; j < len - 1; j++) {
      if (isdigit(argv[i][j]) == true)
        return false;
    }
    if (argv[i][0] == '-')
      return false;
  }
  return true;
}

void set_battle(char **argv, battle_t *battle) {
  druid_t druid;
  druid.refills = atoi(argv[4]);
  battle->druid = druid;
  battle->nb_villagers = atoi(argv[1]);
  battle->pot_size = atoi(argv[2]);
  battle->pot = battle->pot_size;
  battle->nb_fights = atoi(argv[3]);
  battle->villagers = malloc(sizeof(villager_t) * battle->nb_villagers);
  if (battle->villagers == NULL)
    exit(84);
  for (unsigned int i = 0; i < battle->nb_villagers; i++) {
    battle->villagers[i].id = i;
    battle->villagers[i].nb_fights = atoi(argv[3]);
    battle->villagers[i].battle = battle;
  }
  battle->threads = malloc(sizeof(pthread_t) * battle->nb_villagers + 1);
  if (battle->threads == NULL)
    exit(84);
  pthread_mutex_init(&battle->mutex, NULL);
  sem_init(&battle->druid_sem, 0, 0);
  sem_init(&battle->sem_pot_full, 0, 0);
}

int main(int argc, char *argv[]) {
  if (!check_args(argc, argv)) {
    return 84;
  }
  battle_t battle;
  set_battle(argv, &battle);
  if (run_battle(&battle) == 84)
    return 84;
  // ici rajouter les messages pour quitter que ce soit le druide où le
  // villageois
  free(battle.villagers);
  return 0;
}