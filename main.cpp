//-------------------------------------Hangman Project-------------------------------------------


#include <iostream>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include <cctype>
#include <stdexcept>
#include <algorithm>
using namespace std;

//Main Menu function

int main_menu ()

{

    string choice0 = "";

    while (choice0 != "1" && choice0 != "2")

    {
        cout<<"1. Play"<<endl;
        cout<<"2. Exit"<<endl;
        cout<<"Select your Choice: ";

        cin>>choice0;

        cout<<endl;

        if (choice0 != "1" && choice0 != "2")
            cout<<"Please enter 1 or 2!"<<endl<<endl;
    }

    if (choice0 == "2")
    {
        cout<<"Goodbye!"<<endl;
        exit(0);
    }

    return 0;

}


//Difficulty

int chooseDifficulty() 

{
    cout<<endl;

    string difficultyChoice = "";

    cout<<"-----------CHOOSE DIFFICULTY----------"<<endl<<endl;

    while (difficultyChoice != "1" && difficultyChoice != "2" && difficultyChoice != "3")

    {
        
        cout<<"1. Easy"<<endl;
        cout<<"2. Medium"<<endl;
        cout<<"3. Hard"<<endl<<endl;
        cout<<"Select your Choice: ";
        
        cin>>difficultyChoice;
        
        cout<<endl;

        if (difficultyChoice != "1" && difficultyChoice != "2" && difficultyChoice != "3")
            cout << "Please enter 1, 2, or 3!" << endl << endl;
    }

    int difficulty = stoi(difficultyChoice);

    return difficulty;

}

//Words

string chooseWord(int difficulty)

{
    vector<string> easy = {"code", "loop", "array"};
    vector<string> medium = {"pointer", "boolean", "integer"};
    vector<string> hard = {"algorithm", "polymorphism", "inheritance"};

    vector<string> words;

    if (difficulty == 1)
    {
        words = easy;
    }
    else if (difficulty == 2)
    {
        words = medium;
    }
    else if (difficulty == 3)
    {
        words = hard;
    }
    else
    {
        return "";
    }

    int randomIndex = rand() % words.size();

    return words[randomIndex];

}

//Lives

void displayLives(int lives)

{
    string hangman[6] = {"", "O", "O-", "O-<", "O-<-", "O-<-<"};

    cout<<"Lives: "<<lives<<endl;
    cout<<hangman[lives]<<endl;

}

//Subtract Lives

void loseLife(int *p)

{
    (*p)--;
}

//Checking guess

bool checkGuess(string word, char guess)

{
    for (int i = 0; i < word.length(); i++)
    {
        if (word[i] == guess)
        {
            return true;
        }
    }
    return false;

}

//Score Calculation

int calculateScore(int* lives, int* difficulty)

{

    int points[3] = {100, 200, 300};

    int score = *(lives) * points[*difficulty - 1];

    return score;

}

//Player Information

class Player

{
public:

    string name;
    int score;

    Player(string playerName, int playerScore)
    {
        name = playerName;
        score = playerScore;
    }
};

//Compare Scores

bool compareScores(Player a, Player b)

{
    return a.score > b.score;
}

//Leaderboard

vector<Player> board = {
    {"Nate", 999999},
    {"Kevin", 850000}
};

void leaderboard()

{
    sort(board.begin(), board.end(), compareScores);

    cout<<"--------------------LEADERBOARD--------------------"<<endl<<endl;

    for (int i = 0; i < board.size(); i++)
    {
        cout<<i + 1<<". "<<board[i].name<<" - "<<board[i].score<<endl;
    }

    cout<<endl;
    cout<<"---------------------------------------------------"<<endl<<endl;

}

//Gameplay

void gameplay(string word, int difficulty)

