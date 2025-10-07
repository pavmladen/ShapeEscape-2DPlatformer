#ifndef USER_H_INCLUDED
#define USER_H_INCLUDED

#include <string>
#include <tchar.h>
#include <windows.h>
#include <vector>
#include "sqlite3.h"

struct Player {
    std::string username;
    int totalScore;
};

class User {
private:
    std::string username;
    std::string password;
    int level1, level2, level3, level4, level5;
    bool loggedIn;

public:
    User(std::string uname, std::string pass, int l1 = 0, int l2 = -1, int l3 = -1, int l4 = -1, int l5 = -1, bool logged = false);
    ~User();

    std::string getUsername() const;
    std::string getPassword() const;
    int getLevelScore(int level) const;
    bool getLoggedStatus() const;
    int getMaxLevel() const;

    void setLevelScore(int level, int score);
    void setLoggedStatus(bool status);
    void updateCredentials(const std::string& uname, const std::string& pass, int l1, int l2, int l3, int l4, int l5);
    void saveScore(HWND, int, int);
    int getTotalScore(HWND);
    void reloadFromDatabase();
     std::vector<Player> getTopPlayers(HWND hwnd);


    void initializeImages();
    void displayInitialImage(HWND);
    void displayRegisterImage(HWND);
    void displaySelectLevelImage(HWND);

    void readLoginInput(HWND);
    void readSignupInput(HWND);

};

#endif
