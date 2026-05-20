#include <iostream>
#ifdef _WIN32
#include <conio.h> // For _getch() on Windows
#define OS_NAME "Windows"
#define CLEAR "cls"
#elif __APPLE__
#include <TargetConditionals.h>
#include <termios.h>
#include <unistd.h>
#if TARGET_OS_MAC
#define OS_NAME "macOS"
#define CLEAR "clear"
#endif
#else
#define OS_NAME "Unknown OS"
#define CLEAR "clear"
#endif
char getSingleChar() {
#ifdef _WIN32
    return _getch(); // Windows: Get character without Enter
#elif __APPLE__
    struct termios oldt, newt;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt); // Get current terminal attributes
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO); // Disable line buffering & echo
    tcsetattr(STDIN_FILENO, TCSANOW, &newt); // Apply new attributes
    ch = getchar(); // Read single character
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt); // Restore old attributes
    return ch;
#endif
}
#include <thread>
#include <time.h>
#include <vector>
#include <mutex>
using namespace std;
mutex gameMutex;
enum Direction {
    LEFT,
    CENTER,
    RIGHT
};
static int healthBar = 100;
static bool isAlive = true;
static vector<Direction> branches;
void drawBranch() {
    for(int i = branches.size() -1 ;i >= 0; i--){
        Direction branch = branches[i];
        if(branch == LEFT ) {
            cout << "        A[00000000000000]\n       AA[00000000000000]\n<========[00000000000000]\n<========[00000000000000]\n       AA[00000000000000]\n        A[00000000000000]\n";
        }else if(branch == RIGHT ) {
            cout << "         [00000000000000]A\n         [00000000000000]AA\n         [00000000000000]========>\n         [00000000000000]========>\n         [00000000000000]AA\n         [00000000000000]A\n";
        }else {
            cout << "         [00000000000000]\n         [00000000000000]\n         [00000000000000]\n         [00000000000000]\n         [00000000000000]\n         [00000000000000]\n";
        }
    }
}
void drawHP() {
    cout << "\nHP: [";
    for(int i = 0; i < healthBar; i++) {
        cout << "=";
    }
    cout << "]\n";
}
void hpDecay() {
    while(isAlive) {
        this_thread::sleep_for(100ms);
        gameMutex.lock();

        healthBar -= 10;

        if(healthBar <= 0) {
            isAlive = false;
        }
        gameMutex.unlock();
    }
}
void generateBranch() {
    lock_guard<mutex> lock(gameMutex);
    int r = rand() % 3;
    branches.push_back((Direction)r);
    if(branches.size() > 8) {
        branches.erase(branches.begin());
    }
}
void gameLoop() {
    system(CLEAR);
    drawHP();
    drawBranch();
    while (isAlive) {
        char input = getSingleChar();
        gameMutex.lock();
        if (!branches.empty()) {

            Direction front = branches[0];

            if (input == 'a') {
                if (front == LEFT)
                    isAlive = false;
                else
                    healthBar += 50;
            }
            else if (input == 'd') {
                if (front == RIGHT)
                    isAlive = false;
                else
                    healthBar += 50;
            }
            if (healthBar > 100)
                healthBar = 100;
        }
        int r = rand() % 3;
        branches.push_back((Direction)r);
        if (branches.size() > 8)
            branches.erase(branches.begin());
        system(CLEAR);
        drawHP();
        drawBranch();
        gameMutex.unlock();
    }
}
int main()
{
    srand(time(0));
    for(int i = 8; i > 0; i--) {
        generateBranch();
    }
    thread Game(gameLoop);
    thread hp(hpDecay);
    Game.join();
    hp.join();
    return 0;
}
