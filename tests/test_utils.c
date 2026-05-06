/*
** EPITECH PROJECT, 2026
** pano
** File description:
** tests for utils.c
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include "../include/battle.h"
#include "../include/utils.h"
#include "test_helpers.h"

/* ============= TEST SUITE: is_digit FUNCTION ============= */

Test(utils_is_digit, digit_single_valid_digit)
{
    char *argv[] = {"prog", "5"};
    cr_assert(is_digit(1, argv), "Should recognize single digit");
}

Test(utils_is_digit, digit_multiple_digits)
{
    char *argv[] = {"prog", "12345"};
    cr_assert(is_digit(1, argv), "Should recognize multiple digits");
}

Test(utils_is_digit, digit_leading_zeros)
{
    char *argv[] = {"prog", "00123"};
    cr_assert(is_digit(1, argv), "Should recognize leading zeros");
}

Test(utils_is_digit, digit_invalid_letter_start)
{
    char *argv[] = {"prog", "a123"};
    cr_assert_not(is_digit(1, argv), "Should reject letter at start");
}

Test(utils_is_digit, digit_invalid_letter_end)
{
    char *argv[] = {"prog", "123a"};
    cr_assert_not(is_digit(1, argv), "Should reject letter at end");
}

Test(utils_is_digit, digit_invalid_mixed)
{
    char *argv[] = {"prog", "12a34"};
    cr_assert_not(is_digit(1, argv), "Should reject mixed alphanumeric");
}

Test(utils_is_digit, digit_invalid_space)
{
    char *argv[] = {"prog", "123 456"};
    cr_assert_not(is_digit(1, argv), "Should reject space");
}

Test(utils_is_digit, digit_invalid_special_chars)
{
    char *argv[] = {"prog", "123-456"};
    cr_assert_not(is_digit(1, argv), "Should reject special characters");
}

Test(utils_is_digit, digit_zero_string)
{
    char *argv[] = {"prog", "0"};
    cr_assert(is_digit(1, argv), "Should recognize zero");
}

Test(utils_is_digit, digit_large_number)
{
    char *argv[] = {"prog", "999999999"};
    cr_assert(is_digit(1, argv), "Should recognize large numbers");
}

/* ============= TEST SUITE: check_args FUNCTION ============= */

Test(utils_check_args, args_exact_five_arguments)
{
    char *argv[] = {"prog", "5", "10", "5", "2"};
    cr_assert(check_args(5, argv), "Should accept exactly 5 arguments");
}

Test(utils_check_args, args_four_arguments)
{
    char *argv[] = {"prog", "5", "10", "5"};
    cr_assert_not(check_args(4, argv), "Should reject 4 arguments");
}

Test(utils_check_args, args_six_arguments)
{
    char *argv[] = {"prog", "5", "10", "5", "2", "extra"};
    cr_assert_not(check_args(6, argv), "Should reject 6 arguments");
}

