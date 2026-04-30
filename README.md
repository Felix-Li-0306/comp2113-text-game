# **Shelter Seconds**

## Team Members
- Li Zhuofei(Felix-Li-0306): 3036481468
- Gu Xiangyi(2529602): 3036481248
- Wang Yujin(Eugenia-wyj): 3036481999
- Chen Yilin(lisasa10): 3036482929
- Zhao Yiwei(Meditator Wayne): 3036483090

## How to Play: A Survivor's Guide

Welcome to the apocalypse. **Shelter Seconds** is entirely text-based and runs within your terminal window. Your goal is to keep your team (You, Emma, and Noah) alive until the target day is reached. 

Here is a detailed breakdown of the game mechanics so you can plan your survival strategy.

### 1. Getting Started
*   **Launch the Game:** Upon running the game, you will be greeted by the main menu where you can start a New Game, Load a Saved Game, or Quit.
*   **Select Difficulty:** You must choose between Easy, Normal, or Hard. Your choice dictates your starting food, water, medicine, and tools, as well as the number of days you must survive (10, 14, or 20 days) and the frequency of random events.

### 2. Phase One: The Timed Scavenge
Before the bunker hatch seals, you have a brief window to gather extra supplies from the ruined city.
*   **Time Budget:** You are given a strict limit of 8 actions on Easy, 6 on Normal, or 5 on Hard. 
*   **Locations:** You can visit five distinct locations: Your House, Supermarket, Pharmacy, Hardware Store, and Fire Station.
*   **Actions:** You can choose to "Scavenge here" or "Move to another location". Both actions cost 1 time unit. 
*   **Strategy:** Different locations yield different resource probabilities (e.g., the Pharmacy is best for medicine, the Hardware Store for tools). You can also choose to end scavenging early to safely enter the shelter.

### 3. Phase Two: Bunker Survival (The Daily Loop)
Once inside the shelter, the game progresses day by day. You must carefully monitor your daily status report, which displays your current resources, exploration cooldown, and the Health, Hunger, and Thirst of each survivor.

**Resource Consumption & Vitals**
*   **Automatic Consumption:** At the start of each day, the game automatically calculates and consumes the necessary food and water from your inventory (generally 1 unit of food and 1 unit of water per living team member).
*   **Hunger & Thirst:** Every day, each survivor's hunger and thirst levels increase. If there was enough food and water to consume that day, their hunger and thirst levels are reduced.
*   **Taking Damage:** If a character's hunger or thirst exceeds the damage threshold (normally 100), they will suffer health damage from starvation or dehydration. If Health drops to 0, that character dies.

**The Medicine System**
*   If you have medicine in your inventory, you will be prompted daily with the option to use it.
*   Selecting a character to heal consumes 1 medicine and restores 25 Health points, up to a maximum of 100 Health.

**Random Events & Tool Usage**
*   After the daily status updates, a random event may trigger based on the "Event Pressure" of your difficulty setting.
*   **Positive Events:** You might uncover forgotten food, water, or a medkit, or experience a minor health recovery.
*   **Negative Events:** You may face sickness, a water leak, or breaking tools. 
*   **Mitigation:** If a crisis approaches and you have Tools in your inventory, you will be prompted to use 1 tool to mitigate the damage[cite: 2]. Doing so halves the resource or health loss, and carries a 10% chance to completely neutralize the threat.
*   **Raider Attacks:** Raiders will attempt to steal food and water. If you have at least 2 tools, you can spend them to barricade the door, which carries a high chance of driving them off completely.

**Exploration**
*   If your exploration team is not resting, you will be asked if you want to send someone outside to scavenge.
*   You must select one living character to brave the wasteland.
*   **Outcomes:** The explorer might find valuable supplies, find nothing at all, or take heavy physical damage. 
*   **Cooldown:** Exploring triggers a rest cooldown for the team (0 days on Easy, 1 day on Normal and Hard).

### 4. Saving Your Progress
*   Before advancing to the next day, you are presented with a System Menu.
*   Here, you can choose to save your game into one of 5 slots and provide a custom name (using English characters and spaces). You can also quit safely to the main menu from this screen.

### 5. Winning and Losing
*   **Victory:** You win by keeping at least one character alive until the day counter exceeds your difficulty's target day.
*   **Game Over:** If the health of all three characters reaches 0, your survival journey ends in failure. 
*   **Hidden Endings:** Keep an eye out for strange technological anomalies while exploring or waiting in the shelter, as they may trigger unique, game-ending events.

  
## 🌟 Extra Special Features: Hidden Endings!

To enhance players’ willingness to keep playing, we have injected creative elements which are two designed **Hidden Endings**
, into our text-based game. 

These endings go far beyond normal endings--win or lose, offering players unexpected sci-fi plot twists. 

### 1. Hidden Ending: Digitalization of Human Beings

* **Trigger Condition:**
  It is triggered upon discovering and interacting with an "Ancient AI Core" hidden in the shelter.
  
* **Narrative Concept:**
  A cyberpunk-inspired ending where team members transcends humans' biological limitations. The player's flesh-and-blood body is discarded, and his/her consciousness is uploaded into an eternal digital network.
  
* **Creative Implementation:** We creatively use some C++ statements within the narrative text itself. For instance, a `struct humanKind`
definition is printed to visually show the player's transformation into lines of C++ code, which boosts this ending's sense of future.
We also output `Human 00000010` to make the process more realistic as the player is named after a sequence of 0 and 1.
Moreover, statements such as `bool is_mortal = false` are also included in the definition of humankind, which exhibits classic fiction features.

### 2. Hidden Ending: META-AWAKENING (Breaking the 4th Wall)

* **Trigger Condition:**
  This is an extremely rare **Random Event** which might be triggered during exploration.
  
* **Narrative Concept:**
  The in-game character suddenly gains self-awareness, realizing they are nothing more than a C++ `GameState` struct comprised of data types such as
integers and booleans. The character stops walking, looks directly at the player in the real world (YOU!), and questions the nature of reality before shutting down the game.

* **Creative Implementation:**
  This ending is a tribute to sci-fi classics like The Matrix and The Truman Show. Through character's perceiving `lines of code` behind their existence, we explore the boundary between simulation and reality, which ia aimed to stimualate the player in the real world (YOU!) to reconsider your own existence carefully.
  
* **Technical Highlights:**
  * **Random Event Generation:**
    In addition to fully satisfying the core requirement of generating random events, random events are used to reach a hidden ending as well.
  * **Environment Variable Control:** Since a `1/500` chance is difficult to trigger during grading, we implemented an environment variable override. One can directly trigger this ending by setting `META_AWAKENING=1` in the Linux terminal.
