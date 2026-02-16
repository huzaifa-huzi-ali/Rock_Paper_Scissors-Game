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
   * **Hard:** Uses **First-Order Markov prediction + occasional bluffing**.
   * **Expert:** Uses **Second-Order Markov prediction + probabilities + occasional bluffing** for advanced strategy.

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

   * **Medium AI:** Uses cumulative counts of moves across games to counter the most frequent player move.
   * **Hard AI (First-Order Markov):** Predicts the next move based on the **player’s last move** and transition probabilities; adds occasional random bluffing.
   * **Expert AI (Second-Order Markov):** Predicts based on the **last two moves**, calculates probabilities, and sometimes chooses random moves to remain unpredictable.

2. **Counter Move:** AI chooses a move to **beat the predicted player move**.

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

* Shows AI's prediction vs what player actually played.
* Separates **prediction** from **actual AI move**.

4. **Persistent Learning:**

* File `ai_learning.txt` stores cumulative counts: `rockCount paperCount scissorCount`.
* Example: `3 3 2` → Player has played Rock 3 times, Paper 3 times, Scissors 2 times across past games.
* AI loads this file at the start of a session and updates it at the end.

---

### 6️⃣ Round-Based System

* Player chooses **number of rounds** per game.

* Each round:

  1. Player enters move
  2. AI predicts next player move
  3. AI chooses **counter move**
  4. Display moves, prediction history, and score

* After all rounds, the winner is announced.

---

### 7️⃣ Smartness of the AI

* **Medium AI:** Counters frequent player moves.
* **Hard AI:** Observes last move patterns, uses bluffing.
* **Expert AI:** Observes last 2 moves, uses probabilities, and occasional random moves to avoid predictability.
* AI **improves over multiple games** using stored history.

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

* AI loads at start and updates after each game for long-term learning.

---

## ⚙️ How to Play

1. Clone or download the repository.
2. Compile the code:

```bash
g++ -std=c++17 -Wall Game.cpp -o rps_game.exe
```

3. Run the game:

```bash
.\rps_game.exe
```

4. Select game mode, AI level (if PvAI), and number of rounds.
5. Play! Watch AI predictions, move history, and scores.

---

## 💡 Possible Improvements

* Add **color-coded output** (Green = Win, Red = Lose, Yellow = Draw).
* Add **leaderboards** saved across multiple sessions.
* Enhance **Expert AI** using longer sequences (last 5 moves or more).
* Use **machine learning models** for complex pattern prediction (future enhancement).

---

## 🔗 Summary

This Rock-Paper-Scissors game demonstrates:

* **Function-based C++ programming**
* **Menu-driven UI**
* **Adaptive AI algorithms**
* **Persistent state storage**
* **Player vs Player, Computer, and AI gameplay**

It’s a **fun project to learn C++ programming, game logic, and basic AI concepts**, while building an AI that **adapts and learns** over time.



---

         ┌────────────────────────────┐
         │       Start Game           │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │ Load AI Learning from File │
         │ rockCount, paperCount,     │
         │ scissorCount               │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │  Player chooses number of  │
         │  rounds                    │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │ Start Round Loop (1 to N)  │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │  Player enters move        │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Predict Player Move (AI)    │
         │  - Easy: Random             │
         │  - Medium: Weight Frequency │
         │  - Hard: 1st Markov + bluff │
         │  - Expert: Last 3 moves +   │
         │    probabilities + bluff    │
         └─────────────┬───────────── ─┘
                       │
                       ▼
         ┌────────────────────────────┐
         │  AI chooses Counter Move   │
         │  (Move that beats predicted│
         │  player move)              │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │ Display Round Info:        │
         │ - Player move              │
         │ - AI predicted move        │
         │ - AI actual move           │
         │ - Round winner             │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │ Update Scores & Player     │
         │ Move History (rock/paper/  │
         │ scissors counts)           │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │ Repeat next round until N  │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌────────────────────────────┐
         │ Save AI Learning to File   │
         │ (rockCount, paperCount,    │
         │ scissorCount)              │
         └─────────────┬──────────────┘
                       │
                       ▼
         ┌─────────────────────────────┐
         │ Display Final Game Winner   │
         └─────────────────────────────┘

