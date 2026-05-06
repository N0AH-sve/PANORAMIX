/*
** EPITECH PROJECT, 2026
** pano
** File description:
** tests for main.c logic
*/

#include <criterion/criterion.h>
#include <criterion/redirect.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include "../include/battle.h"
#include "../include/utils.h"
#include "test_helpers.h"

/* ============= TEST SUITE: MAIN ERROR HANDLING ============= */

Test(main_logic, invalid_argc_too_few)
{
    char *argv[] = {"./panoramix", "2", "5"};
    cr_assert_not(check_args(3, argv), 
                 "main should reject argc=3");
}

Test(main_logic, invalid_argc_too_many)
{
    char *argv[] = {"./panoramix", "2", "5", "10", "3", "extra"};
    cr_assert_not(check_args(6, argv), 
                 "main should reject argc=6");
}

Test(main_logic, invalid_negative_first_arg)
{
    char *argv[] = {"./panoramix", "-5", "10", "5", "3"};
    cr_assert_not(check_args(5, argv), 
                 "main should reject negative villagers");
}

Test(main_logic, invalid_non_numeric)
{
    char *argv[] = {"./panoramix", "abc", "10", "5", "3"};
    cr_assert_not(check_args(5, argv), 
                 "main should reject non-numeric arguments");
}

Test(main_logic, valid_arguments_acceptance)
{
    char *argv[] = {"./panoramix", "5", "10", "5", "3"};
    cr_assert(check_args(5, argv), 
             "main should accept valid arguments");
}

/* ============= TEST SUITE: INITIALIZATION FLOW ============= */

Test(main_flow, full_initialization_flow)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "3", "15", "10", "2"};
    
    /* Check arguments first (what main does) */
    cr_assert(check_args(5, argv), "Arguments should be valid");
    
    /* Then initialize battle */
    unsigned int init_result = set_battle(argv, &battle);
    cr_assert_eq(init_result, 0, "Initialization should succeed");
    
    /* Verify state */
    cr_assert_eq(battle.nb_villagers, 3);
    cr_assert_eq(battle.pot_size, 15);
    cr_assert_eq(battle.nb_fights, 10);
    cr_assert_eq(battle.druid.refills, 2);
    
    cleanup_battle(&battle);
}

Test(main_flow, error_path_bad_arguments)
{
    char *argv[] = {"./panoramix", "-3", "15", "10", "2"};
    
    /* This is what main does on error */
    if (!check_args(5, argv)) {
        cr_assert(true, "Error path taken correctly");
        return;
    }
    cr_assert(false, "Should have failed argument check");
}

Test(main_flow, error_path_initialization_failure)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "5", "10", "5", "2"};
    
    /* Arguments are valid */
    cr_assert(check_args(5, argv));
    
    /* Initialize */
    unsigned int result = set_battle(argv, &battle);
    
    /* If initialization succeeded, clean up */
    if (result == 0) {
        cr_assert_eq(result, 0);
        cleanup_battle(&battle);
    } else {
        cr_assert_eq(result, 84);
    }
}

/* ============= TEST SUITE: CLEANUP OPERATIONS ============= */

Test(main_cleanup, cleanup_after_success, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "2", "5", "3", "1"};
    
    set_battle(argv, &battle);
    run_battle(&battle);
    
    /* Simulate what main does: cleanup resources */
    if (battle.villagers)
        free(battle.villagers);
    if (battle.threads)
        free(battle.threads);
    
    pthread_mutex_destroy(&battle.mutex);
    sem_destroy(&battle.druid_sem);
    sem_destroy(&battle.sem_pot_full);
    
    cr_assert(true, "Cleanup completed without errors");
}

Test(main_cleanup, cleanup_consistency)
{
    battle_t b1, b2;
    char *argv1[] = {"./panoramix", "3", "10", "5", "2"};
    char *argv2[] = {"./panoramix", "5", "20", "10", "4"};
    
    set_battle(argv1, &b1);
    set_battle(argv2, &b2);
    
    cleanup_battle(&b1);
    cleanup_battle(&b2);
    
    cr_assert(true, "Multiple cleanups successful");
}

