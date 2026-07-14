# CloudExify-Project-1
# CloudExify C++ Internship — Month 1, Project 1
## Number Guessing Game

**Name:** [Nitalia Zafar]
**Registration Number:** [CX-INT-2026-CPP-0364]

---

## Description

A console-based number guessing game written in C++. The program picks a
random secret number and the player tries to guess it, receiving feedback
after every guess. Scores and stats are saved to disk so progress carries
over between play sessions.

## Features

- **Three difficulty levels** — Easy (1–50), Medium (1–100), Hard (1–200)
- **Random secret number** generated with `rand()` / `srand(time(0))`
- **Too High / Too Low** feedback after each guess
- **Warmer / Colder hints** — tells you if your last guess moved you closer
  to or further from the answer *(Bonus)*
- **Attempt limit per game**, scaled to difficulty — run out of attempts
  and you lose the round *(Bonus)*
- **Invalid input handling** — guesses outside the valid range are
  rejected and don't count against your attempts
- **Persistent best score** saved to `bestscore.txt`
- **Top 3 all-time scores**, each tagged with the player's name, saved to
  `topscores.txt` *(Bonus)*
- **Win/Loss record** across all sessions, saved to `stats.txt` *(Bonus)*
- **Replay loop** — keep playing rounds until you choose to quit

## Files

| File              | Purpose                                   |
|-------------------|--------------------------------------------|
| `guess_game.cpp`  | Main source code                          |
| `bestscore.txt`   | Auto-created — stores your best attempt count |
| `topscores.txt`   | Auto-created — stores the top 3 scores (name + attempts) |
| `stats.txt`       | Auto-created — stores total wins/losses   |

> The three `.txt` files are generated automatically the first time you
> play — you don't need to create them yourself.

## How to Run

### 1. Compile

```bash
g++ guess_game.cpp -o guess_game
```

(Or open the project in Code::Blocks and press **Build & Run**.)

### 2. Run

**Windows:**
```bash
guess_game.exe
```

**Mac/Linux:**
```bash
./guess_game
```

### 3. Play

1. Enter your name when prompted.
2. Choose a difficulty (1 = Easy, 2 = Medium, 3 = Hard).
3. Enter guesses — the game tells you if you're too high or too low, and
   whether you're getting warmer or colder.
4. Guess correctly within the attempt limit to win and possibly set a new
   best score / top-3 entry.
5. Choose whether to play again (`y`/`n`).

## Testing Notes

The game was manually tested against the checklist in the project guide:

- [x] Easy difficulty gives range 1–50
- [x] Hard difficulty gives range 1–200
- [x] "Too HIGH" / "Too LOW" hints display correctly
- [x] Correct guess shows the result and attempt count
- [x] Beating the best score updates `bestscore.txt`
- [x] Playing again (`y`) starts a new round
- [x] Quitting (`n`) exits gracefully
- [x] Invalid guesses (out of range) are rejected and not counted as attempts
- [x] Running out of attempts ends the round as a loss and updates the
      win/loss record

## Concepts Used

- Variables & data types (`int`, `string`, `char`)
- Control flow (`if`/`else`, `while`, `do...while`)
- Functions and return values
- `rand()` / `srand()` for randomness
- File I/O (`ifstream` / `ofstream`) for persistence
