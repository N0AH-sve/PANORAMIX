#!/usr/bin/env python3
"""
Functional Test Runner for Panoramix
Executes comprehensive functional tests with various configurations
"""

import sys
import os
import subprocess
from pathlib import Path

# Add tests directory to path
tests_dir = Path(__file__).parent
sys.path.insert(0, str(tests_dir))

from functional_tests import PanoramixTester, TestResult


def run_tests():
    """Run comprehensive functional tests"""
    
    print("""
╔════════════════════════════════════════════════════════════════════════════╗
║           PANORAMIX FUNCTIONAL TESTS - OUTPUT VALIDATION                   ║
╚════════════════════════════════════════════════════════════════════════════╝
    """)
    
    # Test configurations
    test_cases = [
        {
            "name": "Minimal Configuration",
            "nb_villagers": 1,
            "pot_size": 5,
            "nb_fights": 1,
            "nb_refills": 1,
        },
        {
            "name": "Small Battle",
            "nb_villagers": 2,
            "pot_size": 5,
            "nb_fights": 3,
            "nb_refills": 1,
        },
        {
            "name": "Medium Battle (From Request)",
            "nb_villagers": 3,
            "pot_size": 5,
            "nb_fights": 3,
            "nb_refills": 1,
        },
        {
            "name": "Larger Battle",
            "nb_villagers": 5,
            "pot_size": 10,
            "nb_fights": 5,
            "nb_refills": 2,
        },
        {
            "name": "Zero Refills",
            "nb_villagers": 2,
            "pot_size": 10,
            "nb_fights": 5,
            "nb_refills": 0,
        },
        {
            "name": "Many Fights",
            "nb_villagers": 3,
            "pot_size": 20,
            "nb_fights": 10,
            "nb_refills": 3,
        },
    ]
    
    tester = PanoramixTester()
    overall_results = {
        "passed": 0,
        "failed": 0,
        "warnings": 0,
    }
    
    for i, test_case in enumerate(test_cases, 1):
        print(f"\n[{i}/{len(test_cases)}] {test_case['name']}")
        print(f"      Config: {test_case['nb_villagers']} villagers, "
              f"{test_case['pot_size']} pot, "
              f"{test_case['nb_fights']} fights, "
              f"{test_case['nb_refills']} refills")
        print("      " + "─" * 72)
        
        # Reset results for new test
        tester.results = []
        
        # Run tests
        if not tester.run_full_test(
            test_case['nb_villagers'],
            test_case['pot_size'],
            test_case['nb_fights'],
            test_case['nb_refills']
        ):
            print("      Failed to run test case")
            continue
        
        # Count results
        pass_count = sum(1 for r in tester.results if r.status == TestResult.PASS)
        fail_count = sum(1 for r in tester.results if r.status == TestResult.FAIL)
        warn_count = sum(1 for r in tester.results if r.status == TestResult.WARN)
        
        overall_results["passed"] += pass_count
        overall_results["failed"] += fail_count
        overall_results["warnings"] += warn_count
        
        # Print compact result
        status = "" if fail_count == 0 else ""
        print(f"      {status} Results: {pass_count} passed, {fail_count} failed, {warn_count} warnings")
        
        # Print details of failures
        if fail_count > 0:
            print("      Failed tests:")
            for result in tester.results:
                if result.status == TestResult.FAIL:
                    print(f"        • {result.name}: {result.message}")
    
    # Print summary
    print(f"\n╔════════════════════════════════════════════════════════════════════════════╗")
    print(f"║                         OVERALL SUMMARY                                    ║")
    print(f"╚════════════════════════════════════════════════════════════════════════════╝")
    
    total_tests = overall_results["passed"] + overall_results["failed"] + overall_results["warnings"]
    pass_rate = (overall_results["passed"] / total_tests * 100) if total_tests > 0 else 0
    
    print(f"""
  Total Tests Run:        {len(test_cases)}
  Total Assertions:       {total_tests}
  Passed:                 {overall_results['passed']}
  Failed:                 {overall_results['failed']}
  Warnings:               {overall_results['warnings']}
  
  Pass Rate:              {pass_rate:.1f}%
""")
    
    if overall_results['failed'] == 0:
        print("ALL TESTS PASSED!")
        return 0
    else:
        print("SOME TESTS FAILED")
        return 84


if __name__ == "__main__":
    sys.exit(run_tests())
