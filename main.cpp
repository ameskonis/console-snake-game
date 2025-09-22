#include <iostream>
#include <conio.h>
#include <chrono>
#include <cstdlib>
#include <thread>
#include <vector>
#include <algorithm>
#include <windows.h>

using namespace std;

class game{
private:
    int SIZE=10;
    int DELAY=200;
    vector<pair<int,int>> snake;
    bool notLost=true;
    bool hasEaten=false;
    pair<int,int> apple;
    char direction=' ';

public:
    void clearScreen() {
        HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
        COORD coord = {0, 0};
        SetConsoleCursorPosition(hOut, coord);
    }
    void renderBoard(){//renders one frame of game board
        clearScreen();
        string frame;
        frame.reserve(SIZE*SIZE*2+SIZE);
        for (int y = 0; y < SIZE; y++) {
            for (int x = 0; x < SIZE; x++) {
                if (apple.first == x && apple.second == y) {
                    frame+=  "\x1b[31m#\x1b[0m "; // apple
                } else if (snake.front().first == x && snake.front().second == y) {
                    frame+=  "\x1b[32m@\x1b[0m "; // head
                } else {
                    bool mark = false;
                    for (size_t i = 1; i < snake.size(); i++) { // start at 1 to skip head
                        if (snake[i].first == x && snake[i].second == y) {
                            mark = true;
                            break;
                        }
                    }
                    frame+= mark ? "\x1b[32mo\x1b[0m " : "- "; // body
                }
            }
            frame+= "\n";
        }
        cout<<frame;
        this_thread::sleep_for(chrono::milliseconds(DELAY));
    };

    void getInput(){//gets inputs to move snake and stops snake being able to do an instant 180
        char oldd=direction;
        if (_kbhit()) {
            char tempDirection = _getch();
            if ((tempDirection == 'w' || tempDirection == 'a' || tempDirection == 's' || tempDirection == 'd') && !isOpposite(tempDirection,oldd)){
                direction = tempDirection;
            }
        }
    };

    bool isOpposite(char dir1, char dir2){ //extra function to check if inputs are opposite
        return (dir1 == 'w' && dir2 == 's') ||
               (dir1 == 's' && dir2 == 'w') ||
               (dir1 == 'a' && dir2 == 'd') ||
               (dir1 == 'd' && dir2 == 'a');
    };

    void moveSnake(){ //moves the snake and makes it grow if snake eats an apple
        if (direction==' ')return;
        if (snake.front().first==apple.first && snake.front().second==apple.second) {
            hasEaten=true;
        }
        if (!hasEaten) snake.pop_back();
        pair<int,int> head = snake.front();
        pair<int,int> newHead = head;
        if (direction == 'w') newHead.second -= 1; // up
        else if (direction == 's') newHead.second += 1; // down
        else if (direction == 'a') newHead.first -= 1; // left
        else if (direction == 'd') newHead.first += 1; // right
        snake.insert(snake.begin(), newHead);
        if (hasEaten) {
            if (snake.size() < SIZE*SIZE) {
                generateApple();
                hasEaten=false;
            }
        }
    };

    void generateApple(){ //generates an apple and makes sure to not spawn it on the snake
        bool noApple=true;
        while (noApple) {
            apple={rand()%SIZE, rand()%SIZE};
            if (count(snake.begin(), snake.end(), apple) == 0) {
                noApple=false;
            }
        }
    };

    void checkifLost(){ //checks if snake crashes into itself or the board boarders
        pair<int,int> head = snake.front();
        for (size_t i = 1; i < snake.size(); i++) {
            if (snake[i] == head) {
                notLost=false;
                return;
            }
        }
        if (snake.front().first >=0 && snake.front().first < SIZE &&
            snake.front().second >= 0 && snake.front().second < SIZE)return;
        notLost=false;
    };

    void runGame(){ // main gameloop
        system("cls");
        direction=' ';
        notLost=true;
        createSnake();
        srand(time(0));
        generateApple();
        while (notLost) {
            renderBoard();
            getInput();
            moveSnake();
            checkifLost();
        }
        renderEndScreen();
    };
    void renderEndScreen(){ //renders the end screen
        system("cls");
        int selected=0;
        char input=' ';
        while (true) {
            clearScreen();
            if (snake.size()>=SIZE*SIZE) {
                cout<<"\n  ======================"
                      "\n        You win!!!"
                      "\n  ======================\n";
                cout<<"\n Score:"<< snake.size()-3<<"\n";
            }
            else {
                cout<<"\n  ======================"
                      "\n       you lose!!!"
                      "\n  ======================\n";
                cout<<"\n        Score:"<< snake.size()-3<<"\n";
            }
            vector<string> options = { "Restart", "Menu", "Exit" };
            cout << "Select option (a/d to move, Enter to confirm):\n\n";
            for (int i = 0; i < options.size(); i++) {
                if (i == selected) {
                    cout << "  (" << options[i] << ")   "; // selected with ()
                } else {
                    cout << "   " << options[i] << "   "; // not selected
                }
            }
            input=' ';
            input = _getch();
            if (input=='a'&& selected>0) selected=selected-1;
            else if (input=='d'&& selected<2)selected=selected+1;
            else if (input=='\r') {
                break;
            }
        }
        if (selected==0)runGame();
        if (selected==1)renderMenu();
        if (selected==2)return;
    };

    void createSnake() { // after a difficulty is selected creates a snake so it spawns in the middle of the board
        snake= {{SIZE/2,SIZE/2},{SIZE/2,SIZE/2 +1}, {SIZE/2,SIZE/2 +2}};
    };

    void renderMenu(){ // renders the menu/difficulty select screen
        system("cls");
        char input = ' ';
        int selected=0;
        while (true) {
            clearScreen();
            vector<string> options = { "Easy", "Medium", "Hard" };
            cout<<  " \x1b[32m"
                    "   --..,_                     _,.--.\n"
                    "       `'.'.                .'`__ o  `;--<   \n"
                    "          '.'.            .'.'`  '---'`  `\n"
                    "            '.`'--....--'`.' \n"
                    "              `'--....--'` \x1b[0m \n";
            cout << "         =====================\n";
            cout << "               SNAKE GAME      \n";
            cout << "         =====================\n\n";
            cout << "Select Difficulty (a/d to move, Enter to confirm):\n\n";
            for (int i = 0; i < options.size(); i++) {
                if (i == selected) {
                    cout << "  (" << options[i] << ")   "; // selected with ()
                } else {
                    cout << "   " << options[i] << "   "; // not selected
                }
            }
            input=' ';
            input = _getch();
            if (input=='a'&& selected>0) selected=selected-1;
            else if (input=='d'&& selected<2)selected=selected+1;
            else if (input=='\r') {
                break;
            }
        }
        if (selected==0) {
            SIZE=10;
            DELAY=300;
        }
        if (selected==1) {
            SIZE=15;
            DELAY=200;
        }
        if (selected==2) {
            SIZE=20;
            DELAY=100;
        }
        runGame();
    };
};
int main(){
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    game spele;
    spele.renderMenu();
}