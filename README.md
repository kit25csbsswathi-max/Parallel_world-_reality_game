Parallel World Reality Game (C Programming)

A console-based game developed in C, featuring a parallel world gameplay mechanic, time-bound challenges, and increasing difficulty across levels.

📌 Project Overview

The Parallel World Reality Game is a logic-driven grid game where the player navigates through two different worlds to complete each level.
In World A, the player must find and touch a box
Upon touching the box, the player can switch to World B
In World B, the player must reach a door to complete the level
Each level is time-limited and increases in difficulty
The project is fully implemented using C programming and runs in the terminal.

✨ Features

🔁 Dual-world gameplay (World A → World B)
🧩 Level-based progression
📈 Increasing grid size with each level
⏱️ Countdown timer (15s, 30s, 45s, …)
🔊 Beep sound on level completion or timeout
🎯 Player starts World B from the same position reached in World A
🎮 Controlled movement (one move per key press)
🧠 Strong use of game logic and state management

🕹️ Game Rules

Use movement keys to move the player
Reach the box in World A
Press X to switch to World B
Reach the door in World B before the timer ends
Complete all levels to win
If the timer reaches zero, the level fails.

⌨️ Controls

Key
Action
W
Move Up
S
Move Down
A
Move Left
D
Move Right
X
Switch World (after touching box)
Q
Quit Game
⚠️ Holding a key does not cause repeated movement.
Each key press moves the player only once.

🛠️ Tech Stack

Language: C
Compiler: GCC (MinGW)
Editor: Visual Studio Code
Version Control: Git & GitHub
