#!/usr/bin/env python3
"""
Complete Test Suite Runner for Panoramix
Runs both unit tests (C) and functional tests (Python)
"""

import subprocess
import sys
from pathlib import Path


def run_command(cmd, description):
    """Run a command and print results"""
    print(f"\n{'='*80}")
    print(f"► {description}")
    print(f"{'='*80}\n")
    
    try:
        result = subprocess.run(cmd, shell=True, cwd=Path(__file__).parent.parent)
        return result.returncode == 0
    except Exception as e:
        print(f"❌ Error: {e}")
        return False


def main():
    """Main test runner"""
    
    print("""
╔════════════════════════════════════════════════════════════════════════════╗
║                   PANORAMIX - COMPLETE TEST SUITE                          ║
║                  Unit Tests + Functional Tests                             ║
╚════════════════════════════════════════════════════════════════════════════╝
    """)
    
    results = {}
    
    # Test 1: Compile the project
    print("\n[1/3] Compiling the project...")
    results['compile'] = run_command(
        "make clean && make",
        "Compiling Panoramix"
    )
    
    if not results['compile']:
        print("\n❌ Compilation failed!")
        return 1
    
    # Test 2: Run unit tests
    print("\n[2/3] Running unit tests...")
    # Don't use 'make tests_run' since it calls fclean which removes panoramix
    # Instead, compile tests manually and run gcovr
    unit_test_cmd = """
        rm -f src/*.o tests/*.o src/*.gcda src/*.gcno
        gcc -o unit_tests src/battle.c src/utils.c tests/test_utils.c tests/test_battle.c tests/test_main.c -pthread -I./include -Wextra -Wall -Wshadow --coverage -lcriterion
        ./unit_tests
        gcovr --exclude tests
    """
    results['unit_tests'] = run_command(unit_test_cmd, "Unit Tests (C) - Criterion")
    
    # Test 3: Run functional tests
    print("\n[3/3] Running functional tests...")
    results['functional_tests'] = run_command(
        "python3 tests/run_functional_tests.py",
        "Functional Tests (Python) - Output Validation"
    )
    
    # Print final summary
    print(f"\n{'='*80}")
    print("FINAL SUMMARY")
    print(f"{'='*80}\n")
    
    print(f"Compilation:        {'✅ PASS' if results['compile'] else '❌ FAIL'}")
    print(f"Unit Tests:         {'✅ PASS' if results['unit_tests'] else '❌ FAIL'}")
    print(f"Functional Tests:   {'✅ PASS' if results['functional_tests'] else '❌ FAIL'}")
    
    print(f"\n{'='*80}\n")
    
    if all(results.values()):
        print("🎉 ALL TESTS PASSED!\n")
        return 0
    else:
        print("⚠️  SOME TESTS FAILED\n")
        return 1


if __name__ == "__main__":
    sys.exit(main())
