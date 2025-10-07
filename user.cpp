#include "user.h"
#include "globals.h"
#include <iostream>

User::User(std::string uname, std::string pass, int l1, int l2, int l3, int l4, int l5, bool status)
    : username(uname), password(pass), level1(l1), level2(l2), level3(l3), level4(l4), level5(l5), loggedIn(status) {}

User::~User() {
    if (initialImage) {
        DeleteObject(initialImage);
        initialImage = nullptr;
    }
    if (registerImage) {
        DeleteObject(registerImage);
        registerImage = nullptr;
    }
    if (selectLevelImage) {
        DeleteObject(selectLevelImage);
        selectLevelImage = nullptr;
    }
}

std::string User::getUsername() const {
    return username;
}

std::string User::getPassword() const {
    return password;
}

int User::getLevelScore(int level) const {
    switch (level) {
        case 1: return level1;
        case 2: return level2;
        case 3: return level3;
        case 4: return level4;
        case 5: return level5;
        default: return -5;
    }
}

int User::getMaxLevel() const {
    for (int i = 0; i < 5; i++) {
        if (this->getLevelScore(i+1) == -1)
            return i;
    }
    return 5;
}


bool User::getLoggedStatus() const {
    return loggedIn;
}

void User::setLevelScore(int level, int score) {
    switch (level) {
        case 1: level1 = score; break;
        case 2: level2 = score; break;
        case 3: level3 = score; break;
        case 4: level4 = score; break;
        case 5: level5 = score; break;
        default: std::cout << "Nevalidan level\n"; break;
    }
}

void User::setLoggedStatus(bool status) {
    loggedIn = status;
}

void User::updateCredentials(const std::string& uname, const std::string& pass, int l1, int l2, int l3, int l4, int l5) {
    username = uname;
    password = pass;
    level1 = l1;
    level2 = l2;
    level3 = l3;
    level4 = l4;
    level5 = l5;
    loggedIn = true;
}

void User::saveScore(HWND hwnd, int level, int score) {
    sqlite3* db;
    char* errMsg = nullptr;
    int rc = sqlite3_open("users", &db);

    if (rc) {
        MessageBox(hwnd, "Failed to open database.", "Database Error", MB_ICONERROR);
        return;
    }

    std::string checkQuery = "SELECT level" + std::to_string(level) +
                             " FROM user WHERE username = '" + username + "';";

    sqlite3_stmt* stmt;
    int existingScore = -1;

    rc = sqlite3_prepare_v2(db, checkQuery.c_str(), -1, &stmt, nullptr);
    if (rc == SQLITE_OK) {
        if (sqlite3_step(stmt) == SQLITE_ROW) {
            existingScore = sqlite3_column_int(stmt, 0);
        }
    }
    sqlite3_finalize(stmt);

    if (existingScore < score) {
        std::string updateScoreSQL = "UPDATE user SET level" + std::to_string(level) +
                                     " = " + std::to_string(score) +
                                     " WHERE username = '" + username + "';";

        rc = sqlite3_exec(db, updateScoreSQL.c_str(), nullptr, nullptr, &errMsg);
        if (rc != SQLITE_OK) {
            std::cerr << "SQL error: " << errMsg << std::endl;
            sqlite3_free(errMsg);
            MessageBox(hwnd, "Failed to update score.", "Database Error", MB_ICONERROR);
            sqlite3_close(db);
            return;
        }
    }

    if (score > 0 && level < 5) {
        std::string checkNextLevelQuery = "SELECT level" + std::to_string(level + 1) +
                                          " FROM user WHERE username = '" + username + "';";
        int nextLevelStatus = -1;

        rc = sqlite3_prepare_v2(db, checkNextLevelQuery.c_str(), -1, &stmt, nullptr);
        if (rc == SQLITE_OK) {
            if (sqlite3_step(stmt) == SQLITE_ROW) {
                nextLevelStatus = sqlite3_column_int(stmt, 0);
            }
        }
        sqlite3_finalize(stmt);

        if (nextLevelStatus == -1) {
            std::string unlockNextLevelSQL = "UPDATE user SET level" + std::to_string(level + 1) +
                                             " = 0 WHERE username = '" + username + "';";

            rc = sqlite3_exec(db, unlockNextLevelSQL.c_str(), nullptr, nullptr, &errMsg);
            if (rc != SQLITE_OK) {
                std::cerr << "SQL error: " << errMsg << std::endl;
                sqlite3_free(errMsg);
                MessageBox(hwnd, "Failed to unlock next level.", "Database Error", MB_ICONERROR);
            }
        }
    }

    sqlite3_close(db);
}

