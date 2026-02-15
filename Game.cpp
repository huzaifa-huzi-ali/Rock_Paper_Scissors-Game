#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>

using namespace std;

// ================= HELPER FUNCTIONS =================
string MoveToString(int move){
    switch(move){
        case 1: return "Rock";
        case 2: return "Paper";
        case 3: return "Scissors";
        default: return "Unknown";
    }
}

int GetMove(int player){
    int move;
    while(true){
        cout << "Player " << player << endl;
        cout << "Enter your move (1=Rock, 2=Paper, 3=Scissors): ";
        cin >> move;
        if(move == 1 || move == 2 || move == 3)
            return move;
        else
            cout << "Invalid Move! Please enter 1, 2, or 3.\n";
    }
}

int GetNumRounds(){
    int rounds;
    while(true){
        cout << "Enter number of rounds to play: ";
        cin >> rounds;
        if(rounds > 0)
            return rounds;
        else
            cout << "Please enter a positive number.\n";
    }
}

int CheckWinner(int p1,int p2){
    if(p1 == p2) return 0;
    else if( (p1==1 && p2==3) || (p1==2 && p2==1) || (p1==3 && p2==2) ) return 1;
    else return 2;
}

void DisplayScore(int s1,int s2){
    cout << "Score -> Player1: " << s1 << " | Player2/Computer/AI: " << s2 << endl;
}

void DisplayWinner(int s1,int s2){
    if(s1 > s2) cout << "\nPlayer 1 Wins the Game\n";
    else if(s2 > s1) cout << "\nPlayer 2/Computer/AI Wins the Game\n";
    else cout << "\nGame Draw 🤝\n";
}

// ================= MENU =================
int Menu(){
    int choice;
    while(true){
        cout << "\n===== ROCK PAPER SCISSORS =====\n";
        cout << "1. Player vs Player\n";
        cout << "2. Player vs Computer\n";
        cout << "3. Player vs AI (Adaptive Learning)\n";
        cout << "4. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;
        if(choice >= 1 && choice <= 4) return choice;
        else cout << "Invalid choice! Try again.\n";
    }
}

// ================= PLAYER VS PLAYER =================
void PlayerVSPlayer(){
    int numRounds = GetNumRounds();
    int p1Score=0, p2Score=0;

    for(int round=1; round<=numRounds; round++){
        cout << "\nRound " << round << endl;
        int p1Move = GetMove(1);
        int p2Move = GetMove(2);

        cout << "Player 1 chose: " << MoveToString(p1Move) << endl;
        cout << "Player 2 chose: " << MoveToString(p2Move) << endl;

        int result = CheckWinner(p1Move,p2Move);
        if(result==1){ p1Score++; cout << "Player 1 wins this round\n"; }
        else if(result==2){ p2Score++; cout << "Player 2 wins this round\n"; }
        else cout << "Draw\n";

        DisplayScore(p1Score,p2Score);
    }
    DisplayWinner(p1Score,p2Score);
}

// ================= PLAYER VS COMPUTER =================
int GetComputerMove(){ return rand() % 3 + 1; }

void PlayerVSComputer(){
    int numRounds = GetNumRounds();
    int playerScore=0, computerScore=0;

    for(int round=1; round<=numRounds; round++){
        cout << "\nRound " << round << endl;
        int playerMove = GetMove(1);
        int computerMove = GetComputerMove();

        cout << "Player chose: " << MoveToString(playerMove) << endl;
        cout << "Computer chose: " << MoveToString(computerMove) << endl;

        int result = CheckWinner(playerMove, computerMove);
        if(result==1){ playerScore++; cout << "Player wins this round\n"; }
        else if(result==2){ computerScore++; cout << "Computer wins this round\n"; }
        else cout << "Draw\n";

        DisplayScore(playerScore,computerScore);
    }
    DisplayWinner(playerScore,computerScore);
}

// ================= AI LEARNING FILE =================
void LoadAILearning(int &rockCount,int &paperCount,int &scissorCount){
    ifstream infile("ai_learning.txt");
    if(infile){ infile >> rockCount >> paperCount >> scissorCount; }
    infile.close();
}

