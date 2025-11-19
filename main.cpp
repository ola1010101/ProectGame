#include <iostream>
#include <conio.h>
#include <vector>
#include <string>
#include <cstdlib>
#include <ctime>
#include "game.h"

int main() {
    setlocale(LC_ALL, "ru");
    srand(time(NULL));

    MazeGame game;
    game.showMainMenu();

    std::cout << "\nСпасибо за игру! До свидания!\n";
    return 0;
}