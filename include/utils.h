/*
** EPITECH PROJECT, 2026
** pano
** File description:
** utilities header
*/

#ifndef PANO_UTILS_H
    #define PANO_UTILS_H

    #include <stdbool.h>
    #include "battle.h"

bool is_digit(int i, char **argv);
bool check_args(int argc, char *argv[]);
unsigned int set_battle(char **argv, battle_t *battle);

#endif // PANO_UTILS_H
