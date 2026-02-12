// card_list.cpp
// Author: Dalton Monatrix
// Implementation of the classes defined in card_list.h

#include "card_list.h"

CardList::CardList() {
    
}

CardList::~CardList() {
    
}

CardList::Iterator::Iterator(Node* n, CardList* l) : current(n), list(l) {}

CardList::Iterator& CardList::Iterator::operator++(){
    if(current){
        current = list->getSuccessor(current);
    }
    return *this;
}

CardList::Iterator& CardList::Iterator::operator--(){
    if(current){
        current = list->getPredecessor(current);
    }
    return *this;
}

card& CardList::Iterator::operator*(){
    return current->data;
}

CardList::Iterator CardList::begin(){
    return Iterator(getSmallest(root), this);
}

CardList::Iterator CardList::end(){
    return Iterator(nullptr, this);
}

CardList::Iterator CardList::rbegin(){
    return Iterator(getLargest(root), this);
}

CardList::Iterator CardList::rend(){
    return Iterator(nullptr, this);
}

CardList::Node* CardList::getSmallest(Node* node){
    if(!node){
        return NULL;
    }
    while(node->left){
        node = node->left;
    }
    return node;
}

CardList::Node* CardList::getLargest(Node* node){
    if(!node){
        return NULL;
    }
    while(node->right){
        node = node->right;
    }
    return node;
}

CardList::Node* CardList::getSuccessor(Node* target){
    if(!target){
        return NULL;
    }
    if(target->right){
        return getSmallest(target->right);
    }

    Node* successor = nullptr;
    Node* parent = root;
    while(parent!=target){
        if(target->data < parent->data){
            successor = parent;
            parent = parent->left;
        }
        else{
            parent = parent->right;
        }
    }
    return successor;
}

CardList::Node* CardList::getPredecessor(Node* target){
    if(!target){
        return NULL;
    }
    if(target->left){
        return getLargest(target->left);
    }

    Node* predecessor = nullptr;
    Node* parent = root;
    while(parent!=target){
        if(target->data > parent->data){
            predecessor = parent;
            parent = parent->right;
        }
        else{
            parent = parent->left;
        }
    }
    return predecessor;
}

void CardList::remove(Card target){
    return removeHelper(root, target);
}

CardList::Node* CardList::removeHelper(Node* curr, Card target){
    if (curr == nullptr) return nullptr;

    if (target < curr->data) {
        curr->left = removeHelper(curr->left, target);
    } else if (target > curr->data) {
        curr->right = removeHelper(curr->right, target);
    } 
    else {
        if (curr->left == nullptr) {
            Node* temp = curr->right;
            delete curr;
            return temp;
        } else if (curr->right == nullptr) {
            Node* temp = curr->left;
            delete curr;
            return temp;
        }

        Node* temp = curr->right;
        while (temp->left != nullptr) temp = temp->left;

        curr->data = temp->data;

        curr->right = removeHelper(curr->right, temp->data);
    }
    return curr;
}

void playGame(CardList& p1, CardList& p2){
    
}