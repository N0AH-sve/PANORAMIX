//
// Created by noah on 27/04/2026.
//

#ifndef PANO_VILLAGER_H
#define PANO_VILLAGER_H
#include <stdbool.h>

#define VILLAGER_START "Going into battle!\n"
#define VILLAGER_END "I'm going to sleep now.\n"

typedef struct villager_s {
  unsigned int id;
  unsigned int nb_fights;
  struct battle_s *battle;
} villager_t;

#endif // PANO_VILLAGER_H
