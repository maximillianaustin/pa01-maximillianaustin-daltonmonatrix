// card.h
// Author: Maximillian Austin
// All class declarations related to defining a single card go here

#ifndef CARD_H
#define CARD_H
#include <iostream>
#include <string>
class card{
public:
    // Add member variables and methods as needed
    card(std::string cardStr);
    std::string toString() const;

    // Operators
    bool operator<(const card& other) const;
    bool operator==(const card& other) const;
    bool operator>(const card& other) const;  
    friend std::ostream& operator<<(std::ostream& os, const card& c);  
    int getSuitVal() const;
    int getVal() const;
private:
    int suitVal;
    // 
    int val;

};
#endif
