// #include <iostream>
// #include <cstdlib>
// #include <ctime>
// #include <fstream>
// #include <limits>

// using namespace std;


// string MoveToString(int move){
//     switch(move){
//         case 1: return "Rock";
//         case 2: return "Paper";
//         case 3: return "Scissors";
//         default: return "Unknown";
//     }
// }

// int GetMove(int player){
//     int move;
//     while(true){
//         cout << "Player " << player << endl;
//         cout << "Enter your move (1=Rock, 2=Paper, 3=Scissors): ";
//         cin >> move;
//         if(move == 1 || move == 2 || move == 3)
//             return move;
//         else
//             cout << "Invalid Move! Please enter 1, 2, or 3.\n";
//     }
// }

// int GetNumRounds(){
//     int rounds;
//     while(true){
//         cout << "Enter number of rounds to play: ";
//         cin >> rounds;
//         if(rounds > 0)
//             return rounds;
//         else
//             cout << "Please enter a positive number.\n";
//     }
// }

// int CheckWinner(int p1,int p2){
//     if(p1 == p2) return 0;
//     else if( (p1==1 && p2==3) || (p1==2 && p2==1) || (p1==3 && p2==2) ) return 1;
//     else return 2;
// }

// void DisplayScore(int s1,int s2){
//     cout << "Score -> Player1: " << s1 << " | Player2/Computer/AI: " << s2 << endl;
// }

// void DisplayWinner(int s1,int s2){
//     if(s1 > s2) cout << "\nPlayer 1 Wins the Game\n";
//     else if(s2 > s1) cout << "\nPlayer 2/Computer/AI Wins the Game\n";
//     else cout << "\nGame Draw\n";
// }


// int Menu(){
//     int choice;
//     while(true){
//         cout << "\n===== ROCK PAPER SCISSORS =====\n";
//         cout << "1. Player vs Player\n";
//         cout << "2. Player vs Computer\n";
//         cout << "3. Player vs AI (Adaptive Learning)\n";
//         cout << "4. Exit\n";
//         cout << "Enter your choice: ";
//         cin >> choice;
//         if(choice >= 1 && choice <= 4) return choice;
//         else cout << "Invalid choice! Try again.\n";
//     }
// }


// void PlayerVSPlayer(){
//     int numRounds = GetNumRounds();
//     int p1Score=0, p2Score=0;

//     for(int round=1; round<=numRounds; round++){
//         cout << "\nRound " << round << endl;
//         int p1Move = GetMove(1);
//         int p2Move = GetMove(2);

//         cout << "Player 1 chose: " << MoveToString(p1Move) << endl;
//         cout << "Player 2 chose: " << MoveToString(p2Move) << endl;

//         int result = CheckWinner(p1Move,p2Move);
//         if(result==1){ p1Score++; cout << "Player 1 wins this round\n"; }
//         else if(result==2){ p2Score++; cout << "Player 2 wins this round\n"; }
//         else cout << "Draw\n";

//         DisplayScore(p1Score,p2Score);
//     }
//     DisplayWinner(p1Score,p2Score);
// }


// int GetComputerMove(){ return rand() % 3 + 1; }

// void PlayerVSComputer(){
//     int numRounds = GetNumRounds();
//     int playerScore=0, computerScore=0;

//     for(int round=1; round<=numRounds; round++){
//         cout << "\nRound " << round << endl;
//         int playerMove = GetMove(1);
//         int computerMove = GetComputerMove();

//         cout << "Player chose: " << MoveToString(playerMove) << endl;
//         cout << "Computer chose: " << MoveToString(computerMove) << endl;

//         int result = CheckWinner(playerMove, computerMove);
//         if(result==1){ playerScore++; cout << "Player wins this round\n"; }
//         else if(result==2){ computerScore++; cout << "Computer wins this round\n"; }
//         else cout << "Draw\n";

//         DisplayScore(playerScore,computerScore);
//     }
//     DisplayWinner(playerScore,computerScore);
// }


// void LoadAILearning(int &rockCount,int &paperCount,int &scissorCount){
//     ifstream infile("ai_learning.txt");
//     if (!infile.is_open()) {
//         rockCount = paperCount = scissorCount = 0;
//         return;
//     }
//     if (!(infile >> rockCount >> paperCount >> scissorCount)) {
//         rockCount = paperCount = scissorCount = 0;
//     }
// }