int User::getTotalScore(HWND hwnd) {
    sqlite3* db;
    sqlite3_stmt* stmt;
    int totalScore = 0;
    int rc = sqlite3_open("users", &db);

    if (rc) {
        MessageBox(hwnd, "Failed to open database.", "Database Error", MB_ICONERROR);
        return -1;
    }

    std::string query = "SELECT (level1 + level2 + level3 + level4 + level5) "
                        "FROM user WHERE username = ?;";

    rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        MessageBox(hwnd, "Query Failed.", "Database Error", MB_ICONERROR);
        sqlite3_close(db);
        return -1;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        totalScore = sqlite3_column_int(stmt, 0);
    } else {
        MessageBox(hwnd, "Failed to retrieve total score.", "Database Error", MB_ICONERROR);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return totalScore;
}

void User::reloadFromDatabase() {
    sqlite3* db;
    sqlite3_stmt* stmt;
    int rc = sqlite3_open("users", &db);

    if (rc) {
        std::cerr << "Failed to open database.\n";
        return;
    }

    std::string query = "SELECT level1, level2, level3, level4, level5 FROM user WHERE username = ?;";
    rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        std::cerr << "Failed to prepare statement.\n";
        sqlite3_close(db);
        return;
    }

    sqlite3_bind_text(stmt, 1, username.c_str(), -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        level1 = sqlite3_column_int(stmt, 0);
        level2 = sqlite3_column_int(stmt, 1);
        level3 = sqlite3_column_int(stmt, 2);
        level4 = sqlite3_column_int(stmt, 3);
        level5 = sqlite3_column_int(stmt, 4);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
}


std::vector<Player> User::getTopPlayers(HWND hwnd) {
    sqlite3* db;
    sqlite3_stmt* stmt;
    std::vector<Player> players;

    int rc = sqlite3_open("users", &db);
    if (rc) {
        MessageBox(hwnd, "Failed to open database.", "Database Error", MB_ICONERROR);
        return players;
    }

    std::string query = "SELECT username, ("
                    "CASE WHEN level1 >= 0 THEN level1 ELSE 0 END + "
                    "CASE WHEN level2 >= 0 THEN level2 ELSE 0 END + "
                    "CASE WHEN level3 >= 0 THEN level3 ELSE 0 END + "
                    "CASE WHEN level4 >= 0 THEN level4 ELSE 0 END + "
                    "CASE WHEN level5 >= 0 THEN level5 ELSE 0 END"
                    ") AS totalScore FROM user ORDER BY totalScore DESC LIMIT 8;";

    rc = sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, NULL);
    if (rc != SQLITE_OK) {
        MessageBox(hwnd, "Failed query.", "Database Error", MB_ICONERROR);
        sqlite3_close(db);
        return players;
    }

    while (sqlite3_step(stmt) == SQLITE_ROW) {
        Player player;
        player.username = reinterpret_cast<const char*>(sqlite3_column_text(stmt, 0));
        player.totalScore = sqlite3_column_int(stmt, 1);
        players.push_back(player);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(db);
    return players;
}

