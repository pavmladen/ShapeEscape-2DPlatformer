#ifndef LEVEL_H_INCLUDED
#define LEVEL_H_INCLUDED
#include "tile.h"
#include "character.h"
#include <windows.h>

struct Level{
    public:
        Level(){}
        Level(int l);
        //~Level();
        bool placePowerUp(int, int, Tiles);
        bool removePowerUp(int, int);
        int& getLevel();
        Tile& getTile(int, int);
        Tile* getTileAddr(int, int);
        Character& getCharacter();
        void decreaseScore(bool);
        int& getScore();
        void moveRight(Tile*&, const RECT&, HWND);
        void moveLeft(Tile*&, const RECT&, HWND);
        void moveUp(Tile*&, const RECT&, HWND);
        void moveDown(Tile*&, const RECT&, HWND);
        void drawLevel(HDC, RECT*);
        bool passThroughGate(const Tile& t);
        void retry();
        void timersHandler(HWND, HDC, RECT* rect, WPARAM);
        int getRandomNumber(int, int);
    private:
        int level;
        Tile layout[10][20];
        int score;
        Character character;
        HBITMAP hbmWall, hbmFloor, hbmRedGate, hbmGreenGate, hbmBlueGate, hbmCircleGate, hbmRectangleGate, hbmTriangleGate, hbmRedCircleGate,
        hbmRedRectangleGate, hbmRedTriangleGate, hbmGreenCircleGate, hbmGreenRectangleGate, hbmGreenTriangleGate, hbmBlueCircleGate,
        hbmBlueRectangleGate, hbmBlueTriangleGate, hbmRedGateVertical, hbmGreenGateVertical, hbmBlueGateVertical, hbmCircleGateVertical,
        hbmRectangleGateVertical, hbmTriangleGateVertical, hbmRedCircleGateVertical, hbmRedRectangleGateVertical, hbmRedTriangleGateVertical,
        hbmGreenCircleGateVertical, hbmGreenRectangleGateVertical, hbmGreenTriangleGateVertical, hbmBlueCircleGateVertical, hbmBlueRectangleGateVertical,
        hbmBlueTriangleGateVertical, hbmRedTransformation, hbmGreenTransformation, hbmBlueTransformation, hbmCircleTransformation,
        hbmRectangleTransformation, hbmTriangleTransformation, hbmFinish, hbmCharacter, hbmCharacterMask, hbmSpeed, hbmTime, hbmSidebar, hbmSidebarNoMusic;

};
#endif // LEVEL_H_INCLUDED
