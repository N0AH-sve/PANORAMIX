/*
** EPITECH PROJECT, 2026
** pano
** File description:
** main
*/

#include <stdio.h>
#include <stdlib.h>
#include "../include/battle.h"
#include "../include/utils.h"

#include <pthread.h>
#include <semaphore.h>

int main(int argc, char **argv)
{
    battle_t battle;

    if (!check_args(argc, argv)) {
        printf("USAGE: ./panoramix <nb_villagers> "
            "<pot_size> <nb_fights> <nb_refills>\n");
        return 84;
    }
    if (set_battle(argv, &battle) == 84)
        return 84;
    run_battle(&battle);
    free(battle.villagers);
    free(battle.threads);
    pthread_mutex_destroy(&battle.mutex);
    sem_destroy(&battle.druid_sem);
    sem_destroy(&battle.sem_pot_full);
    return 0;
}
