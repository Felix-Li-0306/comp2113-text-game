# **Shelter Seconds**

## Team Members
- Li Zhuofei(Felix-Li-0306): 3036481468
- Gu Xiangyi(2529602): 3036481248
- Wang Yujin(Eugenia-wyj): 3036481999
- Chen Yilin(lisasa10): 3036482929
- Zhao Yiwei(Meditator Wayne): 3036483090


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