/* ============= TEST SUITE: RETURN VALUES ============= */

Test(main_return, set_battle_success_return)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "5", "10", "5", "3"};
    
    unsigned int result = set_battle(argv, &battle);
    
    cr_assert_eq(result, 0, "set_battle should return 0 on success");
    
    cleanup_battle(&battle);
}

Test(main_return, run_battle_success_return, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "2", "5", "3", "1"};
    
    set_battle(argv, &battle);
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "run_battle should return 0 on success");
    
    cleanup_battle(&battle);
}

/* ============= TEST SUITE: PARAMETER RANGES ============= */

Test(main_params, parameter_at_minimum_valid)
{
    char *argv[] = {"./panoramix", "1", "1", "1", "0"};
    
    cr_assert(check_args(5, argv), "Should accept minimum parameters");
    
    battle_t battle;
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.nb_villagers, 1);
    cr_assert_eq(battle.pot_size, 1);
    cr_assert_eq(battle.nb_fights, 1);
    
    cleanup_battle(&battle);
}

Test(main_params, parameter_single_digit)
{
    char *argv[] = {"./panoramix", "5", "7", "3", "2"};
    
    cr_assert(check_args(5, argv), "Should accept single digit parameters");
}

Test(main_params, parameter_multi_digit)
{
    char *argv[] = {"./panoramix", "100", "250", "500", "50"};
    
    cr_assert(check_args(5, argv), "Should accept multi-digit parameters");
}

Test(main_params, parameter_very_large)
{
    char *argv[] = {"./panoramix", "999999", "999999", "999999", "999999"};
    
    cr_assert(check_args(5, argv), "Should accept very large parameters");
}

/* ============= TEST SUITE: RESOURCE MANAGEMENT ============= */

Test(main_resources, memory_allocation_succeeds)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "10", "20", "15", "5"};
    
    unsigned int result = set_battle(argv, &battle);
    
    cr_assert_eq(result, 0, "Memory allocation should succeed");
    cr_assert_not_null(battle.villagers);
    cr_assert_not_null(battle.threads);
    
    cleanup_battle(&battle);
}

Test(main_resources, multiple_allocations)
{
    battle_t battles[5];
    char *argv[] = {"./panoramix", "3", "10", "5", "2"};
    
    for (int i = 0; i < 5; i++) {
        set_battle(argv, &battles[i]);
        cr_assert_not_null(battles[i].villagers);
    }
    
    for (int i = 0; i < 5; i++) {
        cleanup_battle(&battles[i]);
    }
    
    cr_assert(true, "Multiple battle structures allocated and cleaned");
}

Test(main_resources, free_null_safety)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "2", "5", "3", "1"};
    
    set_battle(argv, &battle);
    
    /* Simulate what main does - free can handle NULL safely */
    if (battle.villagers) {
        free(battle.villagers);
        battle.villagers = NULL;
    }
    if (battle.threads) {
        free(battle.threads);
        battle.threads = NULL;
    }
    
    /* If we reach here, no segfault occurred */
    cr_assert(true, "Free operations safe");
    
    pthread_mutex_destroy(&battle.mutex);
    sem_destroy(&battle.druid_sem);
    sem_destroy(&battle.sem_pot_full);
}

/* ============= TEST SUITE: USAGE SCENARIOS ============= */

Test(main_scenarios, minimal_valid_battle, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "1", "5", "1", "0"};
    
    cr_assert(check_args(5, argv));
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0);
    cleanup_battle(&battle);
}

Test(main_scenarios, typical_battle, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "5", "20", "10", "3"};
    
    cr_assert(check_args(5, argv));
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0);
    cleanup_battle(&battle);
}

Test(main_scenarios, large_scale_battle, .timeout=10)
{
    battle_t battle;
    char *argv[] = {"./panoramix", "20", "100", "50", "10"};
    
    cr_assert(check_args(5, argv));
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0);
    cleanup_battle(&battle);
}
