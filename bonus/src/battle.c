/*
** EPITECH PROJECT, 2026
** pano
** File description:
** battle
*/

#include "battle.h"
#include <pthread.h>
#include <semaphore.h>
#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

void *druid_thread_func(void *arg)
{
    battle_t *battle = (battle_t *)arg;

    printf("%s", DRUID_START);
    while (battle->druid.refills > 0) {
        sem_wait(&battle->druid_sem);
        pthread_mutex_lock(&battle->mutex);
        battle->pot = battle->pot_size;
        battle->druid.refills--;
        printf("Druid: Ah! Yes, yes, I'm awake! Working on it!"
            " Beware I can only make %i more refills after this one.\n",
            battle->druid.refills);
        for (unsigned int i = 0; i < battle->nb_villagers; i++) {
            sem_post(&battle->sem_pot_full);
        }
        pthread_mutex_unlock(&battle->mutex);
    }
    printf("%s", DRUID_END);
    return NULL;
}

static void call_druid(villager_t *v)
{
    printf("Villager %d: Hey Pano wake up! We need more potion.\n", v->id);
    sem_post(&v->battle->druid_sem);
    pthread_mutex_unlock(&v->battle->mutex);
    sem_wait(&v->battle->sem_pot_full);
    pthread_mutex_lock(&v->battle->mutex);
}



static bool fight(villager_t *v, unsigned int roman_strength)
{
    v->battle->pot--;
    v->battle->waiters++;
    if (v->battle->waiters < roman_strength) {
        printf("Villager %d: I'm waiting for backups (%d/%d)\n",
               v->id, v->battle->waiters, roman_strength);
        pthread_cond_wait(&v->battle->fight_cond, &v->battle->mutex);
    } else {
        printf("Villager %d: We are %d! CHARGE!\n", v->id, roman_strength);
        v->battle->waiters = 0;
        v->battle->actual_roman++;
        pthread_cond_broadcast(&v->battle->fight_cond);
    }
    v->nb_fights--;
    return true;
}

void *villager_thread_func(void *arg)
{
    villager_t *v = (villager_t *)arg;
    unsigned int actual_strength = 0;

    while (1) {
        pthread_mutex_lock(&v->battle->mutex);
        if (v->nb_fights <= 0 || v->battle->actual_roman >= v->battle->nb_romans) {
            v->battle->standing_villagers--;
            pthread_cond_broadcast(&v->battle->fight_cond);
            pthread_mutex_unlock(&v->battle->mutex);
            break;
        }
        if (v->battle->pot == 0) {
            if (v->battle->druid.refills == 0) {
                v->battle->standing_villagers--;
                pthread_cond_broadcast(&v->battle->fight_cond);
                pthread_mutex_unlock(&v->battle->mutex);
                break;
            }
            call_druid(v);
        }
        actual_strength = v->battle->romans[v->battle->actual_roman];
        if (v->battle->standing_villagers < actual_strength) {
            printf("Villager %d: Run you fools!\n", v->id);
            v->battle->standing_villagers--;
            pthread_cond_broadcast(&v->battle->fight_cond);
            pthread_mutex_unlock(&v->battle->mutex);
            break;
        }
        fight(v, actual_strength);
        pthread_mutex_unlock(&v->battle->mutex);
    }
    return NULL;
}

int run_battle(battle_t *battle)
{
    pthread_create(&battle->druid_thread, NULL, druid_thread_func, battle);
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        printf("Villager %d: %s", battle->villagers[i].id, VILLAGER_START);
    }
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        pthread_create(&battle->threads[i], NULL, villager_thread_func,
            &battle->villagers[i]);
    }
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        pthread_join(battle->threads[i], NULL);
    }
    for (unsigned int i = 0; i < battle->nb_villagers; i++)
        printf("Villager %d: %s", battle->villagers[i].id, VILLAGER_END);
    return 0;
}
