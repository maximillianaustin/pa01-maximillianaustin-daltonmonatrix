// card_list.h
// Author: Your name
// All class declarations related to defining a BST that represents a player's hand

//ok dalton this is just like a binary tree but instead of storing ints we are storing cards. You can use the card class 
//as the data type for the nodes in the tree. You will need to implement the standard BST operations (insert, find, delete) 
//based on the card's suit and rank. The BST will help us efficiently manage the player's hand of cards, allowing for quick 
//lookups and insertions as the game progresses. 
//Make sure to include appropriate member variables and methods in your card_list class to support these operations.
// Good news is there are comparison operators defined in card.h that you can use to compare cards!
// ALSO ITERATOR:  No idea how to implement this but it will prob involve a
/*
constructor
++ operator
* operator
== operator
begin()
end()
U got this dalton

*/
#ifndef CARD_LIST_H
#define CARD_LIST_H


#include <vector>
#include "card.h"   // assuming Card is defined elsewhere

class CardList {
private:

    // Node structure for BST
    struct Node {
        card data;
        Node* left;
        Node* right;

        Node(const card& c)
            : data(c), left(nullptr), right(nullptr) {}
    };

    Node* root;

    // Private helper functions (recursive versions usually live here)

    Node* getSmallest(Node* node);
    Node* getLargest(Node* node);

    Node* removeHelper(Node* curr, card target);

public:

    // Constructor / destructor
    CardList();
    ~CardList();

    // Public BST operations

    class Iterator {
    public:
        Iterator(Node* n, CardList* l);
        card& operator*();         
        Iterator& operator++();
        Iterator& operator--();
        bool operator!=(const Iterator& other) const;
        bool operator==(const Iterator& other) const;
    private:
        Node* current;
        CardList* list;
    };

    Iterator begin();
    Iterator end();
    Iterator rbegin();
    Iterator rend();
    
    // Internal helper for the iterator
    Node* getSuccessor(Node* target);
    Node* getPredecessor(Node* target);

    void remove(card target);
    void insert(card c);
    bool contains(card c) const;
    Iterator find(card c);
};


#endif


