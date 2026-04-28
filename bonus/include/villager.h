/*
** EPITECH PROJECT, 2026
** pano
** File description:
** villager
*/


#ifndef PANO_VILLAGER_H
    #define PANO_VILLAGER_H

    #define VILLAGER_START "Going into battle!\n"
    #define VILLAGER_END "I'm going to sleep now.\n"
    #define VIL "Villager "
    #define DRINK " I need a drink... I see "

typedef struct villager_s {
    unsigned int id;
    unsigned int nb_fights;
    struct battle_s *battle;
} villager_t;

#endif // PANO_VILLAGER_H