// void SaveAILearning(int rockCount,int paperCount,int scissorCount){
//     ofstream outfile("ai_learning.txt");
//     if (!outfile.is_open()) {
//         cerr << "Error: could not open ai_learning.txt for writing\n";
//         return;
//     }
//     outfile << rockCount << ' ' << paperCount << ' ' << scissorCount;
//     if (!outfile) {
//         cerr << "Error: write to ai_learning.txt failed\n";
//     }
// }



// int GetAIMove(int level,int rockCount,int paperCount,int scissorCount,int history[],int historyLength){
//     int aiMove;
//     switch(level){
//         case 1: // Easy: random
//             aiMove = rand()%3 + 1; break;

//         case 2: // Medium: frequency counting
//             if(rockCount >= paperCount && rockCount >= scissorCount) aiMove=2;
//             else if(paperCount >= rockCount && paperCount >= scissorCount) aiMove=3;
//             else aiMove=1;
//             break;

//         // case 3: // Hard: last move + bluff
//         //     if(historyLength>0){
//         //         int lastMove = history[historyLength-1];
//         //         if(rand()%5==0) aiMove = rand()%3+1; 
//         //         else{
//         //             if(lastMove==1) aiMove=2;
//         //             else if(lastMove==2) aiMove=3;
//         //             else aiMove=1;
//         //         }
//         //     } else aiMove = rand()%3+1;
//         //     break;

//         case 3: // Hard: First-Order Markov + bluff
//             if(historyLength >= 2){
//             int transition[4][4] = {0};

//             for(int i = 1; i < historyLength; i++){
//                 int prev = history[i - 1];
//                 int curr = history[i];
//                 transition[prev][curr]++;
//             }

//             int lastMove = history[historyLength - 1];

//             int r = transition[lastMove][1];
//             int p = transition[lastMove][2];
//             int s = transition[lastMove][3];

//             int total = r + p + s;
//             int predictedMove;

//             if(total > 0){
//                 int rnd = rand() % total;
//                 if(rnd < r) predictedMove = 1;
//                 else if(rnd < r + p) predictedMove = 2;
//                 else predictedMove = 3;
//             } else {
//                 predictedMove = rand()%3 + 1;
//             }

//             // Counter prediction
//             if(predictedMove == 1) aiMove = 2;
//             else if(predictedMove == 2) aiMove = 3;
//             else aiMove = 1;

            
//             if(rand()%5 == 0)
//                 aiMove = rand()%3 + 1;
//             }
//             else aiMove = rand()%3 + 1;
//         break;


//         // case 4: // Expert: last 3 moves + probability + occasional bluff
//         //     if(historyLength>=3){
//         //         int r=0,p=0,s=0;
//         //         for(int i=historyLength-3;i<historyLength;i++){
//         //             if(history[i]==1) r++;
//         //             else if(history[i]==2) p++;
//         //             else s++;
//         //         }
//         //         int total = r+p+s;
//         //         int rnd = rand()%total;
//         //         if(rnd<r) aiMove=2;
//         //         else if(rnd<r+p) aiMove=3;
//         //         else aiMove=1;
//         //         if(rand()%5==0) aiMove=rand()%3+1; 
//         //     } else aiMove=rand()%3+1;
//         //     break;

//         case 4: // Expert: Second-Order Markov + bluff
//             if(historyLength >= 3){
//             int transition[4][4][4] = {0};

//             // Build 2nd-order transition tensor
//             for(int i = 2; i < historyLength; i++){
//                 int prev1 = history[i - 2];
//                 int prev2 = history[i - 1];
//                 int curr  = history[i];
//                 transition[prev1][prev2][curr]++;
//             }

//             int last1 = history[historyLength - 2];
//             int last2 = history[historyLength - 1];

//             int r = transition[last1][last2][1];
//             int p = transition[last1][last2][2];
//             int s = transition[last1][last2][3];

//             int total = r + p + s;
//             int predictedMove;

//             if(total > 0){
//                 int rnd = rand() % total;
//                 if(rnd < r) predictedMove = 1;
//                 else if(rnd < r + p) predictedMove = 2;
//                 else predictedMove = 3;
//             } else {
//                 predictedMove = rand()%3 + 1;
//             }

