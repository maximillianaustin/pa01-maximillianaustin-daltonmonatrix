// card.cpp
// Author: Maximillian Austin
// Implementation of the classes defined in card.h

#include "card.h"
#include <string>
#include <iostream> // Add this for ostream
using namespace std;
card::card(string cardStr) {
    string suits = "cdsh";
    suitVal = suits.find(cardStr.front());
    string rankPart = cardStr.substr(2); // Everything after the suit
    char rankChar = rankPart[0];

    if (rankChar == 'a') {
        val = 1;
    } else if (rankChar == 'j') {
        val = 11;
    } else if (rankChar == 'q') {
        val = 12;
    } else if (rankChar == 'k') {
        val = 13;
    } else if (rankChar == '1') { // Handles "10"
        val = 10;
    } else {
        // If it's 2-9, it's safe to convert to int
        val = stoi(rankPart);
    }
}

string card::toString() const {
    string suits = "cdsh";
    string ranks = "a234567891jqk";
    string rankStr;
    if (val == 10) { 
        rankStr = "10"; 
    } else { 
        rankStr = ranks[val-1]; 
    }
    return string(1, suits[suitVal]) + " " + rankStr;
}

bool card::operator<(const card& other) const {
    if (suitVal != other.suitVal) {
        return suitVal < other.suitVal;
    }
    return val < other.val;
}

bool card::operator>(const card& other) const {
    if (suitVal != other.suitVal) {
        return suitVal > other.suitVal;
    }
    return val > other.val;
}

bool card::operator==(const card& other) const {
    return (suitVal == other.suitVal) && (val == other.val);
}

ostream& operator<<(ostream& os, const card& c) {
    os << c.toString();
    return os;
}

int card::getSuitVal() const {
    return suitVal;
}
int card::getVal() const {
    return val;
}