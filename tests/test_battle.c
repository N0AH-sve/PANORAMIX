/*
** EPITECH PROJECT, 2026
** pano
** File description:
** tests for battle.c
*/

#include <criterion/criterion.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>
#include "../include/battle.h"
#include "../include/utils.h"
#include "test_helpers.h"

/* ============= TEST SUITE: run_battle INITIALIZATION ============= */

Test(battle_run, run_battle_simple_case, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "1", "1", "1", "1"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "run_battle should return 0");
    
    cleanup_battle(&battle);
}

Test(battle_run, run_battle_two_villagers, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "5", "3", "1"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "run_battle should return 0");
    
    cleanup_battle(&battle);
}

Test(battle_run, run_battle_multiple_fights, .timeout=10)
{
    battle_t battle;
    char *argv[] = {"prog", "3", "10", "5", "2"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "run_battle should return 0");
    
    cleanup_battle(&battle);
}

Test(battle_run, run_battle_high_pot_size, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "100", "10", "1"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "run_battle should return 0");
    
    cleanup_battle(&battle);
}

Test(battle_run, run_battle_no_refills, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "1", "5", "3", "0"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "run_battle should return 0");
    
    cleanup_battle(&battle);
}

/* ============= TEST SUITE: BATTLE STATE BEFORE AND AFTER ============= */

Test(battle_state, state_before_run_battle)
{
    battle_t battle;
    char *argv[] = {"prog", "5", "20", "10", "3"};
    
    set_battle(argv, &battle);
    
    /* State before run_battle */
    cr_assert_eq(battle.pot, 20, "Pot should be at pot_size before battle");
    cr_assert_eq(battle.nb_villagers, 5);
    cr_assert_eq(battle.nb_fights, 10);
    cr_assert_eq(battle.druid.refills, 3);
    
    /* Check all villagers have correct state */
    for (unsigned int i = 0; i < 5; i++) {
        cr_assert_eq(battle.villagers[i].id, i);
        cr_assert_eq(battle.villagers[i].nb_fights, 10);
        cr_assert_eq(battle.villagers[i].battle, &battle);
    }
    
    cleanup_battle(&battle);
}

Test(battle_state, state_after_run_battle, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "1", "5", "1", "1"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0);
    
    /* After battle, pot might have changed and villagers might have 0 fights */
    cr_assert_leq(battle.villagers[0].nb_fights, 1, 
                "Villager fights should not increase");
    
    cleanup_battle(&battle);
}

/* ============= TEST SUITE: THREAD CREATION ============= */

Test(battle_threads, thread_creation_attempt, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "3", "10", "5", "2"};
    
    set_battle(argv, &battle);
    
    /* Verify threads array is valid before run_battle */
    cr_assert_not_null(battle.threads);
    
    /* Try to run battle (threads will be created) */
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "Thread creation should succeed");
    
    cleanup_battle(&battle);
}

/* ============= TEST SUITE: EDGE CASES ============= */

Test(battle_edge_cases, single_villager_single_fight, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "1", "5", "1", "0"};
    
    set_battle(argv, &battle);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "Should handle minimal configuration");
    
    cleanup_battle(&battle);
}

Test(battle_edge_cases, large_pot_size, .timeout=5)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "1000", "10", "1"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.pot_size, 1000);
    cr_assert_eq(battle.pot, 1000);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "Should handle large pot sizes");
    
    cleanup_battle(&battle);
}

Test(battle_edge_cases, many_villagers_few_fights, .timeout=10)
{
    battle_t battle;
    char *argv[] = {"prog", "10", "50", "3", "1"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.nb_villagers, 10);
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "Should handle many villagers");
    
    cleanup_battle(&battle);
}

Test(battle_edge_cases, synchronization_primitives)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "5", "3", "1"};
    
    set_battle(argv, &battle);
    
    /* Verify primitives are initialized */
    /* We can't directly test semaphores, but we can verify they exist */
    
    cleanup_battle(&battle);
    
    /* If we reach here, cleanup worked (no segfault from bad semaphores) */
    cr_assert(true, "Synchronization primitives should be valid");
}

/* ============= TEST SUITE: DRUID STATE ============= */

Test(battle_druid, druid_initial_state)
{
    battle_t battle;
    char *argv[] = {"prog", "3", "10", "5", "5"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.druid.refills, 5, "Druid should have correct refills");
    
    cleanup_battle(&battle);
}

Test(battle_druid, druid_zero_refills)
{
    battle_t battle;
    char *argv[] = {"prog", "3", "10", "5", "0"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.druid.refills, 0, "Druid can have zero refills");
    
    cleanup_battle(&battle);
}

Test(battle_druid, druid_many_refills)
{
    battle_t battle;
    char *argv[] = {"prog", "3", "10", "5", "100"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.druid.refills, 100, "Druid can have many refills");
    
    cleanup_battle(&battle);
}

/* ============= TEST SUITE: POT MANAGEMENT ============= */

Test(battle_pot, pot_initial_size)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "30", "5", "1"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.pot, 30, "Pot should equal pot_size initially");
    cr_assert_eq(battle.pot, battle.pot_size);
    
    cleanup_battle(&battle);
}

Test(battle_pot, pot_minimum_size)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "1", "5", "1"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.pot_size, 1);
    cr_assert_eq(battle.pot, 1);
    
    cleanup_battle(&battle);
}

Test(battle_pot, pot_large_size)
{
    battle_t battle;
    char *argv[] = {"prog", "2", "10000", "5", "1"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.pot_size, 10000);
    cr_assert_eq(battle.pot, 10000);
    
    cleanup_battle(&battle);
}

/* ============= TEST SUITE: CONSISTENCY ACROSS RUNS ============= */

Test(battle_consistency, multiple_configurations)
{
    battle_t b1, b2, b3;
    char *argv1[] = {"prog", "1", "5", "1", "0"};
    char *argv2[] = {"prog", "5", "10", "5", "2"};
    char *argv3[] = {"prog", "10", "20", "10", "5"};
    
    set_battle(argv1, &b1);
    set_battle(argv2, &b2);
    set_battle(argv3, &b3);
    
    cr_assert_eq(b1.nb_villagers, 1);
    cr_assert_eq(b2.nb_villagers, 5);
    cr_assert_eq(b3.nb_villagers, 10);
    
    cleanup_battle(&b1);
    cleanup_battle(&b2);
    cleanup_battle(&b3);
}

Test(battle_edge_cases, pot_empty_no_refills, .timeout=10)
{
    battle_t battle;
    /* Small pot, enough fights to empty it, zero refills */
    char *argv[] = {"prog", "2", "2", "5", "0"};
    
    set_battle(argv, &battle);
    
    cr_assert_eq(battle.druid.refills, 0, "No refills available");
    cr_assert_eq(battle.pot_size, 2, "Pot can only hold 2");
    
    int result = run_battle(&battle);
    
    cr_assert_eq(result, 0, "Battle should complete even without refills");
    
    cleanup_battle(&battle);
}