void User::initializeImages() {
    initialImage = (HBITMAP) LoadImage(NULL, "slike/initialscreen.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
    registerImage = (HBITMAP) LoadImage(NULL, "slike/registerscreen.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
}

void User::displayInitialImage(HWND hwnd) {
    HDC hdc = GetDC(hwnd);
    RECT rect;
    GetClientRect(hwnd, &rect);

    HDC hdcBuffer = CreateCompatibleDC(hdc);
    HDC hdcMem = CreateCompatibleDC(hdc);
    HBITMAP hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
    HBITMAP hbmOldBuffer = (HBITMAP) SelectObject(hdcBuffer, hbmBuffer);
    HBITMAP hbmOld = (HBITMAP) SelectObject (hdcMem, initialImage);
    BitBlt(hdcBuffer, 0, 0, 1480, 640, hdcMem, 0, 0, SRCCOPY);

    SelectObject(hdcMem, hbmOld);
    DeleteDC(hdcMem);

    BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);
    SelectObject(hdcBuffer, hbmOldBuffer);
    DeleteDC(hdcBuffer);
    DeleteObject(hbmBuffer);
    ReleaseDC(hwnd, hdc);
}

void User::displayRegisterImage(HWND hwnd) {
    HDC hdc = GetDC(hwnd);
    RECT rect;
    GetClientRect(hwnd, &rect);

    HDC hdcBuffer = CreateCompatibleDC(hdc);
    HDC hdcMem = CreateCompatibleDC(hdc);
    HBITMAP hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
    HBITMAP hbmOldBuffer = (HBITMAP) SelectObject(hdcBuffer, hbmBuffer);
    HBITMAP hbmOld = (HBITMAP) SelectObject (hdcMem, registerImage);
    BitBlt(hdcBuffer, 0, 0, 1480, 640, hdcMem, 0, 0, SRCCOPY);

    SelectObject(hdcMem, hbmOld);
    DeleteDC(hdcMem);

    BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);
    SelectObject(hdcBuffer, hbmOldBuffer);
    DeleteDC(hdcBuffer);
    DeleteObject(hbmBuffer);
    ReleaseDC(hwnd, hdc);
}

void User::displaySelectLevelImage(HWND hwnd) {
    HDC hdc = GetDC(hwnd);
    RECT rect;
    GetClientRect(hwnd, &rect);

    HDC hdcBuffer = CreateCompatibleDC(hdc);
    HDC hdcMem = CreateCompatibleDC(hdc);
    HBITMAP hbmBuffer = CreateCompatibleBitmap(hdc, rect.right, rect.bottom);
    HBITMAP hbmOldBuffer = (HBITMAP) SelectObject(hdcBuffer, hbmBuffer);
    HBITMAP hbmOld = (HBITMAP) SelectObject (hdcMem, selectLevelImage);
    BitBlt(hdcBuffer, 0, 0, 1480, 640, hdcMem, 0, 0, SRCCOPY);

    SelectObject(hdcMem, hbmOld);
    DeleteDC(hdcMem);

    BitBlt(hdc, 0, 0, rect.right, rect.bottom, hdcBuffer, 0, 0, SRCCOPY);
    SelectObject(hdcBuffer, hbmOldBuffer);
    DeleteDC(hdcBuffer);
    DeleteObject(hbmBuffer);
    ReleaseDC(hwnd, hdc);
}

