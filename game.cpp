#include "game.h"
#include "config.h"
#include "event.h"
#include "exploration.h"
#include "player.h"
#include "save.h"
#include "scavenging.h"
#include <iostream>
#include <limits>

using namespace std;

static const char* getDifficultyName(int difficulty) {
    if (difficulty == 1) return "Easy";
    if (difficulty == 3) return "Hard";
    return "Normal";
}

void waitForContinue() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void clearScreen() {
    cout << "\033[2J\033[H" << flush;
}

static void printOpeningBackground() {
    cout << "\n========== Background ==========" << endl;
    cout << "Three nights ago, the horizon lit up with fire and a shockwave rolled across the city." << endl;
    cout << "Emergency broadcasts fought each other: toxic air, military quarantine, something alive in the smoke." << endl;
    cout << "You barely had time to pull Emma and Noah into an old family shelter before the streets went silent." << endl;
    cout << "Now the bunker is your only certainty, and even that certainty feels fragile." << endl;
    cout << "The radio still spits out broken warnings. Heavy footsteps sometimes echo above the hatch." << endl;
    cout << "You do not know whether the outside world is poisoned, occupied, or simply no longer human." << endl;
    cout << "What you do know is simple: keep the door sealed, stretch every supply, and survive one more day." << endl;
    cout << "================================" << endl;
}

void printGameTitle() {
    cout << R"(
█████ █   █ █████ █     █████ █████ ████
█     █   █ █     █       █   █     █   █
█████ █████ ████  █       █   ████  ████
    █ █   █ █     █       █   █     █  █
█████ █   █ █████ █████   █   █████ █   █

█████ █████ █████ █████ █   █ ████  █████
█     █     █     █   █ ██  █ █   █ █
█████ ████  █     █   █ █ █ █ █   █ █████
    █ █     █     █   █ █  ██ █   █     █
█████ █████ █████ █████ █   █ ████  █████
)";
    //cout << "\n                    SHELTER SECONDS\n";
    //cout << "==============================================================\n";
}

static void printFinalSummary(const GameState& state) {
    int survivors = 0;
    for (int i = 0; i < state.teamSize; ++i) {
        if (state.team[i].alive) {
            survivors++;
        }
    }

    const bool victory = survivors > 0 && state.day > state.targetday;
    const char* outcome = victory ? "Outcome: Victory\n" : "Outcome: Failure\n";
    if (state.digitalization) {
        outcome = "Outcome: Hidden Ending - Digitalization\n";
    } else if (state.metaAwakening) {
        outcome = "Outcome: Hidden Ending - Meta-Awakening\n";
    }

    cout << "\n========== Final Summary ==========\n";
    cout << outcome;
	//two simple accomplishments
    if (state.inventory.food > 10 || state.inventory.water > 10) {
        cout << "Accomplishment: Survival with abundant necessities! Well done!\n";
    }
    if (state.teamSize > 0 && state.teamSize == survivors) {
        cout << "Accomplishment: Everyone survives! Well done!\n";
    }
    cout << "Days Reached: " << (state.day - 1) << " / " << state.targetday << "\n";
    cout << "Survivors: " << survivors << " / " << state.teamSize << "\n";
    cout << "Food: " << state.inventory.food << "\n";
    cout << "Water: " << state.inventory.water << "\n";
    cout << "Medicine: " << state.inventory.medicine << "\n";
    cout << "Tools: " << state.inventory.tools << "\n";
    cout << "===================================\n";
}

