#include "game.h"
#include <iostream>
#include <conio.h>

MazeGame::MazeGame() : heroX(1), heroY(1), moves(0), gameRunning(true),
currentLevel(1), totalGameTime(0), levelCompleted(false),
isRandomLevel(false) {
    loadLeaderboard();
}

void MazeGame::loadLeaderboard() {
    leaderboard.clear();
}

void MazeGame::generateRandomLevel(int width, int height) {
    level.clear();
    levelCompleted = false;
    isRandomLevel = true;

    // границы
    for (int y = 0; y < height; y++) {
        std::string row;
        for (int x = 0; x < width; x++) {
            if (y == 0 || y == height - 1 || x == 0 || x == width - 1) {
                row += '#';
            }
            else {

                int wallChance = 25 + (currentLevel * 5);
                if (wallChance > 50) wallChance = 50;

                if ((x >= heroX - 1 && x <= heroX + 2 && y >= heroY - 1 && y <= heroY + 2) ||
                    (x == width - 2 && y == height - 2)) {
                    row += ' ';
                }
                else {
                    row += (rand() % 100 < wallChance) ? '#' : ' ';
                }
            }
        }
        level.push_back(row);
    }

    //старт и финиш
    heroX = 1;
    heroY = 1;

    level[height - 2][width - 2] = 'E';


    for (int i = 1; i < width - 2; i++) {
        if (rand() % 3 != 0) {
            level[height - 3][i] = ' ';
        }
    }
    for (int i = 1; i < height - 2; i++) {
        if (rand() % 3 != 0) {
            level[i][width - 3] = ' ';
        }
    }
}

void MazeGame::showLevelCompleteMessage() {
    system("cls");
    std::cout << "==========================================\n";
    std::cout << "           УРОВЕНЬ ПРОЙДЕН!\n";
    std::cout << "==========================================\n";

    if (isRandomLevel) {
        std::cout << "Случайный уровень пройден!\n";
    }
    else {
        std::cout << "Уровень " << currentLevel << " пройден!\n";
    }

    std::cout << "Затрачено ходов:\n " << moves;
    std::cout << "Примерное время: ~" << (moves / 2) << " секунд\n\n";


    if (isRandomLevel) {
        std::cout << "Это был случайный уровень.\n";
        std::cout << "Результат не сохраняется в таблицу лидеров.\n";
    }
    else if (currentLevel < 5) {
        std::cout << "Переход к следующему уровню...\n";
    }
    else {
        std::cout << "Поздравляем! Вы прошли все уровни!\n";
    }

    std::cout << "==========================================\n";
    std::cout << "Нажмите любую клавишу для продолжения...";
    _getch();
}

