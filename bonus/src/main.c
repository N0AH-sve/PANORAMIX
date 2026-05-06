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
    if (argc != 6)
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

static void set_romans(char *file_path, battle_t *battle)
{
    FILE *f = fopen(file_path, "r");
    int c;

    if (!f)
        exit(84);
    battle->nb_romans = 0;
    while ((c = fgetc(f)) != EOF && battle->nb_romans < MAX_ROMAN) {
        if (isdigit(c)) {
            battle->romans[battle->nb_romans] = c - '0';
            battle->nb_romans++;
        }
    }
    fclose(f);
}

void set_battle(char **argv, battle_t *battle)
{
    battle->nb_villagers = atoi(argv[1]);
    battle->pot_size = atoi(argv[2]);
    battle->nb_fights = atoi(argv[3]);
    battle->druid.refills = atoi(argv[4]);
    battle->pot = battle->pot_size;
    battle->villagers = malloc(sizeof(villager_t) * battle->nb_villagers);
    battle->threads = malloc(sizeof(pthread_t) * battle->nb_villagers);
    pthread_mutex_init(&battle->mutex, NULL);
    sem_init(&battle->druid_sem, 0, 0);
    sem_init(&battle->sem_pot_full, 0, 0);
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        battle->villagers[i].id = i;
        battle->villagers[i].nb_fights = battle->nb_fights;
        battle->villagers[i].battle = battle;
    }
    battle->nb_romans = 0;
    battle->romans = malloc(sizeof(unsigned int) * MAX_ROMAN);
    if (battle->romans == NULL)
        exit(84);
    set_romans(argv[5], battle);
    battle->actual_roman = 0;
    battle->waiters = 0;
    pthread_cond_init(&battle->fight_cond, NULL);
    battle->standing_villagers = battle->nb_villagers;
}

int main(int argc, char **argv)
{
    battle_t battle;

    if (!check_args(argc, argv)) {
        printf("USAGE: ./panoramix <nb_villagers> "
            "<pot_size> <nb_fights> <nb_refills> file_path\n");
        return 84;
    }
    set_battle(argv, &battle);
    run_battle(&battle);
    free(battle.villagers);
    free(battle.threads);
    free(battle.romans);
    pthread_mutex_destroy(&battle.mutex);
    sem_destroy(&battle.druid_sem);
    sem_destroy(&battle.sem_pot_full);
    return 0;
}