void initNewGame(GameState& state) {
    // Gu Xiangyi:
    // initialize GameState, inventory, team, and gameOver

    const DifficultyConfig config = getDifficultyConfig(state.difficulty);

    // Initialize Game State：
    state.day = 1;
    state.gameOver = false;
    state.targetday = config.dayTarget;
    state.eventPressure = config.eventPressure;
    state.exploreCooldown = 0;
    state.hadEnoughFoodToday = false;
    state.hadEnoughWaterToday = false;
	//hidden endings' signals 
	state.digitalization = false;
	state.metaAwakening = false;

    // Initialize Inventory：
    state.inventory.food = config.startFood;
    state.inventory.water = config.startWater;
    state.inventory.medicine = config.startMedicine;
    state.inventory.tools = config.startTools;
    // The current resource allocation is tied to the selected difficulty

    // These baseline supplies represent the shelter's difficulty-based emergency stock.
    
    // Initialize Team：
    state.teamSize = 3;
    try {
        state.team = new Character[state.teamSize]; //teamSize:Dynamic memory allocation
    } catch (const std::bad_alloc& e) {
        cerr << "Memory allocation failed: " << e.what() << endl; // Handle memory allocation failure after memory allocation
        state.gameOver = true;
        return;
    }
    // Character1: You
    state.team[0].name = "You";
    state.team[0].alive = true;
    state.team[0].hunger = 30;
    state.team[0].thirst = 30;
    state.team[0].health = 100;
    
    // Character2: Emma
    state.team[1].name = "Emma";
    state.team[1].alive = true;
    state.team[1].hunger = 40;
    state.team[1].thirst = 40;
    state.team[1].health = 90;
    
    // Character3: Noah
    state.team[2].name = "Noah";
    state.team[2].alive = true;
    state.team[2].hunger = 50;
    state.team[2].thirst = 50;
    state.team[2].health = 80;
}

void printDailyStatus(const GameState& state) {
    // Wang Yujin:
    // This function prints the current game status for the player.
    // It only displays information and DOES NOT modify the GameState.
    // The parameter is passed as const reference to avoid copying
    // and to ensure the function cannot accidentally change the data.

    cout << "\n========================================\n";
    cout << "Day " << state.day << " Status\n";   // show current in-game day
    cout << "Difficulty: " << getDifficultyName(state.difficulty) << "\n";
    cout << "========================================\n";

    // ----- Inventory Section -----
    // Display the current amount of resources in the shelter.
    cout << "Resources:\n";
    cout << "Food: " << state.inventory.food << "\n";
    cout << "Water: " << state.inventory.water << "\n";
    cout << "Medicine: " << state.inventory.medicine << "\n";
    cout << "Tools: " << state.inventory.tools << "\n";
    cout << "Explore Cooldown: " << state.exploreCooldown << "\n";

    cout << "\nTeam Status:\n";

    // ----- Character Status Section -----
    // Iterate through the team array and print the status of each character.
    // teamSize tells us how many characters currently exist in the team.
    for (int i = 0; i < state.teamSize; ++i) {

        // Use a reference for readability
        const Character& c = state.team[i];

        cout << "----------------------------------------\n";
        cout << "Name: " << c.name << "\n";

        // Show whether the character is alive
        cout << "Status: " << (c.alive ? "Alive" : "Dead") << "\n";

        // Print survival indicators
        cout << "Health: " << c.health << "\n";
        cout << "Hunger: " << c.hunger << "\n";
        cout << "Thirst: " << c.thirst << "\n";
    }

    // Footer line for better readability in terminal output
    cout << "========================================\n";
}

