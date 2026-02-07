# Memory Match Card Game – Implementation Documentation

## Overview
This document describes how the core gameplay, classes, and special card behaviors are implemented for the Memory Match Card Game. Two players take alternating turns revealing cards from a 4×4 grid. The game uses a deck of 16 cards: 2 Bonus cards (number 7), 2 Penalty cards (number 8), and 12 Standard cards (6 pairs, numbers 1–6).

---

## How Each Functionality Was Implemented

### Player Turns and Card Flipping
- **Game** keeps a flag `currentPlayer1` to track whose turn it is; it toggles after each turn (unless the player gets another turn or their turn is skipped).
- Each turn, the current player is set in the **Deck** via `setCurrentPlayer()`. The game prompts for two coordinates (row, column) for the first and second card. Input is validated for range (1–grid size) and that the card is not already matched.
- **Deck::play(x, y)** converts 1-based coordinates to a linear index, checks bounds and matched state, then calls **Card::reveal()** on the selected card and redisplays the grid so both cards are visible.

### Scoring Rules for Standard Cards
- In **Deck::checkFlippedCards()**, when both revealed cards are standard and their numbers are equal: the current player gains 1 point via **Player::addScore(1)**, both cards are marked matched with **Card::setMatched(true)**, and `takeAnotherTurn` is set true so the same player goes again.
- When they do not match, **Card::hide()** is called on both cards, `takeAnotherTurn` is false, and the game switches to the other player after “Press Enter to hide the cards and continue…”.

### Handling Special Cards
- **BonusCard** and **PenaltyCard** are represented by numbers 7 and 8 (defined in their constructors). **Deck::checkFlippedCards()** identifies card types by comparing **getNumber()** to these values (using temporary BonusCard()/PenaltyCard() only to get the constant).
- **Bonus + Standard:** One bonus and one standard → player **addScore(1)**, bonus is **setMatched(true)**, standard is **hide()** (kept in grid, hidden). Turn ends.
- **Two Bonus:** Player chooses: (1) **addScore(2)** and turn ends, or (2) **addScore(1)** and **takeAnotherTurn = true**. Both cards are set matched and removed.
- **Penalty + Standard:** One penalty and one standard → player **addScore(-1)**, penalty is set matched, standard is hidden. Turn ends.
- **Two Penalty:** Player chooses: (1) **addScore(-2)** and turn ends, or (2) **addScore(-1)** and **skipNextTurn = true**. Both cards are set matched.
- **Bonus + Penalty:** No score change; both cards are set matched and removed. Turn ends.

### Game End and Winner
- **Game::isGameEnd()** counts how many cards are not matched. If that count is 0 or 1 (all pairs matched or one odd card), the game ends.
- When the game ends, **Game::declareWinner()** prints both players’ names and scores, then announces the winner or a tie based on **Player::getScore()**.

### Skip Next Turn
- When the player chooses “Lose 1 point and skip your next turn” for two penalty cards, **Deck** sets **skipNextTurn = true**.
- At the start of each **Game** loop iteration, the game checks **Deck::getSkipNextTurn()**. If true, it prints that the current player’s turn is skipped, calls **Deck::clearSkipNextTurn()**, toggles **currentPlayer1**, increments the round, and **continue**s so the skipped player does not get to play.

### “Press Enter to Hide the Cards”
- After the inner turn loop (when the current player is done and not getting another turn), the game prints: “Press Enter to hide the cards and continue…”.
- **cin.ignore(10000, '\n')** clears any leftover input (e.g. after coordinate or choice input), then **cin.get()** waits for the user to press Enter before switching to the next player.

---

## Class Implementations

### Card and Subclasses
- **Card** holds `number`, `faceUp`, and `matched`. It provides **display()** (shows number if face-up and not matched, blank if matched, `*` if face-down), **reveal()**, **hide()**, **setMatched()**, and **getNumber()**.
- **StandardCard**, **BonusCard**, and **PenaltyCard** extend **Card** and set the appropriate number (e.g. BonusCard(7), PenaltyCard(8)).

### Player
- **Player** stores `name` and `score`, with **setName**, **getName**, **setScore**, **getScore**, and **addScore(int delta)** so the deck can increase or decrease score in one call (e.g. **addScore(1)**, **addScore(-2)**).

### Deck
- **Deck** allocates a 1D array of **Card*** and treats it as a grid using **grid = sqrt(size)**. It handles **shuffle()**, **play(x,y)** (reveal one card and redraw), **displayGrid()** (all cards in grid layout), **setFlippedCards()** (by coordinates or index), and **checkFlippedCards()** (applies all scoring and special-card rules, sets **takeAnotherTurn** and **skipNextTurn**). Matched cards are “removed” by **setMatched(true)** so **display()** shows a blank.

### Game
- **Game** constructs a **Deck(16)** (so Bonus and Penalty cards are included), two **Player**s, and runs **initializeGame()**: shuffle, show grid, then a loop that checks skip next turn, runs the current player’s turn (prompt two cards, **play** and **checkFlippedCards**), shows “Press Enter to hide the cards”, switches players, and checks **isGameEnd()** / **declareWinner()**.

---

## Special Card Behaviors and Effect on Gameplay

| Situation | Effect |
|-----------|--------|
| Two matching standard cards | +1 point, another turn, both cards removed. |
| Two non-matching standard cards | No score change, both hidden, turn ends. |
| One Bonus, one Standard | +1 point, bonus removed, standard hidden; turn ends. |
| Two Bonus | Choice: +2 points (turn ends) or +1 point and another turn; both removed. |
| One Penalty, one Standard | −1 point, penalty removed, standard hidden; turn ends. |
| Two Penalty | Choice: −2 points (turn ends) or −1 point and skip next turn; both removed. |
| One Bonus, one Penalty | No score change; both removed; turn ends. |

---

## Memory Management
- **Deck** allocates **Card*** array with **new Card*[size]** and each **cards[i]** with **new StandardCard/BonusCard/PenaltyCard(...)**. The **Deck** destructor deletes each **cards[i]** then **delete[] cards** to avoid leaks.

---

## Deliverables Checklist
- Header files for Card, StandardCard, BonusCard, PenaltyCard, Player, Deck, Game.
- Single **main()** in **Main.cpp** that reads player names, creates **Game**, and calls **initializeGame()**.
- This documentation describing implementation and special card behaviors.
