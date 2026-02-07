#include <cmath>
#include <cstdlib>
#include "BonusCard.h"
#include "PenaltyCard.h"
#include "StandardCard.h"
#include "Player.h"


#ifndef DECK_H
#define DECK_H


#include "Card.h"



class Deck {
protected:
    Card** cards;
    int size;
    Player* currentPlayer;
    bool takeAnotherTurn = false;
    bool skipNextTurn = false;
        Card* flippedCards[2] = {nullptr, nullptr};




public:

Deck() {
    size = 16; // law a 4x4 grid
    cards= new Card*[size];
    for (int i = 0; i < size; i++) {
        cards[i] = new Card((i % (size / 2)) + 1); // ha npair el cards
    }

}

Deck(int size) {
    this->size = size;
    cards = new Card*[size];
    for (int i = 0; i < size; i++) {
        if (i < 2) {
            cards[i] = new BonusCard();
        } else if (i < 4) {
            cards[i] = new PenaltyCard();
        } else {
            // 12 standard card slots -> 6 pairs (values 1-6)
            int numStandard = size - 4;
            cards[i] = new StandardCard(((i - 4) % (numStandard / 2)) + 1);
        }
    }
    shuffle();
}



~Deck() {
        for (int i = 0; i < size; i++) {
            delete cards[i];
        }
        delete[] cards;
    }


void shuffle() {
    for (int i = 0; i < size; i++) {
        int randIndex = rand() % size;

        Card* temp = cards[i];
        cards[i] = cards[randIndex];
        cards[randIndex] = temp;
    }
}


void play(int x, int y) {
    x = x - 1;
    y = y - 1;

    int grid = (int)sqrt(size);

    if (x<0 || y<0 || x >=grid || y >=grid)
    {
        cout << "err. insert the right rows and colums" << endl;
        return;
    }
    int v = x * grid+y;


    if (v >= size) {
        cout << "err. insert the right rows and colums" << endl;
        return;
    }

    //////////////////////////////////////

    if (v >= size || cards[v]->isMatched()) {
        cout << "Error: Invalid selection. Card is already matched." << endl;
        return;
    }

    //////////////////////////////

    cards[v]->reveal();


    for (int i = 0; i < size; i++) {
        cards[i]->display();
        if ((i + 1) % grid == 0) {
            cout << endl;
        }
    }
}



void displayGrid() {
    int grid = (int)sqrt(size);
    for (int i = 0; i < size; i++) {
        cards[i]->display();
        if ((i + 1) % grid == 0) {
            cout <<endl;
        }
    }
}

int getSize(){

    return size;
}
void setSize(int size){
    this-> size = size;
}

// a Getter le specific card

Card* getCard(int index) {
    return cards[index];
}