void runOneDay(GameState& state) {
    // Check if anyone is alive at the start of the day
    if (!isAnyoneAlive(state)) {
        state.gameOver = true;
        return;
    }

    // ========== Daily Resource Consumption ==========
    // Consume daily resources (food and water)
    consumeDailyResources(state);

    // ========== Daily Status Update ==========
    // Update team status for the day (hunger, thirst, health)
    updateTeamStatusOneDay(state);

    // ========== Medicine System ==========
    cout << "\n--------- Medicine System ---------\n";

    bool medicineSystemActive = true;

    while (medicineSystemActive) {
        // Display current medicine inventory
        cout << "Current medicine inventory: " << state.inventory.medicine << "\n";

        // Check if medicine inventory is 0
        if (state.inventory.medicine <= 0) {
            cout << "No medicine inventory. Exiting medicine system.\n";
            medicineSystemActive = false;
            break;
        }

        // Ask player if they want to use medicine
        cout << "\nDo you want to use medicine?\n";
        cout << "1. Yes, use medicine\n";
        cout << "2. No, continue with other daily activities\n";
        cout << "Your choice: ";

        int medicineChoice;
        cin >> medicineChoice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Invalid input. Please enter 1 or 2.\n";
            continue;
        }

        if (medicineChoice == 1) {
            // Call the medicine system
            playerChooseMedicine(state);

            // Check if medicine is used up
            if (state.inventory.medicine <= 0) {
                cout << "Medicine inventory is now 0. Exiting medicine system.\n";
                medicineSystemActive = false;
            }
        } else if (medicineChoice == 2) {
            // Player chooses not to use medicine
            cout << "Exiting medicine system. Continuing with other daily activities.\n";
            medicineSystemActive = false;
        } else {
            cout << "Invalid choice. Please enter 1 or 2.\n";
        }
    }

    cout << "-----------------------------------\n";

    // Check if anyone is still alive after daily updates
    if (!isAnyoneAlive(state)) {
        state.gameOver = true;
        return;
    }

    // Advance to the next day
    state.day++;
}

bool checkGameOver(const GameState& state) {
    // Zhao Yiwei:
    // a threshold validation which is intended to check whether the game is over
	// 0.1 first check hidden ending---digitalization
	if (state.digitalization) {
        return true; 
    }
	// 0.2 check hidden ending---metaAwakening
	if (state.metaAwakening) {
        return true; 
    }
    // 1.by implementing several checks on characters' related variables
    // such as 'alive','hunger','thirst' and 'health'
    if (!isAnyoneAlive(state)) 
        return true;
    // 2. to have a target day
    // The campaign target is set by the selected difficulty.
    if (state.day > state.targetday)
        return true;
    // 3. All continuing states fall through here.
    return false;
}

void cleanupGame(GameState& state) {
    // shared cleanup:
    // release dynamic memory before leaving a game session
    delete[] state.team;
    state.team = nullptr;
    state.teamSize = 0;
}

