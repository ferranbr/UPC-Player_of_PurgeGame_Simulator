# 🤖 The Purge - AI Bot Project

This is a C++ project for a university AI competition. The goal is to program an autonomous AI "bot" to play a 4-player game called "The Purge".

The bot must control a clan of **Warriors** and **Builders**, making strategic decisions each round to gather resources, build defenses, and eliminate rival clans during the "Purge"—a period at night when all crime is legal.



## 룰 Game Rules Summary

* **Objective:** The winner is the clan with the most points, earned by **collecting money** or **killing rivals**.
* **Day/Night Cycle:** The game consists of several days. Each day has `N` rounds of **daytime** (no crime) and `N` rounds of **nighttime** (crime is legal).
* **Clan Units:**
    * **Builders:** Can build barricades (day only) and collect items. They are weak in combat.
    * **Warriors:** Can collect items and upgrade their weapons (from Hammer to Gun to Bazooka). They are built for combat.
* **Gameplay:**
    * **Day:** Units move to collect resources (Money, Food), find better weapons, or (for Builders) build barricades to hide in at night.
    * **Night:** Units can attack rival citizens or demolish rival barricades.
* **Combat:** At night, if a unit moves onto a rival, a fight begins. The winner is determined by a probability based on their attack strength.

## 💡 My Bot's Strategy: `VodkaJuniors`

This bot (`AIMyPlayer.cc`) implements a dynamic strategy that changes based on the time of day and the unit's status. The core of its logic is a **Breadth-First Search (BFS)** used to find the nearest valuable items or targets.

### ☀️ Daytime Strategy (Resource Gathering)

* **Builders (`builders_day`):**
    1.  **Priority 1 (Late Day):** If the night is approaching (`round()%25 >= 22`), their main priority is to **build a barricade**.
    2.  **Priority 2 (Low Life):** If life is low (`< 41`), the BFS searches for **Food** first, then Money or Weapons.
    3.  **Default:** The BFS searches for **Money** or **Food** (if not at full health).

* **Warriors (`warriors_day`):**
    1.  **Priority 1 (Low Life):** If life is low (`< 81`), the BFS searches for **Food** first, then weapon upgrades (Bazooka/Gun) or Money.
    2.  **Default:** The BFS prioritizes **weapon upgrades (Bazooka/Gun)**, then Food (if not full health) or Money.

### 🌙 Nighttime Strategy (Survival & Attack)

* **Builders (`builders_night`):**
    1.  **Defensive Mode:** If life is low or it's late in the night (`life < 21 || round()%25 >= 15`), the bot will **flee to a friendly barricade** to hide.
    2.  **Offensive Mode:** If safe, the BFS searches for **enemy Builders** to attack, or collects resources (Food/Money).

* **Warriors (`warriors_night`):**
    1.  **Defensive Mode:** If life is low and poorly armed (`life < 41 && weapon != Bazooka`), the bot will **flee to a friendly barricade**.
    2.  **Aggressive Mode:** The BFS actively **hunts enemy units**. It prioritizes attacking **Builders** or **Warriors with weaker weapons**.
    3.  **Opportunistic:** If no targets are found, the bot searches for Food or weapon upgrades to prepare for the next fight.

## 🚀 How to Compile & Run

This project is compiled using the provided `Makefile`.

1.  **Copy Dummy AI (First-time setup):**
    You must copy the correct `AIDummy.o` file for your architecture. For Linux:
    ```bash
    cp AIDummy.o.Linux64 AIDummy.o
    ```

2.  **Compile:**
    This will compile the `Game` executable and all AI players (files starting with `AI*`).
    ```bash
    make all
    ```

3.  **Run a Game:**
    The executable takes options, a list of 4 player names, reads a config file, and outputs a result file. The `-s` flag sets the random seed.
    ```bash
    # Usage: ./Game [options] P1 P2 P3 P4 < [config_file] > [result_file]
    
    # Example (Your Bot vs. 3 Demos):
    ./Game -s 30 VodkaJuniors Demo Demo Demo < default.cnf > my_game.res
    ```

4.  **View the Replay:**
    Open the `Viewer/viewer.html` file in your web browser and load the `my_game.res` file you just created to watch the replay.
