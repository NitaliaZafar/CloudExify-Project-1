// CloudExify C++ Internship — Month 1, Project 1
// Number Guessing Game

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>   // for rand() and srand()
#include <ctime>     // for time()

using namespace std;


//FUNCTIONS FOR SAVING/LOADING THE BEST SCORE

int loadBestScore() {
    ifstream file("bestscore.txt");
    int score = 0;

    if (file.is_open()) {
        file >> score;
        file.close();
    }

    return score;
}

// Saves the new score ONLY if it is better than the old one.
void saveBestScore(int newScore) {
    int oldScore = loadBestScore();

    if (oldScore == 0 || newScore < oldScore) {
        ofstream file("bestscore.txt");
        file << newScore;
        file.close();
        cout << "New best score: " << newScore << " attempts!" << endl;
    }
}

//FUNCTIONS FOR THE TOP 3 SCORES (BONUS)
// Slot 1 = best score, Slot 2 = second best, Slot 3 = third best.


string name1 = "", name2 = "", name3 = "";
int score1 = 0, score2 = 0, score3 = 0;

// Loads the top 3 scores from "topscores.txt"
void loadTopScores() {
    ifstream file("topscores.txt");

    if (file.is_open()) {
        file >> name1 >> score1;
        file >> name2 >> score2;
        file >> name3 >> score3;
        file.close();
    }
}

// Saves the top 3 scores to "topscores.txt"
void saveTopScores() {
    ofstream file("topscores.txt");

    if (score1 > 0) file << name1 << " " << score1 << endl;
    if (score2 > 0) file << name2 << " " << score2 << endl;
    if (score3 > 0) file << name3 << " " << score3 << endl;

    file.close();
}

void updateTopScores(string playerName, int attempts) {

    if (score1 == 0 || attempts < score1) {
        name3 = name2; score3 = score2;
        name2 = name1; score2 = score1;
        name1 = playerName; score1 = attempts;
    }
    
    else if (score2 == 0 || attempts < score2) {
        name3 = name2; score3 = score2;
        name2 = playerName; score2 = attempts;
    }

    else if (score3 == 0 || attempts < score3) {
        name3 = playerName; score3 = attempts;
    }

    saveTopScores();
}

// Prints the top 3 scores to the screen
void printTopScores() {
    cout << "\n--- TOP 3 SCORES ---" << endl;

    if (score1 == 0) {
        cout << "No scores recorded yet." << endl;
        return;
    }

    if (score1 > 0) cout << "1. " << name1 << " - " << score1 << " attempts" << endl;
    if (score2 > 0) cout << "2. " << name2 << " - " << score2 << " attempts" << endl;
    if (score3 > 0) cout << "3. " << name3 << " - " << score3 << " attempts" << endl;
}


//FUNCTIONS FOR WIN/LOSS STATS (BONUS)

int totalWins = 0;
int totalLosses = 0;

void loadStats() {
    ifstream file("stats.txt");
    if (file.is_open()) {
        file >> totalWins >> totalLosses;
        file.close();
    }
}

void saveStats() {
    ofstream file("stats.txt");
    file << totalWins << " " << totalLosses;
    file.close();
}


//DIFFICULTY SELECTION

int getRange() {
    int choice;

    cout << "\nChoose difficulty:" << endl;
    cout << "1. Easy   (1 - 50)"  << endl;
    cout << "2. Medium (1 - 100)" << endl;
    cout << "3. Hard   (1 - 200)" << endl;
    cout << "Enter choice (1-3): ";
    cin >> choice;

    if (choice == 1) return 50;
    if (choice == 3) return 200;
    return 100; // anything else = Medium (default)
}

int getMaxAttempts(int maxNumber) {
    if (maxNumber == 50)  return 5;   // Easy
    if (maxNumber == 200) return 10;  // Hard
    return 7;                        // Medium
}

//THE MAIN GAME ROUND


int playGame(int maxNumber, int maxAttempts) {
    int secret = (rand() % maxNumber) + 1; // random number from 1 to maxNumber
    int guess;
    int attempts = 0;
    int lastDistance = -1; // used for the warmer/colder hint

    cout << "\nI picked a number between 1 and " << maxNumber << "." << endl;
    cout << "You have " << maxAttempts << " attempts. Good luck!" << endl;

    while (attempts < maxAttempts) {

        cout << "\nAttempt " << (attempts + 1) << "/" << maxAttempts
             << " — Your guess: ";
        cin >> guess;

        // Check if the guess is within the valid range
        if (guess < 1 || guess > maxNumber) {
            cout << "Please guess between 1 and " << maxNumber << "!" << endl;
            continue; // this guess does NOT count as an attempt
        }

        attempts = attempts + 1;

        if (guess < secret) {
            cout << "Too LOW! Try higher." << endl;
        }
        else if (guess > secret) {
            cout << "Too HIGH! Try lower." << endl;
        }
        else {
            cout << "\nCORRECT! The number was " << secret << "!" << endl;
            cout << "You got it in " << attempts << " attempts!" << endl;
            return attempts; // player WINS
        }

        // BONUS: Warmer / Colder hint
        int distance = secret - guess;
        if (distance < 0) {
            distance = -distance; // make it positive (like abs())
        }

        if (lastDistance != -1) {
            if (distance < lastDistance) {
                cout << "(You're getting WARMER)" << endl;
            }
            else if (distance > lastDistance) {
                cout << "(You're getting COLDER)" << endl;
            }
        }
        lastDistance = distance;
    }

    // If the loop ends, the player ran out of attempts
    cout << "\nOut of attempts! The number was " << secret << "." << endl;
    return -1; // player LOSES
}

//MAIN FUNCTION


int main() {
    srand((unsigned int) time(0)); // seed the random number generator ONCE

    cout << "================================" << endl;
    cout << "  CLOUDEXIFY NUMBER GUESS GAME  " << endl;
    cout << "================================" << endl;

    cout << "Enter your name: ";
    string playerName;
    getline(cin,playerName);

    // Load saved progress from previous times the game was played
    loadTopScores();
    loadStats();

    cout << "Best score so far: " << loadBestScore() << " attempts" << endl;
    printTopScores();

    char playAgain;

    do {
        int maxNumber   = getRange();
        int maxAttempts = getMaxAttempts(maxNumber);
        int result      = playGame(maxNumber, maxAttempts);

        if (result > 0) {
            // Player WON
            totalWins = totalWins + 1;
            saveBestScore(result);
            updateTopScores(playerName, result);
        }
        else {
            // Player LOST
            totalLosses = totalLosses + 1;
            cout << "Better luck next time, " << playerName << "!" << endl;
        }

        saveStats();

        cout << "\nRecord so far — Wins: " << totalWins
             << " | Losses: " << totalLosses << endl;

        cout << "\nPlay again? (y/n): ";
        cin >> playAgain;

    } while (playAgain == 'y' || playAgain == 'Y');

    cout << "\n--- FINAL STATS ---" << endl;
    cout << "Wins: " << totalWins << " | Losses: " << totalLosses << endl;
    printTopScores();

    cout << "\nThanks for playing, " << playerName << "! Goodbye!" << endl;

    return 0;
}