//             // Counter prediction
//             if(predictedMove == 1) aiMove = 2;
//             else if(predictedMove == 2) aiMove = 3;
//             else aiMove = 1;

//             // 15% bluff (slightly less randomness at expert)
//             if(rand()%7 == 0)
//                 aiMove = rand()%3 + 1;
//             }
//             else aiMove = rand()%3 + 1;
//         break;


//         default: aiMove=rand()%3+1;
//     }


//     return aiMove;
// }

// void DisplayAIHistory(int round,int predictedMove,int actualMove){
//     cout << "Round " << round 
//          << " | AI predicted: " << MoveToString(predictedMove) 
//          << " | Player played: " << MoveToString(actualMove) << endl;
// }


// void PlayerVSAI(){
//     int numRounds = GetNumRounds();
//     int playerScore=0, aiScore=0;

//     // Choose AI level
//     int aiLevel;
//     cout << "\nChoose AI Level:\n1. Easy\n2. Medium\n3. Hard\n4. Expert\nEnter choice: ";
//     cin >> aiLevel;
//     if (!(cin.good() && aiLevel >= 1 && aiLevel <= 4)) {
//         cout << "Invalid AI level! Defaulting to Medium (2).\n";
//         cin.clear();
//         cin.ignore(numeric_limits<streamsize>::max(), '\n');
//         aiLevel = 2; // default
//     }

//     int rockCount=0,paperCount=0,scissorCount=0;
//     LoadAILearning(rockCount,paperCount,scissorCount);

//     int history[100], historyLength=0;

//  for(int round=1; round<=numRounds; round++){
//     cout << "\nRound " << round << endl;

//     int playerMove = GetMove(1);

//     // AI decides using OLD knowledge
//     int aiMove = GetAIMove(aiLevel,rockCount,paperCount,scissorCount,history,historyLength);
//     int predictedMove = aiMove;

//     cout << "Player chose: " << MoveToString(playerMove) << endl;
//     cout << "AI chose: " << MoveToString(aiMove) << endl;

//     DisplayAIHistory(round, predictedMove, playerMove);

//     int result = CheckWinner(playerMove, aiMove);

//     if(result==1){ playerScore++; cout << "Player wins this round\n"; }
//     else if(result==2){ aiScore++; cout << "AI wins this round\n"; }
//     else cout << "Draw\n";

//     DisplayScore(playerScore,aiScore);

//     // Learning happens AFTER round
//     if (historyLength < 100) {
//         history[historyLength++] = playerMove;
//     }

//     if(playerMove==1) rockCount++;
//     else if(playerMove==2) paperCount++;
//     else scissorCount++;
// }

//     DisplayWinner(playerScore,aiScore);
//     SaveAILearning(rockCount,paperCount,scissorCount);
// }

// // ================= MAIN =================
// int main(){
//     srand(time(0)); 

//     while(true){
//         int choice = Menu();
//         if(choice==1) PlayerVSPlayer();
//         else if(choice==2) PlayerVSComputer();
//         else if(choice==3) PlayerVSAI();
//         else { cout << "Exiting Game...\n"; break; }
//     }

//     return 0;
// }



















#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include <limits>

using namespace std;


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

