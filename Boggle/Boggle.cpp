/*
 * File: Boggle.cpp
 * ----------------
 * A console/GUI implementation of the word game Boggle.
 * The human player finds words by tracing adjacent letters on the
 * board, then the computer finds every remaining valid word.
 */

#include <iostream>
#include "gboggle.h"
#include "grid.h"
#include "gwindow.h"
#include "lexicon.h"
#include "random.h"
#include "simpio.h"
using namespace std;

/* Constants */

const int BOGGLE_WINDOW_WIDTH = 650;
const int BOGGLE_WINDOW_HEIGHT = 350;

const string STANDARD_CUBES[16]  = {
    "AAEEGN", "ABBJOO", "ACHOPS", "AFFKPS",
    "AOOTTW", "CIMOTU", "DEILRX", "DELRVY",
    "DISTTY", "EEGHNW", "EEINSU", "EHRTVW",
    "EIOSST", "ELRTTY", "HIMNQU", "HLNNRZ"
};
 
const string BIG_BOGGLE_CUBES[25]  = {
    "AAAFRS", "AAEEEE", "AAFIRS", "ADENNN", "AEEEEM",
    "AEEGMU", "AEGMNN", "AFIRSY", "BJKQXZ", "CCNSTW",
    "CEIILT", "CEILPT", "CEIPST", "DDLNOR", "DDHNOT",
    "DHHLOR", "DHLNOR", "EIIITT", "EMOTTT", "ENSSSU",
    "FIPRSY", "GORRVW", "HIPRRY", "NOOTUW", "OOOTTU"
};

/* Function prototypes */

void welcome();
void giveInstructions();

/* Main program */

bool isPerfectSquare(int n) {
    int root = sqrt(n);
    return root * root == n;
}
void insertCubes(Vector<string>& cubes) {
    for (int i = 0; i < cubes.size(); i++) {
         string s =  getLine("Enter cube: ");
         s = toUpperCase(s);
         cubes[i] = s;
    }
    
}
void rollCubes(Vector<string> &cubes, Grid<char> &character) {
    for (int i = 0; i < cubes.size(); i++) {
        int x = randomInteger(0, cubes.size() -1);
        swap(cubes[x], cubes[i]);
    }

    int side = sqrt(cubes.size());
    drawBoard(side, side);
    character.resize(side, side);
    for (int i = 0; i < cubes.size(); i++) {
        char x = cubes[i][randomInteger(0, 5)];
        labelCube(i / side, i % side, x);
        character[i/side][i%side] = x;
    }
}

void drawTable(Grid<char> &character) {
    bool wantNewCombination = false;

    cout << "if you want to enter your personal combination say yes" << endl;
    string answer = getLine();

    if (toLowerCase(answer) == "yes") wantNewCombination = true;

    if (wantNewCombination) {
        cout << "enter size of the board: ";
        int n = getInteger();
        while (!isPerfectSquare(n)) {
            cout << "invalid size for board" << endl;
            cout << "try again: ";  
            n = getInteger();
        }

        Vector<string> cubes(n);
        insertCubes(cubes);
        rollCubes(cubes, character);
    }else {
        cout << "Do you want to play with standart cubes or with big boggle cubes" << endl;
        cout << "enter STANDARD or BIG: ";
        string s = getLine();
        if (toUpperCase(s) == "BIG") {
            Vector<string> cubes(25);
            for (int i = 0; i < 25; i++) {
                cubes[i] = BIG_BOGGLE_CUBES[i];
            }
            rollCubes(cubes, character);
        }
        else {
            Vector<string> cubes(16);
            for (int i = 0; i < 16; i++) {
                cubes[i] = STANDARD_CUBES[i];
            }
            rollCubes(cubes, character);
        }   
    }

}


bool helperForIsValid(Grid<bool>& visited, Grid<char>& characters, string word, int row, int col, int index, Stack< pair<int, int> > &light) {
    if (index == word.length()) return true;


    for (int i = -1; i < 2; i++) {
        for (int j = -1; j < 2; j++) {

            int newRow = row + i;
            int newCol = col + j;

            if (newRow >= 0 && newRow < characters.numRows() &&
                newCol >= 0 && newCol < characters.numCols() &&
                !visited[newRow][newCol] &&
                characters[newRow][newCol] == word[index]) {
                pair<int, int> temp;
                temp.first = newRow;
                temp.second = newCol;
                light.push(temp);
                visited[newRow][newCol] = true;
                if (helperForIsValid(visited, characters, word, newRow, newCol, index + 1, light)) return true;
                visited[newRow][newCol] = false;
                light.pop();
            }
        }
    }

    return false;
}

bool isValid( Grid<char> &characters, string word, Stack< pair<int,int> > &light) {
    Grid<bool> visited(characters.numRows(), characters.numCols());
  
    for (int i = 0; i < characters.numRows(); i++) {
        for (int j = 0; j < characters.numCols(); j++) {
            if (characters[i][j] == word[0]) {

                pair<int, int> temp;
                temp.first = i;
                temp.second = j;
                light.push(temp);

                visited[i][j] = true;
                if(helperForIsValid(visited, characters, word, i, j, 1, light)) return true;
                visited[i][j] = false;
                light.pop();
            }
        }
    }
    return false;

}



