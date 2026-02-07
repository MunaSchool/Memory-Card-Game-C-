# Memory Card Game C++

This C++ console game lets two players test their memory by flipping cards on a 4x4 grid to find matching pairs. It uses object-oriented design with standard, bonus, and penalty cards. Players take turns, score points, and compete to finish with the highest score when all pairs are matched.

## Features

- Turn-based gameplay for 2 players
- 4x4 grid with 16 cards (standard pairs, bonus cards, penalty cards)
- Bonus cards: gain points or take another turn when you match them
- Penalty cards: lose points or skip your next turn depending on the match
- Bonus and penalty together cancel out (both removed, no score change)
- Clear console prompts for card coordinates and choices
- Winner or tie announced when the deck is empty

## How to run

Open the project in Code::Blocks or any C++ IDE, build it, and run the executable. Enter both players' names when asked, then take turns typing row and column (e.g. 1 1 for top-left) for two cards. For bonus or penalty pairs you may get options; type 1 or 2 and press Enter. Press Enter again when prompted to hide the cards and switch turns.

## What's included

Header files for the game: Card, StandardCard, BonusCard, PenaltyCard, Player, Deck, and Game. A single `main()` in Main.cpp runs the game. Standard C++ only, no extra libraries.
