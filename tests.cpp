#include <iostream>
#include <string>
#include <cassert>
#include "card_list.h" // Ensure this includes your Card struct/class definition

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
    card c1("h", "ace");
    assertTrue(emptyList.contains(c1) == false, "Empty tree contains returns false");
    
    // Test 2: Single Node Insertion & Retrieval
    CardList singleList;
    singleList.insert(c1);
    assertTrue(singleList.contains(c1) == true, "Single node insert and retrieve");
    
    card c2("s", "king");
    assertTrue(singleList.contains(c2) == false, "Single node check non-existent");

    // Test 3: Multiple Nodes Ordering
    CardList multiList;
    card c3("d", "10");
    card c4("c", "5");
    
    // Insert in specific order to test tree structure
    multiList.insert(c3); // Root
    multiList.insert(c1); // Smaller
    multiList.insert(c4); // Smallest
    multiList.insert(c2); // Larger
    
    assertTrue(multiList.contains(c3) && multiList.contains(c4), "Multiple nodes insertion check");

    // Test 4: Removal
    multiList.remove(c4); // Remove a leaf
    assertTrue(multiList.contains(c4) == false, "Remove leaf node");
    assertTrue(multiList.contains(c3) == true, "Root still exists after leaf removal");

    // Test 5: Edge Cases (Non-existent & Duplicates)
    card c5("h", "7");
    multiList.remove(c5); // Try to remove card that isn't there
    assertTrue(multiList.contains(c3), "Removing non-existent card does not break tree");

    // Assuming insert handles duplicates gracefully (either ignores or allows)
    // We just check it doesn't crash
    multiList.insert(c3); 
    assertTrue(multiList.contains(c3), "Duplicate insertion safety check");
}

// ==========================================
// 2. Iterator Tests
// ==========================================
void testIterator() {
    cout << "\n--- Testing Iterator ---\n";
    
    // Test 1: Empty Tree Iterator
    CardList empty;
    // Note: You need to define operator== and operator!= in your Iterator class for this to compile!
    // If you haven't yet, add: bool operator==(const Iterator& other) const { return current == other.current; }
    assertTrue(empty.begin() == empty.end(), "Empty tree begin() == end()");

    // Test 2: Single Node Iterator
    CardList single;
    card c1("h", "ace");
    single.insert(c1);
    
    auto it = single.begin();
    // Assuming your Iterator dereference returns a Card&
    assertTrue((*it).suit == "h" && (*it).rank == "ace", "Iterator points to single element");
    
    ++it;
    assertTrue(it == single.end(), "Iterator increments to end after single element");

    // Test 3: Multiple Nodes In-Order Traversal
    CardList tree;
    // Insert: 10, 5, 20 (Order depends on your Card operator< logic)
    // Let's assume suit order or rank order. 
    // Constructing a scenario where we know the sorted order:
    card small("c", "2");
    card medium("c", "5");
    card large("c", "9");
    
    tree.insert(medium);
    tree.insert(small);
    tree.insert(large);
    
    // Expected order: small -> medium -> large
    auto iter = tree.begin();
    bool orderCorrect = ((*iter).rank == "2");
    ++iter; 
    orderCorrect &= ((*iter).rank == "5");
    ++iter; 
    orderCorrect &= ((*iter).rank == "9");
    
    assertTrue(orderCorrect, "In-order traversal is correct");

    // Test 4: Iterator Comparison
    auto it1 = tree.begin();
    auto it2 = tree.begin();
    assertTrue(it1 == it2, "Iterator equality check");
    ++it1;
    assertTrue(it1 != it2, "Iterator inequality check");

    // Test 5: Decrementing Logic (rbegin)
    // Note: This requires rbegin() and operator-- to be implemented correctly
    /* Commented out if you haven't implemented rbegin/operator-- yet.
       If you have, uncomment this!
    */
    /*
    auto rit = tree.rbegin(); 
    // Should start at largest ("c", "9")
    assertTrue((*rit).rank == "9", "Reverse iterator starts at largest");
    --rit; // Should move to "c", "5"
    assertTrue((*rit).rank == "5", "Reverse iterator decrements correctly");
    */
}

// ==========================================
// 3. PlayGame Logic Tests
// ==========================================
// We need to declare playGame here if it's not in a header
void playGame(CardList& alice, CardList& bob); 

void testGameLogic() {
    cout << "\n--- Testing Game Logic ---\n";

    // Test 1: Both players with common cards
    CardList aliceHand;
    CardList bobHand;
    
    card common("h", "ace");
    card aliceUnique("s", "2");
    card bobUnique("d", "9");
    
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