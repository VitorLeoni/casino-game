# Casino Number Guessing Game

A small console game written in C++. You start with $100, bet on a number from 1 to 10, and try to beat the house.

## How to play

1. Enter your name.
2. Place a bet, anywhere from $0.01 up to your current balance.
3. Guess a number from 1 to 10.
4. If your guess matches the winning number, you win **9× your bet**. Otherwise you lose the bet.
5. After each round, choose whether to keep playing.

When your balance reaches $0, the game shows a summary and asks whether to start over with a fresh $100 (your name is kept) or close.

At the end of each game, the summary shows the rounds you played and won, your final balance, and your net result.

## Odds

The winning number is drawn at random, so each guess has a 1 in 10 chance. A win pays 9× the bet, which gives the house a 10% edge: on average you lose 10 cents of every dollar you bet.

## Building

You need a C++17 compiler.

**Visual Studio (MSVC).** Open the *Developer Command Prompt for VS* and run:

```
cl /EHsc /std:c++17 casino_game.cpp
casino_game.exe
```

**GCC or Clang:**

```
g++ -std=c++17 -o casino_game casino_game.cpp
./casino_game
```

## Notes on the code

- **Money is stored in whole cents** (`long long`) rather than `double`, so balances never drift from rounding errors.
- **All input is read a full line at a time and validated.** Bets must be a valid amount with at most two decimal places (a leading `$` is allowed), and guesses must be whole numbers in range. Invalid input is rejected with a message and the question is asked again.
- **Closing the input** (Ctrl+Z on Windows, Ctrl+D on Linux/macOS) exits the game cleanly.
- The game uses `std::mt19937`, seeded from `std::random_device`, to pick the winning number.