void runGame() {
    // Li Zhuofei:
    // build the main menu and overall control flow

    bool running = true; // main loop control variable
    clearScreen();
    printGameTitle();
    // Main menu loop
    while (running) {
        // ==== Main Menu ====
        cout << "\n========== Shelter Seconds ==========\n";
        cout << "1. New Game\n";
        //Zhao Yiwei: add an extra option in order to realize the function of saves
        cout << "2. Load Saved Games" << endl;
        cout << "3. Quit\n";
        cout << "Select an option: ";

        int choice;
        if (!(cin >> choice)) {
            if (cin.eof()) {
                cout << "\nInput closed. Exiting.\n";
                break;
            }
            cin.clear(); // clear error state
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // discard invalid input
            cout << "Invalid input." << endl;
            continue;
        }

        if (choice == 1 || choice == 2) {
            // Whether choice = 1 or 2, both needed to initialize a new game state
            GameState state{};
            state.team = nullptr; 
            state.teamSize = 0; // 0 characters at the start
            state.gameOver = false; // game is not over at the start
            state.hadEnoughFoodToday = false;
            state.hadEnoughWaterToday = false;
            // use a signal to indicate whether the game is ready
            bool ready = false;
            bool returnMenu = false;
            if (choice == 1) {
                state.difficulty = 2;
                chooseDifficulty(state);
                // Initialize a new game
                initNewGame(state);
                cout << "\nThe hatch seals behind you. Survival begins." << endl;
				printOpeningBackground();
				waitForContinue();
				runInitialScavenging(state);
                ready = true;
            }
            else if (choice == 2) {
                displayAllSaves();
                cout << "Enter save number to load game(1-5), or 0 to cancel: " << endl;
                int num;
                if (!(cin >> num)) {
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Invalid input." << endl;
                }
                else if (num==1 || num==2 || num==3 || num==4 || num==5) {
                    if (loadGame(state, num)) {
                    	if (state.team != nullptr) {
                        	ready = true;
                    	} 
                    	else {
                        	cout << "Error: Save file is empty or corrupted (no team data)." << endl;
                        	ready = false; 
                    	}
		    }
		}
                else if (num != 0) {
                    cout << "Invalid input number!" << endl;
                }
                //considering when num=0, we shall return to main menu
                else if (num == 0) {
                    cout << "Returning to main menu." << endl;
                    continue;
                }
            }

            //enter every day loop
            if (ready) {
                // Main game loop
                // Each iteration represents one day in the game
                // above is newly added to signal the return to main menu
                while (!state.gameOver) {
                    printDailyStatus(state); // show the current day, inventory, and character status
                    // add new UI to realize game savings at any static moment.
                    bool toAction = false;
                    while (toAction == false) {
                        cout << "\n--------- System Menu --------\n";
                        cout << "1. Continue with the game\n";
                        cout << "2. Save Game\n";
                        cout << "3. Quit to Main Menu\n";
                        cout << "Select action: ";

                        int action;
                        if (!(cin >> action)) {
                            cin.clear();
                            cin.ignore(numeric_limits<streamsize>::max(), '\n');
                            cout << "Invalid input. Please enter a number.\n";
                            continue;
                        }
                        // 1.continue game
                        if (action == 1) {
                            toAction = true;
                            continue;
                        }
                        // 2.save game
                        if (action == 2) {
                            displayAllSaves();
                            cout << "Enter 'save' number to save to 'save' 1-5, or 0 to cancel: ";
                            int number;
                            if (!(cin >> number)) {
                                cin.clear();
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                cout << "Invalid input.\n";
                            }
                            else if (number==1 || number==2 || number==3 || number==4 || number==5) {
                                bool inputName = false;
                                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                                while (!inputName) {
                                    cout << "Enter a name for this save:\n(only English characters and space are accepted) " << endl;                            
                                    string saveName;
                                    if (!getline(cin, saveName)) {
                                        cin.clear();
                                        continue;
                                    }
                                    //considering players may make mistakes when naming
                                    //hence add a default one
                                    if (saveName.empty()) {
                                        saveName = "Day " + to_string(state.day) + " Save(named with only space or not named)";
                                    }
                                    inputName = saveGame(state, number, saveName);
                                }
                            }
                            else if (number == 0) {
                                cout << "Save cancelled.\n";
                            }
                            else {
                                cout << "Invalid save number.\n";
                            }
                        }
                        //return to the main menu
                        else if (action == 3) {
                            returnMenu = true;
                            toAction = true;
                        }
                        else {
                            cout << "Invalid action. Please choose again." << endl;
                        }
                    }
                    if (returnMenu) {
                        break;
                    }
                    //then go on to run one day
                    runOneDay(state); // progress the game by one day

                    if (state.gameOver) {
                        state.gameOver = true;
                        break;
                    }

                    bool eventTriggered = triggerRandomEvent(state);
                    if (eventTriggered) {
                        waitForContinue();
                    }

                    if (state.digitalization || state.metaAwakening || !isAnyoneAlive(state)) {
                        state.gameOver = true;
                        break;
                    }

                    runExplorationDecision(state);
                    waitForContinue();

                state.gameOver = checkGameOver(state);
                }
            }
            if (ready && !returnMenu) 
                printFinalSummary(state);
            cout << "\nReturning to main menu...\n";

            // Clean up dynamic memory to avoid leaks
            cleanupGame(state);
        }

        else if (choice == 3) {
            // Quit the game
            running = false;
        }
        else {
            cout << "Invalid choice. Please enter 1, 2 or 3.\n";
        }
    }
    // Exit message
    cout << "Thanks for playing!\n";
}