void MazeGame::loadPredefinedLevel(int levelNum) {
    level.clear();
    levelCompleted = false;
    currentLevel = levelNum;
    isRandomLevel = false;
    moves = 0;

    std::vector<std::string> customLevel;

    switch (levelNum) {
    case 1:
        customLevel = {
            "####################",
            "#O                 #",
            "# ##### ##### #### #",
            "# #     ##    ##   #",
            "# #   #  ###       #",
            "# # # #  #  ## ##  #",
            "# # # # # # # #    #",
            "# # # # # # # # #  #",
            "# # # #  ###  ##   #",
            "#   #   #   #   #  #",
            "########### #####  #",
            "#                 X#",
            "####################"
        };
        break;
    case 2:
        customLevel = {
            "#####################",
            "#O    #             #",
            "#     #     #       #",
            "##### ##### ####### #",
            "#     #     #       #",
            "#     #             #",
            "##### ##### ####### #",
            "#     #     #       #",
            "#           #       #",
            "################# ###",
            "#                 X #",
            "#####################"
        };
        break;
    case 3:
        customLevel = {
            "#####################",
            "#O#   #   #   #   # #",
            "# # # # # # # # #   #",
            "# # # # # # # # #   #",
            "# # # # # # # # # # #",
            "#   #   #   #   #   #",
            "# # # # # # # # # # #",
            "# # # # # # # # #   #",
            "# # # # # # # # # # #",
            "#   #   #   #   #   #",
            "##### # # ##### # # #",
            "#       # #       X #",
            "#####################"
        };
        break;
    case 4:
        customLevel = {
            "####################",
            "#O                 #",
            "# ################ #",
            "# #                #",
            "##  ################",
            "##                 #",
            "##  # ##############",
            "#####              #",
            "##### ##############",
            "##  #              #",
            "##  ############## #",
            "#                  #",
            "# ##################",
            "#                 X#",
            "#####################"
        };
        break;
    case 5:
        customLevel = {
            "#####################",
            "#O    # #      #  # #",
            "##### #     #     # #",
            "#     # #   #  #  # #",
            "####    #   #  #    #",
            "#       #  ##  ##   #",
            "#  #######   #   #  #",
            "#  #     #   #      #",
            "#  #  #  #   ### #  #",
            "#        #   #   #  #",
            "#  ######  # ### ####",
            "#         ##      X #",
            "#####################"
        };
        break;
    }

    if (!customLevel.empty()) {
        level = customLevel;

        for (int y = 0; y < level.size(); y++) {
            for (int x = 0; x < level[y].size(); x++) {
                if (level[y][x] == 'O') {
                    heroX = x;
                    heroY = y;
                    level[y][x] = ' ';
                }
                if (level[y][x] == 'X') {
                    level[y][x] = 'E';
                }
            }
        }

        if (heroX == 1 && heroY == 1) {

            bool foundO = false;
            for (int y = 0; y < level.size(); y++) {
                for (int x = 0; x < level[y].size(); x++) {
                    if (level[y][x] == 'O') {
                        foundO = true;
                        break;
                    }
                }
                if (foundO) break;
            }
            if (!foundO) {
                heroX = 1;
                heroY = 1;
            }
        }
    }
}

void MazeGame::drawMaze() {
    system("cls");

    std::cout << "=== ЛАБИРИНТ - Уровень " << currentLevel;
    if (isRandomLevel) std::cout << " (Случайный)";
    std::cout << " ===\n";
    std::cout << "Всего ходов: " << moves << "\n";

    for (int y = 0; y < level.size(); y++) {
        for (int x = 0; x < level[y].size(); x++) {
            if (x == heroX && y == heroY) {
                std::cout << "O";
            }
            else {
                char cell = level[y][x];
                if (cell == '#') std::cout << char(219);
                else if (cell == 'E') std::cout << "X";
                else std::cout << " ";
            }
        }
        std::cout << "\n";
    }

    std::cout << "Ходы: " << moves << " | Уровень: " << currentLevel;
    if (isRandomLevel) std::cout << " (случайный)\n\n";
    std::cout << "Выход отмечен как: X\n";
    std::cout << "Управление: WASD - движение, Q - выход в меню, R - рестарт уровня\n";
}

bool MazeGame::isValidMove(int x, int y) {
    if (x < 0 || x >= level[0].size() || y < 0 || y >= level.size()) {
        return false;
    }
    return level[y][x] != '#';
}

void MazeGame::saveScore(const std::string& playerName) {
    // результат 
    if (!isRandomLevel && currentLevel >= 5) {
        PlayerScore newScore;
        newScore.name = playerName;
        newScore.totalTime = totalGameTime;
        newScore.levelsCompleted = currentLevel;

        leaderboard.push_back(newScore);


        for (int i = 0; i < leaderboard.size() - 1; i++) {
            for (int j = i + 1; j < leaderboard.size(); j++) {
                if (leaderboard[i].totalTime > leaderboard[j].totalTime) {
                    PlayerScore temp = leaderboard[i];
                    leaderboard[i] = leaderboard[j];
                    leaderboard[j] = temp;
                }
            }
        }

        if (leaderboard.size() > 10) {
            leaderboard.pop_back();
        }
    }
}

void MazeGame::showLeaderboard() {
    system("cls");
    std::cout << "=== ТАБЛИЦА ЛИДЕРОВ ===\n";
    std::cout << " (только для полного прохождения 5 уровней)\n";
    std::cout << "========================\n";

    if (leaderboard.empty()) {
        std::cout << "Пока нет результатов!\n" << std::endl;
    }
    else {
        std::cout << "Место  Имя          Время  Уровни\n";
        std::cout << "----------------------------------\n";
        for (int i = 0; i < leaderboard.size(); i++) {
            std::cout << " " << (i + 1) << "     " << leaderboard[i].name;
            for (int j = leaderboard[i].name.length(); j < 10; j++) {
                std::cout << " ";
            }
            std::cout << leaderboard[i].totalTime << "с     " << leaderboard[i].levelsCompleted << "/5\n";
        }
    }

    std::cout << "========================\n";
    std::cout << "Нажмите любую клавишу для возврата...";
    _getch();
}