string MoveToString(int move){
    switch(move){
        case 1: return "Rock";
        case 2: return "Paper";
        case 3: return "Scissors";
        default: return "Unknown";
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
    else cout << "\nGame Draw\n";
}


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


void LoadAILearning(int &rockCount,int &paperCount,int &scissorCount){
    ifstream infile("ai_learning.txt");
    if (!infile.is_open()) { rockCount = paperCount = scissorCount = 0; return; }
    if (!(infile >> rockCount >> paperCount >> scissorCount)) rockCount = paperCount = scissorCount = 0;
}

void SaveAILearning(int rockCount,int paperCount,int scissorCount){
    ofstream outfile("ai_learning.txt");
    if (!outfile.is_open()) { cerr << "Error: cannot write ai_learning.txt\n"; return; }
    outfile << rockCount << ' ' << paperCount << ' ' << scissorCount;
}


int GetAIMove(int level,int rockCount,int paperCount,int scissorCount,int history[],int historyLength){
    int aiMove;
    switch(level){
        case 1: // Easy
            aiMove = rand()%3 + 1; break;

        case 2: // Medium (Frequency counting)
            if(rockCount >= paperCount && rockCount >= scissorCount) aiMove=2;
            else if(paperCount >= rockCount && paperCount >= scissorCount) aiMove=3;
            else aiMove=1;
            break;

        case 3: // Hard: First-order Markov + occasional bluff
            if(historyLength >= 2){
                int transition[4][4] = {0};
                for(int i=1;i<historyLength;i++){
                    int prev = history[i-1], curr = history[i];
                    transition[prev][curr]++;
                }
                int lastMove = history[historyLength-1];
                int r = transition[lastMove][1];
                int p = transition[lastMove][2];
                int s = transition[lastMove][3];
                int total = r+p+s;
                int predicted;
                if(total>0){
                    int rnd = rand()%total;
                    if(rnd<r) predicted=1;
                    else if(rnd<r+p) predicted=2;
                    else predicted=3;
                } else predicted=rand()%3+1;
                // counter predicted
                aiMove = (predicted==1)?2:(predicted==2?3:1);
                if(rand()%5==0) aiMove=rand()%3+1; // bluff
            } else aiMove=rand()%3+1;
            break;

        case 4: // Expert: Second-order Markov + bluff
            if(historyLength >= 3){
                int transition[4][4][4] = {0};
                for(int i=2;i<historyLength;i++){
                    int prev1=history[i-2], prev2=history[i-1], curr=history[i];
                    transition[prev1][prev2][curr]++;
                }
                int last1 = history[historyLength-2], last2 = history[historyLength-1];
                int r = transition[last1][last2][1];
                int p = transition[last1][last2][2];
                int s = transition[last1][last2][3];
                int total = r+p+s;
                int predicted;
                if(total>0){
                    int rnd = rand()%total;
                    if(rnd<r) predicted=1;
                    else if(rnd<r+p) predicted=2;
                    else predicted=3;
                } else predicted=rand()%3+1;
                aiMove = (predicted==1)?2:(predicted==2?3:1);
                if(rand()%7==0) aiMove=rand()%3+1; // 15% bluff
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


void PlayerVSAI(){
    int numRounds = GetNumRounds();
    int playerScore=0, aiScore=0;

    int aiLevel;
    cout << "\nChoose AI Level:\n1. Easy\n2. Medium\n3. Hard\n4. Expert\nEnter choice: ";
    cin >> aiLevel;
    if (!(cin.good() && aiLevel>=1 && aiLevel<=4)){
        cout << "Invalid AI level! Defaulting to Medium.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        aiLevel=2;
    }

    int rockCount=0, paperCount=0, scissorCount=0;
    LoadAILearning(rockCount,paperCount,scissorCount);

    int history[100], historyLength=0;

    for(int round=1; round<=numRounds; round++){
        cout << "\nRound " << round << endl;
        int playerMove = GetMove(1);

        // AI predicts before seeing player
        int aiMove = GetAIMove(aiLevel,rockCount,paperCount,scissorCount,history,historyLength);
        int predictedMove = (aiLevel>=3)?((aiMove==1)?3:(aiMove==2?1:2)):aiMove;

        cout << "Player chose: " << MoveToString(playerMove) << endl;
        cout << "AI chose: " << MoveToString(aiMove) << endl;
        DisplayAIHistory(round,predictedMove,playerMove);

        int result = CheckWinner(playerMove, aiMove);
        if(result==1){ playerScore++; cout << "Player wins this round\n"; }
        else if(result==2){ aiScore++; cout << "AI wins this round\n"; }
        else cout << "Draw\n";

        DisplayScore(playerScore,aiScore);

        // Learning AFTER round
        if(historyLength<100) history[historyLength++] = playerMove;
        if(playerMove==1) rockCount++;
        else if(playerMove==2) paperCount++;
        else scissorCount++;
    }

    DisplayWinner(playerScore,aiScore);
    SaveAILearning(rockCount,paperCount,scissorCount);
}

int main(){
    srand(static_cast<unsigned int>(time(0))); // warning-free

    while(true){
        int choice = Menu();
        if(choice==1) PlayerVSPlayer();
        else if(choice==2) PlayerVSComputer();
        else if(choice==3) PlayerVSAI();
        else { cout << "Exiting Game...\n"; break; }
    }

    return 0;
}
