// This file should implement the game using a custom implementation of a BST (based on your earlier BST implementation)
#include <iostream>
#include <fstream>
#include <string>
#include "card.h"
#include "card_list.h"
//Do not include set in this file

using namespace std;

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
  while (getline (cardFile1, line) && (line.length() > 0)){

  }
  cardFile1.close();


  while (getline (cardFile2, line) && (line.length() > 0)){

  }
  cardFile2.close();
  
  
  return 0;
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