{
    int lives = 5;
    char guess;
    string input;
    string guessWord = "";
    string hiddenWord = "";
    string guessedLetters = "";
    string playerName = "";

    for (int i = 0; i < word.length(); i++)
    {
        hiddenWord += "_";
    }

    while (lives > 0 && hiddenWord != word)
    {

        cout<<"----------------------HANGMAN---------------------"<<endl<<endl;

        displayLives(lives);

        cout << "Word: " << hiddenWord << endl << endl;
        cout << "1. Guess word"<<endl;
        cout<<"2. Return to Main Menu"<<endl<<endl;
        cout << "Guessed letters: " << guessedLetters << endl;
        cout << "Guess a letter: ";
        cin >> input;
        cout << endl;

        try
        {
            if (input.length() != 1)
            {
                throw invalid_argument("Please enter only one letter!");
            }

            if (!isalpha(input[0]) && input != "1" && input != "2")
            {
                throw invalid_argument("Please enter a valid letter!");
            }
        }
        catch (const invalid_argument& error)
        {
            cout<<error.what()<<endl<<endl;
            continue;
        }

        guess = input[0];

        if (guess == '2')
        {
            return;
        }

        if (guess == '1')
        {
            cout<<"Guess the word: ";
            cin>>guessWord;

            for (int i = 0; i < guessWord.length(); i++)
            {
                guessWord[i] = tolower(guessWord[i]);
            }

            if (guessWord == word)
            {
                hiddenWord = word;
            }
            else
            {
                lives = 0;
            }
            continue;
        }

        guess = tolower(guess);

        bool alreadyGuessed = false;

        for (int i = 0; i < guessedLetters.length(); i++)
        {
            if (guessedLetters[i] == guess)
            {
                alreadyGuessed = true;
            }
        }

        if (alreadyGuessed == true)
        {
            cout << "You already guessed that letter!" << endl << endl;
            continue;
        }

        guessedLetters += guess;

        if (checkGuess(word, guess))
        {
            cout << "Correct!" << endl;

            for (int i = 0; i < word.length(); i++)
            {
                if (word[i] == guess)
                {
                    hiddenWord[i] = guess;
                }
            }
        }
        else
        {
            loseLife(&lives);
            cout << "Incorrect!" << endl;
        }

        cout << endl;
    }

    cout<<"=================================================="<<endl<<endl;

    if (hiddenWord == word)
    {
        cout<<"Congratulations! YOU WON! :)"<<endl<<endl;
        cout<<"The word was: "<<word<<endl<<endl;

        int score = calculateScore(&lives, &difficulty);

        cout<<"SCORE: "<<score<<endl<<endl;

        cout<<"Enter player name: ";
        cin>>playerName;

        board.push_back({playerName, score});
    }
    else
    {
        cout<<"GAME OVER! You Lost. :("<<endl<<endl;
        cout<<"The word was: "<<word<<endl<<endl;
        cout<<"SCORE: 0"<<endl<<endl;
    }

}

//Rules

void displayRules()

{
    string confirmation = "";

    cout<<"======================================================="<<endl;
    cout<<"                        HANGMAN                        "<<endl;
    cout<<"======================================================="<<endl<<endl;

    cout<<"-------------------------RULES-------------------------"<<endl<<endl;

    cout<<"1. Your selection of difficulty determines the"<<endl;
    cout<<"   length of the word you recieve."<<endl<<endl;

    cout<<"2. Do not guess the word, when it says to guess a letter."<<endl<<endl;

    cout<<"3. If the letter guessed is correct it will display it"<<endl;
    cout<<"   above, along with your previous guesses."<<endl<<endl;

    cout<<"4. If you would like to guess the word, select option 1"<<endl;
    cout<<"   while playing."<<endl<<endl;

    cout<<"-------------------------------------------------------"<<endl<<endl;

    while (confirmation != "1" && confirmation != "2")
    {
        cout<<"1. Accept and Continue"<<endl;
        cout<<"2. Exit"<<endl;
        cout<<"Select your Choice: ";

        cin>>confirmation;

        cout<<endl;

        if (confirmation != "1" && confirmation != "2")
            cout<<"Please enter 1 or 2!"<<endl<<endl;
    }

    if (confirmation == "2")
    {
        cout<<"Goodbye!"<<endl;
        exit(0);
    }

}

//Main code

int main()

{
    srand(time(0));

    displayRules();

    while (true)
    {
        cout<<"======================================================="<<endl;
        cout<<"                        HANGMAN                        "<<endl;
        cout<<"======================================================="<<endl<<endl;

        leaderboard();

        main_menu();

        int difficulty = chooseDifficulty();
        string word = chooseWord(difficulty);

        gameplay(word, difficulty);

        cout<<"Returning to Main Menu..."<<endl<<endl;
    }

    return 0;

}