void humanTurn(Grid<char> &character, Lexicon EnglishWord) {
    cout << "enter words that you can find " << endl;
    cout << "signal that you are finised by entering an empty line" << endl;

    Vector<string> humanWords;   
    Stack<pair<int, int> > light;
    string word = getLine("Enter word: ");
    word = toUpperCase(word);
    while (word.size() != 0) {
        while (!light.isEmpty()) {
            pair<int, int> bla = light.top();
            light.pop();
            highlightCube(bla.first, bla.second, false);
        }
        
        if (word.size() < 4) {
            cout << "That word doesn't meet the minimum word length." << endl;

            word = getLine("Enter word: ");
            word = toUpperCase(word);

            continue;
        }else if (!EnglishWord.contains(word)) {
            cout << "this is not a real word" << endl;
            word = getLine("Enter word: ");
            word = toUpperCase(word);

            continue;
        }

        if (isValid(character, word, light)) {
            auto it = find(humanWords.begin(), humanWords.end(), word);
            if (it == humanWords.end()) {
                humanWords.push_back(word);
                recordWordForPlayer(word, HUMAN);
                Stack< pair<int, int> > copy = light;
                while (!copy.isEmpty()) {
                    pair<int, int> bla = copy.top();
                    copy.pop();
                    highlightCube(bla.first, bla.second, true);
                }
            }
            else {
                cout << "you've already guessed that" << endl;
            }
        }else {
            cout << "word is not valid" << endl;
        }


        word = getLine("Enter word: ");
        word = toUpperCase(word);


    }
   
}

void helperForComputer(Grid<char>& characters, Lexicon EnglishWord, Set<string> &computerWords, Grid<bool> &visited, string currWord, int row, int col) {
    if (EnglishWord.contains(currWord) && currWord.length() >= 4) computerWords.add(currWord);
    for (int i = -1; i < 2; i++) {
        for (int j = -1; j < 2; j++) {

            int newRow = row + i;
            int newCol = col + j;

            if (newRow >= 0 && newRow < characters.numRows() &&
                newCol >= 0 && newCol < characters.numCols() &&
                !visited[newRow][newCol]) {
                currWord += characters[newRow][newCol];
                if (!EnglishWord.containsPrefix(currWord)) {
                    currWord.pop_back();
                    continue;
                }
                visited[newRow][newCol] = true;
                helperForComputer(characters, EnglishWord, computerWords, visited, currWord, newRow, newCol);
                currWord.pop_back();
                visited[newRow][newCol] = false;
            }
        }
    }
}

void computerTurn (Grid<char> &characters, Lexicon EnglishWord) {
    Set<string> computerWords;
    Grid<bool> visited(characters.numRows(), characters.numCols()); 
  
    
    for (int i = 0; i < characters.numRows(); i++) {
        for (int j = 0; j < characters.numCols(); j++) {
            visited[i][j] = true;
            helperForComputer(characters, EnglishWord, computerWords, visited, string("") + characters[i][j], i, j);
            visited[i][j] = false;
        }
    
    }

    for (auto i : computerWords) {
        recordWordForPlayer(i, COMPUTER);
    }

}

int main() {
    GWindow gw(BOGGLE_WINDOW_WIDTH, BOGGLE_WINDOW_HEIGHT);
    initGBoggle(gw);
    welcome();
    giveInstructions();
    bool wantToContinue = true;
        while (wantToContinue) {
            Lexicon EnglishWord("EnglishWords.dat");
            Grid<char> character;
            drawTable(character);

            humanTurn(character, EnglishWord);
            computerTurn(character, EnglishWord);

            cout << "do you want to continues(if you do type yes)" << endl;
            string s = getLine("enter your answer:");
            s = toLowerCase(s);
            if (s != "yes") {
                wantToContinue = false;
            }
            else {
                cout << "goodbye" << endl;
            }
        }
    return 0;
}

/*
 * Function: welcome
 * Usage: welcome();
 * -----------------
 * Print out a cheery welcome message.
 */

void welcome() {
    cout << "Welcome!  You're about to play an intense game ";
    cout << "of mind-numbing Boggle.  The good news is that ";
    cout << "you might improve your vocabulary a bit.  The ";
    cout << "bad news is that you're probably going to lose ";
    cout << "miserably to this little dictionary-toting hunk ";
    cout << "of silicon.  If only YOU had a gig of RAM..." << endl << endl;
}

/*
 * Function: giveInstructions
 * Usage: giveInstructions();
 * --------------------------
 * Print out the instructions for the user.
 */

void giveInstructions() {
    cout << endl;
    cout << "The boggle board is a grid onto which I ";
    cout << "I will randomly distribute cubes. These ";
    cout << "6-sided cubes have letters rather than ";
    cout << "numbers on the faces, creating a grid of ";
    cout << "letters on which you try to form words. ";
    cout << "You go first, entering all the words you can ";
    cout << "find that are formed by tracing adjoining ";
    cout << "letters. Two letters adjoin if they are next ";
    cout << "to each other horizontally, vertically, or ";
    cout << "diagonally. A letter can only be used once ";
    cout << "in each word. Words must be at least four ";
    cout << "letters long and can be counted only once. ";
    cout << "You score points based on word length: a ";
    cout << "4-letter word is worth 1 point, 5-letters ";
    cout << "earn 2 points, and so on. After your puny ";
    cout << "brain is exhausted, I, the supercomputer, ";
    cout << "will find all the remaining words and double ";
    cout << "or triple your paltry score." << endl << endl;
    cout << "Hit return when you're ready...";
    getLine();
}
