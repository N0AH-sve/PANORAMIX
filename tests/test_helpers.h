/*
** EPITECH PROJECT, 2026
** pano
** File description:
** test helpers
*/

#ifndef PANO_TEST_HELPERS_H
    #define PANO_TEST_HELPERS_H

    #include <stdlib.h>
    #include <pthread.h>
    #include <semaphore.h>
    #include "battle.h"

static inline void cleanup_battle(battle_t *battle)
{
    if (battle->villagers)
        free(battle->villagers);
    if (battle->threads)
        free(battle->threads);
    pthread_mutex_destroy(&battle->mutex);
    sem_destroy(&battle->druid_sem);
    sem_destroy(&battle->sem_pot_full);
}

#endif // PANO_TEST_HELPERS_H
