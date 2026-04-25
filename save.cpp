#include "save.h"
#include <iostream>
#include <fstream>
#include <string>

using namespace std;
//In this programme, we need two functions, which are saveGame and loadGame,
//to save the game status and record the game status respectively.

//Additionally, through other functions(i.e. displayAllSaves)
//players can change the save name by himself.
//Assume at most five saves.
static string getFileName(int save) {
    //generating safe ways to store names
    return "save_" + to_string(save) + ".txt";
}
void displayAllSaves() {
    //demonstrate all saves
    cout << "\n=========== All Saves ===========" << endl;
    for (int i = 1; i < 6; ++i) {
        string filename = getFileName(i);
        ifstream inf;
        inf.open(filename);
        if (inf.is_open()) {
            string setName;
            int day = 0;
            // read in the first line: the name set by player
            // deal with the situation where no saves have been created
            // attempt to read in the current day
            if (getline(inf, setName) && (inf >> day)) {
                // show a line with basic information
                cout << "[" << i << "] " << setName << endl;
            }
            else {
                cout << "[" << i << "] --- Empty Save ---" << endl;
            }
            inf.close();
        }
        else {
            cout << "[" << i << "] --- Empty Save ---" << endl;
        }
    }
    cout << "===================================" << endl;
}
bool saveGame(const GameState &state, int save, const string &customName) {
    //for the situation where save is out of range
    if (save < 1 || save > 5) 
        return false;
    string filename = getFileName(save);
    //1. attempt to open the file first
    // give instant feedback if it fails to do so
    ofstream fout;
    fout.open(filename);
    if (fout.fail() || !fout) {
        cout << "Error in saving current game's file." << endl;
        return false;
    }
    //record the customized name first
    fout << customName << endl;

    //2. start to save game status in sequence
    // 2.1 save the game's basic settings
    fout << state.day << endl;
    fout << state.targetday << endl;
    fout << state.difficulty << endl;
    fout << state.eventPressure << endl;
    fout << state.exploreCooldown << endl;
    fout << state.digitalization << endl;
    fout << state.metaAwakening << endl;

    // 2.2 save Inventory status
    fout << state.inventory.food << endl;
    fout << state.inventory.water << endl;
    fout << state.inventory.medicine << endl;
    fout << state.inventory.tools << endl;

    //2.3 save team members' status one by one
    fout << state.teamSize << endl;
    for (int i=0 ; i < state.teamSize ; i++) {
        fout << state.team[i].name << endl;
        fout << state.team[i].alive << endl;
        fout << state.team[i].hunger << endl;
        fout << state.team[i].thirst << endl;
        fout << state.team[i].health << endl;
    }

    //3.finally disconnects the file stream from external file
    fout.close();
    cout << "The current game is successfully saved to save:" << save << " !" << endl;
    return true;
}

bool loadGame(GameState &state, int save) {
    //for the situation where save is out of range
    if (save < 1 || save > 5) 
        return false;
    string filename = getFileName(save);
    ifstream fin;
    fin.open(filename);
    //same: check if the game can be opened successfully
    if (fin.fail() || !fin) {
        cerr << "Error: Save " << save << "failed to be loaded." << endl;
        return false;
    }
    //dispose of the first line as it's used for saves
    string setName;
    getline(fin,setName);

    //1. load basic settings
    fin >> state.day;
    fin >> state.targetday;
    fin >> state.difficulty;
    fin >> state.eventPressure;
    fin >> state.exploreCooldown;
    fin >> state.digitalization;
    fin >> state.metaAwakening;

    //2. load inventory information 
    fin >> state.inventory.food;
    fin >> state.inventory.water;
    fin >> state.inventory.medicine;
    fin >> state.inventory.tools;

    //3. load team members' information in sequence
    int currTeamSize;
    fin >> currTeamSize;
    // considering "\n" still remains afer fin
    fin.ignore();
    //in case there are some information stagnant in state.team
    if (state.team != nullptr) {
        delete[] state.team;
        state.team = nullptr;
    }

    state.teamSize = currTeamSize;
    if (state.teamSize > 0) {
        state.team = new Character[state.teamSize];
        for (int i = 0; i < state.teamSize; ++i) {
            getline(fin, state.team[i].name);
            fin >> state.team[i].alive;
            fin >> state.team[i].hunger;
            fin >> state.team[i].thirst;
            fin >> state.team[i].health;
            // clean "\n" at the end of the line
            fin.ignore();
        }
    } else {
        state.team = nullptr;
    }
    state.gameOver = false;
    state.hadEnoughFoodToday = false;
    state.hadEnoughWaterToday = false;
    cout << "The game is loaded successfully!" << endl;
    //3.finally disconnects the file stream from external file
    fin.close();
    return true;
}