Test(utils_check_args, args_negative_villagers)
{
    char *argv[] = {"prog", "-5", "10", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject negative villagers");
}

Test(utils_check_args, args_negative_pot_size)
{
    char *argv[] = {"prog", "5", "-10", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject negative pot_size");
}

Test(utils_check_args, args_negative_fights)
{
    char *argv[] = {"prog", "5", "10", "-5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject negative nb_fights");
}

Test(utils_check_args, args_zero_villagers)
{
    char *argv[] = {"prog", "0", "10", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject zero villagers");
}

Test(utils_check_args, args_zero_pot_size)
{
    char *argv[] = {"prog", "5", "0", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject zero pot_size");
}

Test(utils_check_args, args_zero_fights)
{
    char *argv[] = {"prog", "5", "10", "0", "2"};
    cr_assert_not(check_args(5, argv), "Should reject zero nb_fights");
}

Test(utils_check_args, args_zero_refills_allowed)
{
    char *argv[] = {"prog", "5", "10", "5", "0"};
    cr_assert(check_args(5, argv), "Should allow zero refills");
}

Test(utils_check_args, args_non_numeric_first_param)
{
    char *argv[] = {"prog", "abc", "10", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject non-numeric villagers");
}

Test(utils_check_args, args_non_numeric_second_param)
{
    char *argv[] = {"prog", "5", "xyz", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject non-numeric pot_size");
}

Test(utils_check_args, args_non_numeric_third_param)
{
    char *argv[] = {"prog", "5", "10", "abc", "2"};
    cr_assert_not(check_args(5, argv), "Should reject non-numeric nb_fights");
}

Test(utils_check_args, args_non_numeric_fourth_param)
{
    char *argv[] = {"prog", "5", "10", "5", "xyz"};
    cr_assert_not(check_args(5, argv), "Should reject non-numeric refills");
}

Test(utils_check_args, args_with_flag_prefix)
{
    char *argv[] = {"prog", "-5", "10", "5", "2"};
    cr_assert_not(check_args(5, argv), "Should reject flag-style arguments");
}

Test(utils_check_args, args_all_ones)
{
    char *argv[] = {"prog", "1", "1", "1", "1"};
    cr_assert(check_args(5, argv), "Should accept all ones");
}

Test(utils_check_args, args_large_numbers)
{
    char *argv[] = {"prog", "999999", "999999", "999999", "999999"};
    cr_assert(check_args(5, argv), "Should accept large numbers");
}

Test(utils_check_args, args_mixed_valid_sizes)
{
    char *argv[] = {"prog", "100", "50", "200", "10"};
    cr_assert(check_args(5, argv), "Should accept mixed valid sizes");
}

/* ============= TEST SUITE: set_battle FUNCTION ============= */

Test(utils_set_battle, basic_initialization)
{
    battle_t battle;
    char *argv[] = {"prog", "3", "10", "5", "2"};
    
    unsigned int result = set_battle(argv, &battle);
    
    cr_assert_eq(result, 0, "Should return 0 on success");
    cr_assert_eq(battle.nb_villagers, 3);
    cr_assert_eq(battle.pot_size, 10);
    cr_assert_eq(battle.nb_fights, 5);
    cr_assert_eq(battle.druid.refills, 2);
    cr_assert_eq(battle.pot, 10, "Pot should equal pot_size initially");
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, memory_allocation_villagers)
{
    battle_t battle;
    char *argv[] = {"prog", "10", "20", "15", "5"};
    
    set_battle(argv, &battle);
    
    cr_assert_not_null(battle.villagers, "Villagers array must be allocated");
    
    /* Verify we can access all villagers */
    for (unsigned int i = 0; i < 10; i++) {
        battle.villagers[i].id = i;
        cr_assert_eq(battle.villagers[i].id, i);
    }
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, memory_allocation_threads)
{
    battle_t battle;
    char *argv[] = {"prog", "10", "20", "15", "5"};
    
    set_battle(argv, &battle);
    
    cr_assert_not_null(battle.threads, "Threads array must be allocated");
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, villager_id_initialization)
{
    battle_t battle;
    char *argv[] = {"prog", "5", "15", "10", "3"};
    
    set_battle(argv, &battle);
    
    for (unsigned int i = 0; i < 5; i++) {
        cr_assert_eq(battle.villagers[i].id, i, "Villager id should match index");
    }
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, villager_nb_fights_initialization)
{
    battle_t battle;
    char *argv[] = {"prog", "7", "20", "25", "4"};
    
    set_battle(argv, &battle);
    
    for (unsigned int i = 0; i < 7; i++) {
        cr_assert_eq(battle.villagers[i].nb_fights, 25, 
                    "Each villager nb_fights should match battle nb_fights");
    }
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, villager_battle_reference)
{
    battle_t battle;
    char *argv[] = {"prog", "4", "10", "8", "2"};
    
    set_battle(argv, &battle);
    
    for (unsigned int i = 0; i < 4; i++) {
        cr_assert_eq(battle.villagers[i].battle, &battle, 
                    "Each villager should reference the battle");
    }
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, single_villager)
{
    battle_t battle;
    char *argv[] = {"prog", "1", "5", "3", "1"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.nb_villagers, 1);
    cr_assert_eq(battle.villagers[0].id, 0);
    cr_assert_eq(battle.villagers[0].nb_fights, 3);
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, many_villagers)
{
    battle_t battle;
    char *argv[] = {"prog", "100", "500", "200", "50"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.nb_villagers, 100);
    cr_assert_eq(battle.pot_size, 500);
    
    /* Spot check some villagers */
    cr_assert_eq(battle.villagers[0].id, 0);
    cr_assert_eq(battle.villagers[50].id, 50);
    cr_assert_eq(battle.villagers[99].id, 99);
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, zero_refills)
{
    battle_t battle;
    char *argv[] = {"prog", "5", "10", "8", "0"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.druid.refills, 0, "Should allow zero refills");
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, high_refills)
{
    battle_t battle;
    char *argv[] = {"prog", "5", "10", "8", "1000"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.druid.refills, 1000, "Should handle high refill counts");
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, minimum_values)
{
    battle_t battle;
    char *argv[] = {"prog", "1", "1", "1", "0"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.nb_villagers, 1);
    cr_assert_eq(battle.pot_size, 1);
    cr_assert_eq(battle.nb_fights, 1);
    cr_assert_eq(battle.druid.refills, 0);
    cr_assert_eq(battle.pot, 1);
    
    cleanup_battle(&battle);
}

Test(utils_set_battle, synchronization_primitives_initialized)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "5", "3", "1"};
    
    /* If mutex/semaphores aren't initialized properly, 
       cleanup will segfault */
    set_battle(argv, &battle);
    cleanup_battle(&battle);
    
    cr_assert(true, "Mutex and semaphores should initialize without error");
}

Test(utils_set_battle, idempotent_initialization)
{
    battle_t battle1, battle2;
    char *argv[] = {"prog", "5", "10", "5", "2"};
    
    set_battle(argv, &battle1);
    set_battle(argv, &battle2);
    
    cr_assert_eq(battle1.nb_villagers, battle2.nb_villagers);
    cr_assert_eq(battle1.pot_size, battle2.pot_size);
    cr_assert_eq(battle1.nb_fights, battle2.nb_fights);
    cr_assert_eq(battle1.druid.refills, battle2.druid.refills);
    
    cleanup_battle(&battle1);
    cleanup_battle(&battle2);
}