void SaveAILearning(int rockCount,int paperCount,int scissorCount){
    ofstream outfile("ai_learning.txt");
    outfile << rockCount << " " << paperCount << " " << scissorCount;
    outfile.close();
}

// ================= AI MOVE =================
int GetAIMove(int level,int rockCount,int paperCount,int scissorCount,int history[],int historyLength){
    int aiMove;
    switch(level){
        case 1: // Easy: random
            aiMove = rand()%3 + 1; break;

        case 2: // Medium: frequency counting
            if(rockCount >= paperCount && rockCount >= scissorCount) aiMove=2;
            else if(paperCount >= rockCount && paperCount >= scissorCount) aiMove=3;
            else aiMove=1;
            break;

        case 3: // Hard: last move + bluff
            if(historyLength>0){
                int lastMove = history[historyLength-1];
                if(rand()%5==0) aiMove = rand()%3+1; // bluff 20%
                else{
                    if(lastMove==1) aiMove=2;
                    else if(lastMove==2) aiMove=3;
                    else aiMove=1;
                }
            } else aiMove = rand()%3+1;
            break;

        case 4: // Expert: last 3 moves + probability + occasional bluff
            if(historyLength>=3){
                int r=0,p=0,s=0;
                for(int i=historyLength-3;i<historyLength;i++){
                    if(history[i]==1) r++;
                    else if(history[i]==2) p++;
                    else s++;
                }
                int total = r+p+s;
                int rnd = rand()%total;
                if(rnd<r) aiMove=2;
                else if(rnd<r+p) aiMove=3;
                else aiMove=1;
                if(rand()%5==0) aiMove=rand()%3+1; // bluff 20%
            } else aiMove=rand()%3+1;
            break;

        default: aiMove=rand()%3+1;
    }
    return aiMove;
}

void DisplayAIHistory(int round,int predictedMove,int actualMove){
    cout << "Round " << round 
         << " | AI predicted: " << MoveToString(predictedMove) 
         << " | Player played: " << MoveToString(actualMove) << endl;
}

// ================= PLAYER VS AI =================
void PlayerVSAI(){
    int numRounds = GetNumRounds();
    int playerScore=0, aiScore=0;

    // Choose AI level
    int aiLevel;
    cout << "\nChoose AI Level:\n1. Easy\n2. Medium\n3. Hard\n4. Expert\nEnter choice: ";
    cin >> aiLevel;
    if(aiLevel<1 || aiLevel>4) aiLevel=2; // default Medium

    int rockCount=0,paperCount=0,scissorCount=0;
    LoadAILearning(rockCount,paperCount,scissorCount);

    int history[100], historyLength=0;

    for(int round=1; round<=numRounds; round++){
        cout << "\nRound " << round << endl;
        int playerMove = GetMove(1);

        // AI prediction before seeing player move
        int predictedMove = GetAIMove(aiLevel,rockCount,paperCount,scissorCount,history,historyLength);

        // Track history
        history[historyLength++] = playerMove;
        if(playerMove==1) rockCount++;
        else if(playerMove==2) paperCount++;
        else scissorCount++;

        // AI actual move
        int aiMove = GetAIMove(aiLevel,rockCount,paperCount,scissorCount,history,historyLength);

        cout << "Player chose: " << MoveToString(playerMove) << endl;
        cout << "AI chose: " << MoveToString(aiMove) << endl;

        // Display prediction history
        DisplayAIHistory(round, predictedMove, playerMove);

        int result = CheckWinner(playerMove, aiMove);
        if(result==1){ playerScore++; cout << "Player wins this round\n"; }
        else if(result==2){ aiScore++; cout << "AI wins this round\n"; }
        else cout << "Draw\n";

        DisplayScore(playerScore,aiScore);
    }

    SaveAILearning(rockCount,paperCount,scissorCount);
    DisplayWinner(playerScore,aiScore);
}

// ================= MAIN =================
int main(){
    srand(time(0)); // seed random

    while(true){
        int choice = Menu();
        if(choice==1) PlayerVSPlayer();
        else if(choice==2) PlayerVSComputer();
        else if(choice==3) PlayerVSAI();
        else { cout << "Exiting Game...\n"; break; }
    }

    return 0;
}
