/*
** EPITECH PROJECT, 2026
** pano
** File description:
** battle
*/

#include "battle.h"
#include <pthread.h>
#include <semaphore.h>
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
}

static void fight(villager_t *v)
{
    v->battle->pot--;
    v->nb_fights--;
    printf("Villager %d: Take that roman scum! Only %d left.\n", v->id,
        v->nb_fights);
    pthread_mutex_unlock(&v->battle->mutex);
}

void *villager_thread_func(void *arg)
{
    villager_t *v = (villager_t *)arg;

    while (1) {
        pthread_mutex_lock(&v->battle->mutex);
        if (v->nb_fights <= 0) {
            pthread_mutex_unlock(&v->battle->mutex);
            break;
        }
        printf("%s%d:%s%d servings left.\n", VIL, v->id, DRINK, v->battle->pot);
        if (v->battle->pot == 0 && v->battle->druid.refills == 0) {
            pthread_mutex_unlock(&v->battle->mutex);
            break;
        }
        if (v->battle->pot == 0) {
            call_druid(v);
        }
        fight(v);
    }
    return NULL;
}

int run_battle(battle_t *battle)
{
    pthread_create(&battle->druid_thread, NULL, druid_thread_func, battle);
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        printf("Villager %d: %s", battle->villagers[i].id, VILLAGER_START);
        sleep(2);
    }
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        pthread_create(&battle->threads[i], NULL, villager_thread_func,
            &battle->villagers[i]);
        sleep(2);
    }
    for (unsigned int i = 0; i < battle->nb_villagers; i++)
        printf("Villager %d: %s", battle->villagers[i].id, VILLAGER_END);
    for (unsigned int i = 0; i < battle->nb_villagers; i++) {
        pthread_join(battle->threads[i], NULL);
    }
    return 0;
}
