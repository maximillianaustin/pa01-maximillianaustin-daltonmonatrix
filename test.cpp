#include <iostream>
#include "card.h"

using namespace std;

int main() {
    cout << "--- Testing Card Class ---" << endl;

    // Test 1: Constructor and toString
    card c1("d 10");
    card c2("h a");
    card c3("c 3");
    card c4("s k");

    cout << "Test 1 (Visual Check):" << endl;
    cout << "Expected: d 10 | Actual: " << c1 << endl;
    cout << "Expected: h a  | Actual: " << c2 << endl;
    cout << "Expected: c 3  | Actual: " << c3 << endl;
    cout << "Expected: s k  | Actual: " << c4 << endl;

    // Test 2: Comparison Operators (BST logic)
    cout << "\nTest 2 (Logic Check):" << endl;
    
    // Clubs (0) should be less than Diamonds (1)
    if (c3 < c1) {
        cout << "[PASS] Club 3 comes before Diamond 10" << endl;
    } else {
        cout << "[FAIL] Logic error in suit comparison" << endl;
    }

    // Heart Ace (Rank 1) vs Heart King (Rank 13)
    if (c2 < c4) {
        cout << "[PASS] Heart Ace comes before Spade King (Suit check)" << endl;
    }

    // Test 3: Equality
    card c1_copy("d 10");
   if (c1 == c1_copy) {
    cout << "[PASS] Equality operator works" << endl;
   } else {

        cout << "[FAIL] Equality operator failed" << endl;

        return 1;
    }
    cout << "\nAll tests completed." << endl;
    return 0;

}