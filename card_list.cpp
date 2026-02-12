// card_list.cpp
// Author: Dalton Monatrix
// Implementation of the classes defined in card_list.h

#include "card_list.h"
#include <iostream>

CardList::Iterator::Iterator(Node* n, CardList* l) : current(n), list(l) {}
CardList::CardList() : root(nullptr) {}


CardList::~CardList() {
    // Implement a destructor to free all nodes
    // You can use a post-order traversal to delete nodes
    while (root != nullptr) {
        remove(root->data);
    }
}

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

bool CardList::Iterator::operator==(const Iterator& other) const{
    return this->current == other.current;
}

bool CardList::Iterator::operator!=(const Iterator& other) const{
    return !(*this == other);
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

void CardList::remove(card target){
    root = removeHelper(root, target);
}

CardList::Node* CardList::removeHelper(Node* curr, card target){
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

void CardList::insert(card c) {
    Node* newNode = new Node(c);
    if (root == nullptr) {
        root = newNode;
        return;
    }

    Node* curr = root;
    Node* parent = nullptr;

    while (curr != nullptr) {
        parent = curr;
        if (c < curr->data) {
            curr = curr->left;
        } else if (c > curr->data) {
            curr = curr->right;
        } else {
            // Duplicate card found. 
            // Depending on game rules, you might ignore or handle this.
            delete newNode; 
            return;
        }
    }

    // Attach the new node to the parent we found
    if (c < parent->data) {
        parent->left = newNode;
    } else {
        parent->right = newNode;
    }
}

bool CardList::contains(card c) const {
    Node* curr = root;
    while (curr != nullptr) {
        if (c == curr->data) return true;
        if (c < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return false;
}

CardList::Iterator CardList::find(card c) {
    Node* curr = root;
    while (curr != nullptr) {
        if (c == curr->data) {
            // Return an iterator pointing to this node
            return Iterator(curr, this);
        }
        if (c < curr->data) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    // Not found? Return the end iterator
    return end(); 
}

void playGame(CardList& set1, CardList& set2){
  bool matchfound = true;
  bool s1turn = true;
  while (matchfound) {
    matchfound = false;
    if (s1turn) {
      for (auto it = set1.begin(); it != set1.end(); ++it) {
        auto foundIt = set2.find(*it);
        if (foundIt != set2.end()) {
          std::cout << "Alice picked matching card " << *it << std::endl;
          set1.remove(*it);
          set2.remove(*foundIt);
          matchfound = true;
          break;
        }
      }
    } else {
      for (auto it = set2.rbegin(); it != set2.rend(); --it) {
        auto foundIt = set1.find(*it);
        if (foundIt != set1.end()) {
          std::cout << "Bob picked matching card " << *it << std::endl;
          card match = *it;
          set2.remove(match);
          set1.remove(match);
          matchfound = true;
          break;
        }
      }
    } 
    s1turn = !s1turn;
  }
  

  std::cout << "\nAlice's cards:" << std::endl;
  for (const auto& c : set1) {
    std::cout << c << std::endl;
  }

  std::cout << "\nBob's cards:" << std::endl; 
  for (const auto& c : set2) {
    std::cout << c << std::endl;
  }
}


/*

int main(int argv, char** argc){
  if(argv < 3){
    cout << "Please provide 2 file names" << endl;
    return 1;
  }
  
  ifstream cardFile1 (argc[1]);
  ifstream cardFile2 (argc[2]);
  string line;

  if (cardFile1.fail() || cardFile2.fail() ){
    cout << "Could not open file " << argc[2];
    return 1;
  }

  //Read each file
  set<card> set1;
  set<card> set2;
  while (getline (cardFile1, line) && (line.length() > 0)){
    card newCard(line);
    set1.insert(newCard);
  }
  cardFile1.close();


  while (getline (cardFile2, line) && (line.length() > 0)){
    card newCard(line);
    set2.insert(newCard);
  }
  cardFile2.close();
  
  bool matchfound = true;
  bool s1turn = true;
  while (matchfound) {
    matchfound = false;
    if (s1turn) {
      for (auto it = set1.begin(); it != set1.end(); it++) {
        auto foundIt = set2.find(*it);
        if (foundIt != set2.end()) {
          cout << "Alice picked matching card " << *it << endl;
          set1.erase(it);
          set2.erase(foundIt);
          matchfound = true;
          break;
        }
      }
    } else {
      for (auto it = set2.rbegin(); it != set2.rend(); ++it) {
        auto foundIt = set1.find(*it);
        if (foundIt != set1.end()) {
          cout << "Bob picked matching card " << *it << endl;
          card match = *it;
          set2.erase(match);
          set1.erase(match);
          matchfound = true;
          break;
        }
      }
    } 
    s1turn = !s1turn;
  }
  

  cout << "\nAlice's cards:" << endl;
  for (const auto& c : set1) {
    cout << c << endl;
  }

  cout << "\nBob's cards:" << endl; 
  for (const auto& c : set2) {
    cout << c << endl;
  }

  return 0;





*/