Absolutely! Let’s make a **complete README-style documentation** for your Rock-Paper-Scissors game that explains the code, AI logic, features, and how it works. You can directly use this on **GitHub**.

---

# 🎮 Rock-Paper-Scissors Game with Adaptive AI

## Overview

This project is a **C++ console-based Rock-Paper-Scissors game** that includes:

* **Player vs Player (PvP)** mode
* **Player vs Computer (PvC)** mode (random moves)
* **Player vs AI (PvAI)** mode with **adaptive learning and difficulty levels**

The AI is **intelligent and learns from the player** over multiple rounds and sessions. The game is **menu-driven**, **round-based**, and shows moves as **Rock / Paper / Scissors** for clarity.

---

## 📂 Features

1. **Multiple Game Modes**

   * PvP: Two players compete against each other.
   * PvC: Player competes against a random-move computer.
   * PvAI: Player competes against a learning AI.

2. **AI Difficulty Levels**

   * **Easy:** Chooses random moves.
   * **Medium:** Uses **frequency counting** of past player moves to counter.
   * **Hard:** Uses **last move patterns + weighted counter + occasional bluffing**.
   * **Expert:** Tracks **last 3 player moves**, uses **probabilities + occasional random move** for unpredictability.

3. **Persistent Learning Across Sessions**

   * AI stores historical player moves in a file (`ai_learning.txt`).
   * AI loads this data at the start of a session to predict the player’s likely moves.
   * AI updates this file after each game to improve predictions over time.

4. **User-Friendly Display**

   * Moves displayed as **“Rock / Paper / Scissors”** instead of numbers.
   * AI prediction table shows **what AI predicted vs what player actually played** for each round.
   * Real-time score display after every round.

5. **Customizable Number of Rounds**

   * Players can choose **how many rounds** to play.

---

## 📋 How the Code Works

### 1️⃣ Menu System

The program uses a looped menu:

```cpp
1. Player vs Player
2. Player vs Computer
3. Player vs AI
4. Exit
```

* User selects the mode.
* Game continues until all rounds are played.

---

### 2️⃣ Move Handling

* Players input moves as **1=Rock, 2=Paper, 3=Scissors**.
* The function `MoveToString(int move)` converts numbers to words for display.

```cpp
string MoveToString(int move){
    switch(move){
        case 1: return "Rock";
        case 2: return "Paper";
        case 3: return "Scissors";
        default: return "Unknown";
    }
}
```

* Score is tracked using two variables (`playerScore`, `aiScore`).

---

### 3️⃣ Determining the Winner

The function `CheckWinner(int p1, int p2)` determines the round winner:

```cpp
int CheckWinner(int p1,int p2){
    if(p1 == p2) return 0; // Draw
    else if( (p1==1 && p2==3) || (p1==2 && p2==1) || (p1==3 && p2==2) )
        return 1; // Player wins
    else return 2; // Opponent/AI wins
}
```

* Rock beats Scissors
* Paper beats Rock
* Scissors beats Paper

---

### 4️⃣ Player vs Computer Mode

* The computer selects moves randomly using `rand() % 3 + 1`.
* Player input is taken normally.
* Winner is decided per round and cumulative score is displayed.

---

### 5️⃣ Player vs AI Mode

#### AI Learning Algorithm

1. **Prediction:** AI predicts the player’s next move based on historical and current session data.

   * **Medium AI:** Uses cumulative counts of moves across games (Rock/Paper/Scissors) to counter the most frequent player move.
   * **Hard AI:** Uses **last move** + **pattern recognition** and occasional bluffing.
   * **Expert AI:** Uses **last 3 moves**, calculates probabilities, and sometimes chooses random moves for unpredictability.

2. **Counter Move:** AI chooses a move to **beat the predicted player move**:

```cpp
int CounterMove(int predicted){
    if(predicted==1) return 2; // Paper beats Rock
    if(predicted==2) return 3; // Scissors beats Paper
    if(predicted==3) return 1; // Rock beats Scissors
}
```

3. **Prediction History Table:** Each round displays:

```
Round 1 | AI predicted: Paper | Player played: Rock
```

* Helps the player understand AI predictions.
* Separates **prediction** (expected player move) from **actual AI move**.

4. **Persistent Learning:**

   * File `ai_learning.txt` stores cumulative counts: `rockCount paperCount scissorCount`
   * Loaded at the start of a session, updated after the game.
   * Example: `3 3 2` → Player has played Rock 3 times, Paper 3 times, Scissors 2 times across past games.

---

### 6️⃣ Round-Based System

* Player chooses **number of rounds** per game.
* Each round:

  1. Player enters move
  2. AI predicts next player move
  3. AI chooses move to beat predicted move
  4. Display moves, prediction history, and score
* After all rounds, the winner is announced.

---

### 7️⃣ Smartness of the AI

* **Medium AI:** Counters frequent player moves.
* **Hard AI:** Observes patterns in recent moves, uses bluffing for unpredictability.
* **Expert AI:** Uses last 3 moves for **probabilistic predictions**, adds occasional random moves to avoid being predictable.
* AI becomes **smarter over multiple games** by storing and learning from historical player tendencies.

---

## 📝 File Storage

* `ai_learning.txt` example:

```
3 3 2
```

* Meaning:

  * Rock = 3
  * Paper = 3
  * Scissors = 2
* AI loads this file at the start of a game and updates it at the end.

---

         ┌─────────────────────────────┐
         │       Start Game            │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Load AI Learning from File  │
         │ rockCount, paperCount,     │
         │ scissorCount               │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │  Player chooses number of    │
         │  rounds                     │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Start Round Loop (1 to N)  │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │  Player enters move         │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Predict Player Move (AI)    │
         │  - Easy: Random             │
         │  - Medium: Frequency count  │
         │  - Hard: Last move + bluff  │
         │  - Expert: Last 3 moves +  │
         │    probabilities + bluff    │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │  AI chooses Counter Move     │
         │  (Move that beats predicted  │
         │  player move)               │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Display Round Info:         │
         │ - Player move               │
         │ - AI predicted move         │
         │ - AI actual move            │
         │ - Round winner              │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Update Scores & Player      │
         │ Move History (rock/paper/   │
         │ scissors counts)            │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Repeat next round until N    │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Save AI Learning to File     │
         │ (rockCount, paperCount,     │
         │ scissorCount)               │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Display Final Game Winner    │
         └─────────────────────────────┘


## ⚙️ How to Play

1. Clone or download the repository.
2. Compile the code:

   ```bash
   g++ -o rps_game Game.cpp
   ```
3. Run the game:

   ```bash
   ./rps_game
   ```
4. Select game mode, AI level (if PvAI), and number of rounds.
5. Play! Watch AI predictions, move history, and scores.

---

## 💡 Possible Improvements

* Add **color-coded output**: Green = Win, Red = Lose, Yellow = Draw
* Add **leaderboards** saved across multiple sessions
* Improve **AI Expert mode** using longer sequences of moves (e.g., last 5 moves)
* Use **machine learning models** to predict complex patterns (advanced future enhancement)


## 🔗 Summary

This Rock-Paper-Scissors game is more than just a simple console game. It demonstrates:

* **Function-based programming in C++**
* **Menu-driven UI**
* **Adaptive AI algorithms**
* **Persistent state storage**
* **Player vs Player, Computer, and AI gameplay**

It is a great project for learning **C++ programming, game logic, and basic AI concepts**.
