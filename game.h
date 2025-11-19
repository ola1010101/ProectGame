#ifndef GAME_H
#define GAME_H

#include <vector>
#include <string>

struct PlayerScore {
    std::string name;
    int totalTime;
    int levelsCompleted;
};

class MazeGame {
private:
    std::vector<std::string> level;
    int heroX, heroY;
    int moves;
    bool gameRunning;
    int currentLevel;
    int totalGameTime;
    bool levelCompleted;
    bool isRandomLevel;
    std::vector<PlayerScore> leaderboard;

    void generateRandomLevel(int width, int height);
    void loadPredefinedLevel(int levelNum);
    void drawMaze();
    bool isValidMove(int x, int y);
    void saveScore(const std::string& playerName);
    void loadLeaderboard();
    void showLevelCompleteMessage();

public:
    MazeGame();
    void showMainMenu();
    void runGame();
    void showLeaderboard();
    void showLevelMenu();
};

#endif