void User::readLoginInput(HWND hwnd) {
    static sqlite3* dbConnection = NULL;

    if (sqlite3_open("users", &dbConnection) != SQLITE_OK) {
        MessageBox(hwnd, "Database connection failed.", "ERROR", MB_ICONERROR);
        return;
    }

    char inputUsername[50], inputPassword[50];
    inputUsername[0] = inputPassword[0] = 0;

    GetWindowText(hwndloginUsername, inputUsername, sizeof(inputUsername));
    GetWindowText(hwndloginPassword, inputPassword, sizeof(inputPassword));

    if (inputUsername[0] == 0 || inputPassword[0] == 0) {
        MessageBox(hwnd, "Enter all info.", "ERROR", MB_ICONERROR);
        return;
    }

    sqlite3_stmt* stmt;
    const char* sql = "SELECT level1, level2, level3, level4, level5 FROM user WHERE username = ? AND password = ?;";

    if (sqlite3_prepare_v2(dbConnection, sql, -1, &stmt, NULL) != SQLITE_OK) {
        MessageBox(hwnd, "Failed to prepare statement.", "ERROR", MB_ICONERROR);
        return;
    }

    sqlite3_bind_text(stmt, 1, inputUsername, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, inputPassword, -1, SQLITE_STATIC);

    if (sqlite3_step(stmt) == SQLITE_ROW) {
        int level1 = sqlite3_column_int(stmt, 0);
        int level2 = sqlite3_column_int(stmt, 1);
        int level3 = sqlite3_column_int(stmt, 2);
        int level4 = sqlite3_column_int(stmt, 3);
        int level5 = sqlite3_column_int(stmt, 4);

        user->updateCredentials(std::string(inputUsername), std::string(inputPassword), level1, level2, level3, level4, level5);
        switch (user->getMaxLevel()) {
            case 1: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel1.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
            case 2: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel2.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
            case 3: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel3.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
            case 4: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel4.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
            case 5: selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel5.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE); break;
        }
        DestroyWindow(hwndloginUsername);
        DestroyWindow(hwndloginPassword);
        InvalidateRect(GetParent(hwnd), NULL, TRUE);
        UpdateWindow(GetParent(hwnd));
        DestroyWindow(hwnd);
    } else {
        MessageBox(hwnd, "User does not exist.", "ERROR", MB_ICONERROR);
    }

    sqlite3_finalize(stmt);
    sqlite3_close(dbConnection);
}

void User::readSignupInput(HWND hwnd) {
    static sqlite3* dbConnection = NULL;
    if (sqlite3_open("users", &dbConnection) != SQLITE_OK) {
        MessageBox(hwnd, "Database connection failed.", "ERROR", MB_ICONERROR);
        return;
    }
    int dbStatus;
    char* dbError = NULL;
    char query[200], inputUsername[50], inputPassword[50], inputConfirm[50];
    inputUsername[0] = inputPassword[0] = inputConfirm[0] = 0;

    GetWindowText(hwndsignupUsername, inputUsername, sizeof(inputUsername));
    GetWindowText(hwndsignupPassword, inputPassword, sizeof(inputPassword));
    GetWindowText(hwndsignupConfirm, inputConfirm, sizeof(inputConfirm));

    if (inputUsername[0] == 0 || inputPassword[0] == 0 || inputConfirm[0] == 0) {
        MessageBox(hwnd, "Enter all info.", "ERROR", MB_ICONERROR);
        return;
    }

    if(strcmp(inputPassword, inputConfirm) != 0) {
        MessageBox(hwnd, "Passwords do not match.", "ERROR", MB_ICONERROR);
        return;
    }
    sprintf(query, "INSERT INTO user (username, password) VALUES ('%s', '%s')", inputUsername, inputPassword);
    dbStatus = sqlite3_exec(dbConnection, query, NULL, NULL, &dbError);

    if (dbStatus == SQLITE_OK) {
        user->updateCredentials(std::string(inputUsername), std::string(inputPassword), level1, level2, level3, level4, level5);
        selectLevelImage = (HBITMAP) LoadImage(NULL, "slike/selectlevel1.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
        DestroyWindow(hwndsignupUsername);
        DestroyWindow(hwndsignupPassword);
        InvalidateRect(GetParent(hwnd), NULL, TRUE);
        UpdateWindow(GetParent(hwnd));
        DestroyWindow(hwnd);
    } else if (dbStatus == SQLITE_CONSTRAINT) {
        MessageBox(hwnd, "User already exists.", "ERROR", MB_ICONERROR);
    } else {
        MessageBox(hwnd, dbError, "ERROR", MB_ICONERROR);
        sqlite3_free(dbError);
    }
}
