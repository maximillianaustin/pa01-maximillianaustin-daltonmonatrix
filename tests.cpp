#include <iostream>
#include <string>
#include <cassert>
#include "card_list.h" // Ensure this includes your Card class definition

using namespace std;

// --- Helper for Printing Test Results ---
void assertTrue(bool condition, string testName) {
    if (condition) {
        cout << "[PASS] " << testName << endl;
    } else {
        cout << "[FAIL] " << testName << endl;
    }
}

// ==========================================
// 1. BST Public Method Tests
// ==========================================
void testBSTPublicMethods() {
    cout << "\n--- Testing BST Public Methods ---\n";

    // Test 1: Empty Tree Checks
    CardList emptyList;
    card c1("h a"); // Hearts Ace
    assertTrue(emptyList.contains(c1) == false, "Empty tree contains returns false");
    
    // Test 2: Single Node Insertion & Retrieval
    CardList singleList;
    singleList.insert(c1);
    assertTrue(singleList.contains(c1) == true, "Single node insert and retrieve");
    
    card c2("s k"); // Spades King
    assertTrue(singleList.contains(c2) == false, "Single node check non-existent");

    // Test 3: Multiple Nodes Ordering
    CardList multiList;
    // Suits order in your code: c, d, s, h
    card c_root("d 10"); // Diamonds 10
    card c_small("c 5"); // Clubs 5 (Smallest suit)
    card c_large("s k"); // Spades King (Larger suit)
    
    // Insert: Root, then a smaller suit, then a larger suit
    multiList.insert(c_root); 
    multiList.insert(c_small); 
    multiList.insert(c_large); 
    
    assertTrue(multiList.contains(c_root) && multiList.contains(c_small), "Multiple nodes insertion check");

    // Test 4: Removal
    multiList.remove(c_small); // Remove a leaf
    assertTrue(multiList.contains(c_small) == false, "Remove leaf node");
    assertTrue(multiList.contains(c_root) == true, "Root still exists after leaf removal");

    // Test 5: Edge Cases (Non-existent & Duplicates)
    card c_fake("h 7");
    multiList.remove(c_fake); // Try to remove card that isn't there
    assertTrue(multiList.contains(c_root), "Removing non-existent card does not break tree");

    // Duplicate insertion check (assuming your insert allows silent failure or ignores duplicates)
    multiList.insert(c_root); 
    assertTrue(multiList.contains(c_root), "Duplicate insertion safety check");
}

// ==========================================
// 2. Iterator Tests
// ==========================================
void testIterator() {
    cout << "\n--- Testing Iterator ---\n";
    
    // Test 1: Empty Tree Iterator
    CardList empty;
    // Note: Ensure your Iterator class has operator==
    assertTrue(empty.begin() == empty.end(), "Empty tree begin() == end()");

    // Test 2: Single Node Iterator
    CardList single;
    card c1("h a");
    single.insert(c1);
    
    auto it = single.begin();
    // Use operator== to check if the card is correct
    assertTrue(*it == c1, "Iterator points to single element");
    
    ++it;
    assertTrue(it == single.end(), "Iterator increments to end after single element");

    // Test 3: Multiple Nodes In-Order Traversal
    CardList tree;
    // Insert cards with same suit to test Value ordering
    // OR different suits to test Suit ordering
    // Suits: c (0), d (1), s (2), h (3)
    card small("c 2");   // Suit 0
    card medium("d 5");  // Suit 1
    card large("h 9");   // Suit 3
    
    tree.insert(medium);
    tree.insert(small);
    tree.insert(large);
    
    // Expected order based on card::operator<: small ("c 2") -> medium ("d 5") -> large ("h 9")
    auto iter = tree.begin();
    
    // Step 1
    bool orderCorrect = (*iter == small); 
    if (!orderCorrect) cout << "Expected c 2, got " << *iter << endl;
    
    // Step 2
    ++iter; 
    if (iter != tree.end()) {
        orderCorrect &= (*iter == medium);
        if (!(*iter == medium)) cout << "Expected d 5, got " << *iter << endl;
    } else {
        orderCorrect = false;
    }

    // Step 3
    ++iter; 
    if (iter != tree.end()) {
        orderCorrect &= (*iter == large);
        if (!(*iter == large)) cout << "Expected h 9, got " << *iter << endl;
    } else {
        orderCorrect = false;
    }
    
    assertTrue(orderCorrect, "In-order traversal is correct");

    // Test 4: Iterator Comparison
    auto it1 = tree.begin();
    auto it2 = tree.begin();
    assertTrue(it1 == it2, "Iterator equality check");
    ++it1;
    assertTrue(it1 != it2, "Iterator inequality check");

    // Test 5: Decrementing Logic (rbegin)
    // Uncomment this block if you implemented rbegin() and operator--
    /*
    auto rit = tree.rbegin(); 
    assertTrue(*rit == large, "Reverse iterator starts at largest");
    --rit; 
    assertTrue(*rit == medium, "Reverse iterator decrements correctly");
    */
}

// ==========================================
// 3. PlayGame Logic Tests
// ==========================================
// Forward declaration of playGame so we can test it
void playGame(CardList& alice, CardList& bob); 

void testGameLogic() {
    cout << "\n--- Testing Game Logic ---\n";

    // Test 1: Both players with common cards
    CardList aliceHand;
    CardList bobHand;
    
    card common("h a");
    card aliceUnique("s 2");
    card bobUnique("d 9");
    
    aliceHand.insert(common);
    aliceHand.insert(aliceUnique);
    
    bobHand.insert(common);
    bobHand.insert(bobUnique);
    
    // Run the game logic
    playGame(aliceHand, bobHand);
    
    // Verify common card is gone
    bool matchRemoved = !aliceHand.contains(common) && !bobHand.contains(common);
    assertTrue(matchRemoved, "Common card removed from both hands");
    
    // Verify unique cards remain
    assertTrue(aliceHand.contains(aliceUnique) && bobHand.contains(bobUnique), "Unique cards remain");

    // Test 2: One empty hand (Early Exit)
    CardList emptyHand;
    CardList fullHand;
    fullHand.insert(aliceUnique);
    
    playGame(emptyHand, fullHand);
    // Just verify it didn't crash and state is preserved
    assertTrue(fullHand.contains(aliceUnique), "Game handles empty hand safely");

    // Test 3: No common cards (Loop Termination)
    CardList p1;
    CardList p2;
    p1.insert(aliceUnique);
    p2.insert(bobUnique);
    
    playGame(p1, p2);
    
    assertTrue(p1.contains(aliceUnique) && p2.contains(bobUnique), "No cards removed when no matches exist");
}

int main() {
    testBSTPublicMethods();
    testIterator();
    testGameLogic();
    
    cout << "\nAll tests completed. Run with: valgrind --leak-check=full ./tests\n";
    return 0;
}