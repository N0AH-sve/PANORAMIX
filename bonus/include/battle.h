/*
** EPITECH PROJECT, 2026
** pano
** File description:
** battle
*/

#include "druid.h"
#include "villager.h"
#include <semaphore.h>

#ifndef PANO_BATTLE_H
    #define PANO_BATTLE_H

    #define MAX_ROMAN 4600

typedef struct battle_s {
    unsigned int nb_villagers;
    unsigned int nb_fights;
    unsigned int pot;
    unsigned int *romans;
    unsigned int actual_roman;
    unsigned int nb_romans;
    pthread_cond_t fight_cond;
    unsigned int standing_villagers;
    unsigned int waiters;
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