void MazeGame::showLevelMenu() {
    while (true) {
        system("cls");
        std::cout << "=== ВЫБОР УРОВНЯ ===\n";
        std::cout << "1. Уровень 1 - Простой\n";
        std::cout << "2. Уровень 2 - Комнаты\n";
        std::cout << "3. Уровень 3 - Сложный\n";
        std::cout << "4. Уровень 4 - Спираль\n";
        std::cout << "5. Уровень 5 - Финальный\n";
        std::cout << "6. Случайный уровень\n";
        std::cout << "0. Назад в меню\n";
        std::cout << "Выберите уровень: ";

        char choice = _getch();

        if (choice >= '1' && choice <= '5') {
            currentLevel = choice - '0';
            loadPredefinedLevel(currentLevel);
            moves = 0;
            runGame();
            break;
        }
        else if (choice == '6') {
            currentLevel = 1;
            generateRandomLevel(20, 15);
            moves = 0;
            runGame();
            break;
        }
        else if (choice == '0') {
            break;
        }
    }
}

void MazeGame::showMainMenu() {
    while (true) {
        system("cls");
        std::cout << "=== ГЛАВНОЕ МЕНЮ ===\n";
        std::cout << "1. Начать игру (5 уровней)\n";
        std::cout << "2. Выбор уровня\n";
        std::cout << "3. Таблица лидеров\n";
        std::cout << "4. Выход\n";
        std::cout << "Выберите: ";

        char choice = _getch();

        switch (choice) {
        case '1':
            currentLevel = 1;
            loadPredefinedLevel(1);
            moves = 0;
            totalGameTime = 0;
            isRandomLevel = false;
            runGame();
            break;
        case '2':
            showLevelMenu();
            break;
        case '3':
            showLeaderboard();
            break;
        case '4':
            return;
        }
    }
}

void MazeGame::runGame() {
    int levelStartMoves = moves;

    while (gameRunning && !levelCompleted) {
        drawMaze();


        if (level[heroY][heroX] == 'E') {
            levelCompleted = true;
            int levelMoves = moves - levelStartMoves;


            showLevelCompleteMessage();

            if (isRandomLevel) {

                break;
            }
            else if (currentLevel < 5) {

                currentLevel++;
                loadPredefinedLevel(currentLevel);
                moves = 0;
                levelStartMoves = 0;
                levelCompleted = false;
                totalGameTime += levelMoves;
                continue;
            }
            else {

                totalGameTime += levelMoves;
                system("cls");
                std::cout << "*** ПОЗДРАВЛЯЕМ! ВЫ ПРОШЛИ ВСЕ УРОВНИ! ***\n";
                std::cout << "Общее время: " << totalGameTime << " ходов\n";
                std::cout << "Введите ваше имя для таблицы лидеров: ";
                std::string playerName;
                std::cin >> playerName;
                saveScore(playerName);
                std::cout << "Результат сохранен! Нажмите любую клавишу...";
                _getch();
                break;
            }
        }

        // управление
        std::cout << "Ваш ход: ";
        char input = _getch();

        int newX = heroX, newY = heroY;

        switch (input) {
        case 'w': case 'W': newY--; break;
        case 's': case 'S': newY++; break;
        case 'a': case 'A': newX--; break;
        case 'd': case 'D': newX++; break;
        case 'r': case 'R':

            moves = 0;
            levelStartMoves = 0;
            if (isRandomLevel) {
                generateRandomLevel(20, 15);
            }
            else {
                loadPredefinedLevel(currentLevel);
            }
            continue;
        case 'q': case 'Q':
            return;
        default:
            continue;
        }

        if (isValidMove(newX, newY)) {
            heroX = newX;
            heroY = newY;
            moves++;
        }
    }
}