 void setCurrentPlayer(Player* player) {
        currentPlayer = player;
    }
void setFlippedCards(int x1 , int y1 , int x2 , int y2){
            int grid = (int)sqrt(size);
            // Convert 1-based row/col to 0-based index
    flippedCards[0] = cards[(x1 - 1) * grid + (y1 - 1)];
    flippedCards[1] = cards[(x2 - 1) * grid + (y2 - 1)];
    }

void setFlippedCards(int index, int cardIndex) {
    if (index >= 0 && index < 2) {
        flippedCards[index] = cards[cardIndex];
    }
}

Card* getFlippedCards(int index) {
    return flippedCards[index];
}


bool checkFlippedCards() {
    ///////////
    int flippedCount = 0;

    for (int i = 0; i < size; i++) {
        if (cards[i]->getFaceUp() && !cards[i]->isMatched()) {
            if (flippedCount < 2) {
                flippedCards[flippedCount] = cards[i];
                flippedCount++;
            } else {
                cout << "Error: More than two cards are flipped!" << endl;
                return false;
            }
        }
    }

    if (flippedCount < 2) {
        cout << "Error: Less than two cards are flipped!" << endl;
        return false;
    }
    ////////////

    Card* card1 = flippedCards[0];
    Card* card2 = flippedCards[1];

    if((card1->getNumber() == BonusCard().getNumber() && card2->getNumber() == PenaltyCard().getNumber() )|| (card1->getNumber() == PenaltyCard().getNumber() && card2->getNumber() == BonusCard().getNumber() ) ){
        // if player picks a pen and bonus card

        cout << "You revealed one penalty card and one bonus card! No change in your points." << endl;

        card1->setMatched(true);
        card2->setMatched(true);
        takeAnotherTurn = false;
        return false;
    }

    if (card1->getNumber() == BonusCard().getNumber() || card2->getNumber() == BonusCard().getNumber()) {

        if (card1->getNumber() == BonusCard().getNumber() && card2->getNumber() == BonusCard().getNumber()) {
            // Both are Bonus Cards
            cout << "You revealed two Bonus Cards! Choose an option:\n";
            cout << "1. Gain 2 points.\n";
            cout << "2. Gain 1 point and take another turn.\n";
            int choice;
            cin >> choice;
            if (choice == 1) {
                currentPlayer->addScore(2);
                takeAnotherTurn = false;

            } else {
                currentPlayer->addScore(1);
                takeAnotherTurn = true;
            }
            card1->setMatched(true);
            card2->setMatched(true);
            return true;
        }

        else if (card1->getNumber() == BonusCard().getNumber()){
        //card 1 is bonus card
        cout << "You revealed one Bonus Card! Gained +1 point.\n";

         currentPlayer->addScore(1);
            card1->setMatched(true);
            card2->hide();
            takeAnotherTurn = false;
            return false;
        }


        else {
            // card 2 Bonus Card
            cout << "You revealed one Bonus Card! Gained +1 point.\n";
            currentPlayer->addScore(1);
            card2->setMatched(true);
            card1->hide();
            takeAnotherTurn = false;
            return false;

        }
      /*   card1->setMatched(true);
            card2->setMatched(true);
            return true;*/

    }

    if (card1->getNumber() == PenaltyCard().getNumber() || card2->getNumber() == PenaltyCard().getNumber()) {
        if (card1->getNumber() == PenaltyCard().getNumber() && card2->getNumber() == PenaltyCard().getNumber()) {
            // Both are Penalty Cards
            cout << "You revealed two Penalty Cards! Choose an option:\n";
            cout << "1. Lose 2 points.\n";
            cout << "2. Lose 1 point and skip your next turn.\n";
            int choice;
            cin >> choice;
            if (choice == 1) {
                currentPlayer->addScore(-2);
                takeAnotherTurn = false;

            } else {
                currentPlayer->addScore(-1);
                skipNextTurn = true;
                takeAnotherTurn = false;

            }
             card1->setMatched(true);
            card2->setMatched(true);
            return true;
        } else if(card1->getNumber() == PenaltyCard().getNumber()) {
            // card 1 is Pen card
            cout << "You revealed one Penalty Card! Lost 1 point.\n";
            currentPlayer->addScore(-1);
            card1->setMatched(true);
            card2->hide();
            takeAnotherTurn = false;
            return false;

        }
        else  {
            // Card 2 is Pen Card
            cout << "You revealed one Penalty Card! Lost 1 point.\n";
            currentPlayer->addScore(-1);
            card2->setMatched(true);
            card1->hide();
            takeAnotherTurn = false;
            return false;

        }
        card1->setMatched(true);
        card2->setMatched(true);
        return true;
    }

    if (card1->getNumber() == card2->getNumber()) {
        // Standard card match logic
        cout << "Match found!" << endl;
        card1->setMatched(true);
        card2->setMatched(true);
        currentPlayer->addScore(1);
        takeAnotherTurn = true;

        return true;
    } else {
        // No match
        cout << "No match. Cards will be flipped back." << endl;
        card1->hide();
        card2->hide();
        takeAnotherTurn = false;
        return false;
    }
}


bool getTakeAnotherTurn() {
    return takeAnotherTurn;
}

bool getSkipNextTurn() {
    return skipNextTurn;
}

void clearSkipNextTurn() {
    skipNextTurn = false;
}




};

#endif

