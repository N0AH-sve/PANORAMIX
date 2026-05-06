/*
** EPITECH PROJECT, 2026
** pano
** File description:
** main
*/

#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/battle.h"

#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>

static bool is_digit(int i, char **argv)
{
    for (int j = 0; argv[i][j]; j++) {
        if (!isdigit(argv[i][j]))
            return false;
    }
    return true;
}

static bool check_args(int argc, char *argv[])
{
    if (argc != 5)
        return false;
    for (int i = 1; i < 5; i++) {
        if (argv[i][0] == '-')
            return false;
        if (!is_digit(i, argv))
            return false;
        if (atoi(argv[i]) <= 0 && i != 4)
            return false;
    }
    return true;
}

unsigned int set_battle(char **argv, battle_t *battle)
{
    battle->nb_villagers = atoi(argv[1]);
    battle->pot_size = atoi(argv[2]);
    battle->nb_fights = atoi(argv[3]);
    battle->druid.refills = atoi(argv[4]);
    battle->pot = battle->pot_size;
    battle->villagers = malloc(sizeof(villager_t) * battle->nb_villagers);
    battle->threads = malloc(sizeof(pthread_t) * battle->nb_villagers);
    if (battle->villagers == NULL || battle->threads == NULL)
        return 84;
    pthread_mutex_init(&battle->mutex, NULL);
    sem_init(&battle->druid_sem, 0, 0);
    sem_init(&battle->sem_pot_full, 0, 0);
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        battle->villagers[i].id = i;
        battle->villagers[i].nb_fights = battle->nb_fights;
        battle->villagers[i].battle = battle;
    }
    return 0;
}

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
