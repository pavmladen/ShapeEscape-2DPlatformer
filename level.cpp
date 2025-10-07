#include "level.h"
#include "defines.h"
#include <iostream>
#include <tchar.h>
#include <stdio.h>

extern bool music, pause;
extern bool openGateTimerActive, closeGateTimerActive, speedTimerActive, timeTimerActive;
extern Tile levels[5][10][20];
extern Character startingCharacters[5];
extern unsigned int speed_left, time_left;
extern Tile* gate;
extern Tile* powerup;

Level::Level(int l){
    this->level = l;
    this->character = startingCharacters[l - 1];
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 20; ++j) {
            this->layout[i][j] = levels[l - 1][i][j];
        }
    }
    this->score = 1000;

            hbmWall = (HBITMAP) LoadImage(NULL, "slike/zid.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmFloor = (HBITMAP) LoadImage(NULL, "slike/floor.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedGate = (HBITMAP) LoadImage(NULL, "slike/gate2-red.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenGate = (HBITMAP) LoadImage(NULL, "slike/gate2-green.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueGate = (HBITMAP) LoadImage(NULL, "slike/gate2-blue.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCircleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-circle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRectangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-square.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmTriangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-triangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedCircleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-redcircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedRectangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-redsquare.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedTriangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-redtriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenCircleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-greencircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenRectangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-greensquare.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenTriangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-greentriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueCircleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-bluecircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueRectangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-bluesquare.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueTriangleGate = (HBITMAP) LoadImage(NULL, "slike/gate2-bluetriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-red.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenGateVertical  = (HBITMAP) LoadImage(NULL, "slike/gate-green.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueGateVertical  = (HBITMAP) LoadImage(NULL, "slike/gate-blue.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCircleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-circle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRectangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-square.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmTriangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-triangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedCircleGateVertical  = (HBITMAP) LoadImage(NULL, "slike/gate-redcircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedRectangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-redsquare.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedTriangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-redtriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenCircleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-greencircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenRectangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-greensquare.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenTriangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-greentriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueCircleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-bluecircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueRectangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-bluesquare.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueTriangleGateVertical = (HBITMAP) LoadImage(NULL, "slike/gate-bluetriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRedTransformation = (HBITMAP) LoadImage(NULL, "slike/floor-red.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmGreenTransformation = (HBITMAP) LoadImage(NULL, "slike/floor-green.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmBlueTransformation = (HBITMAP) LoadImage(NULL, "slike/floor-blue.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCircleTransformation = (HBITMAP) LoadImage(NULL, "slike/floor-circle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmRectangleTransformation = (HBITMAP) LoadImage(NULL, "slike/floor-square.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmTriangleTransformation = (HBITMAP) LoadImage(NULL, "slike/floor-triangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmFinish = (HBITMAP) LoadImage(NULL, "slike/trophy.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmSpeed = (HBITMAP) LoadImage(NULL, "slike/floor-speedboost.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmTime = (HBITMAP) LoadImage(NULL, "slike/floor-timereduce.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmSidebar = (HBITMAP) LoadImage(NULL, "slike/sidebar.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmSidebarNoMusic = (HBITMAP) LoadImage(NULL, "slike/sidebar_no_music.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
}

/*Level::~Level(){
    DeleteObject(hbmWall);
    DeleteObject(hbmFloor);
    DeleteObject(hbmRedGate);
    DeleteObject(hbmGreenGate);
    DeleteObject(hbmBlueGate);
    DeleteObject(hbmCircleGate);
    DeleteObject(hbmRectangleGate);
    DeleteObject(hbmTriangleGate);
    DeleteObject(hbmRedCircleGate);
    DeleteObject(hbmRedRectangleGate);
    DeleteObject(hbmRedTriangleGate);
    DeleteObject(hbmGreenCircleGate);
    DeleteObject(hbmGreenRectangleGate);
    DeleteObject(hbmGreenTriangleGate);
    DeleteObject(hbmBlueCircleGate);
    DeleteObject(hbmBlueRectangleGate);
    DeleteObject(hbmBlueTriangleGate);
    DeleteObject(hbmRedGateVertical);
    DeleteObject(hbmGreenGateVertical);
    DeleteObject(hbmBlueGateVertical);
    DeleteObject(hbmCircleGateVertical),
    DeleteObject(hbmRectangleGateVertical);
    DeleteObject(hbmTriangleGateVertical);
    DeleteObject(hbmRedCircleGateVertical);
    DeleteObject(hbmRedRectangleGateVertical);
    DeleteObject(hbmRedTriangleGateVertical);
    DeleteObject(hbmGreenCircleGateVertical);
    DeleteObject(hbmGreenRectangleGateVertical);
    DeleteObject(hbmGreenTriangleGateVertical);
    DeleteObject(hbmBlueCircleGateVertical);
    DeleteObject(hbmBlueRectangleGateVertical);
    DeleteObject(hbmBlueTriangleGateVertical);
    DeleteObject(hbmRedTransformation);
    DeleteObject(hbmGreenTransformation);
    DeleteObject(hbmBlueTransformation);
    DeleteObject(hbmCircleTransformation);
    DeleteObject(hbmRectangleTransformation);
    DeleteObject(hbmTriangleTransformation);
    DeleteObject(hbmFinish);
    DeleteObject(hbmSpeed);
    DeleteObject(hbmTime);
}*/

bool Level::placePowerUp(int i, int j, Tiles t){
    if(i < 0 || i >= 10  || j < 0 || j >= 20)
        return false;
    if(t != Speed && t != Time)
        return false;

    this->layout[i][j] = Tile(t, 0);
    return true;
}

bool Level::removePowerUp(int i, int j){
    if(i < 0 || i >= 10  || j < 0 || j >= 20)
        return false;

    this->layout[i][j] = Tile(Floor, 0);
    return true;
}

int& Level::getLevel(){
    return this->level;
}

Tile& Level::getTile(int i, int j){
    return this->layout[i][j];
}

Tile* Level::getTileAddr(int i, int j){
    return &(this->layout[i][j]);
}

Character& Level::getCharacter(){
    return this->character;
}

void Level::decreaseScore(bool powerup){
    if(powerup){
        if(this->score - 1 >= 0)
            this->score -=1;
    }
    else{
        if(this->score - 5 >= 0)
            this->score -=5;
    }
}

int& Level::getScore(){
    return this->score;
}

/*void Level::moveRight(Tile*& gate, const RECT& rect, HWND hwnd){
    Tile t = this->getTile(character.Y / 64, (character.X + character.sizeX / 3 + character.dX)/ 64);

    if(t.tile != Wall && character.X + character.sizeX / 3 + character.dX <= rect.right - 200){
        if(t.isGate() && passThroughGate(t) && gate == NULL){
            gate = this->getTileAddr(character.Y / 64, (character.X + character.sizeX / 3 + character.dX)/ 64);
            if(closeGateTimerActive){
                closeGateTimerActive = !closeGateTimerActive;
                KillTimer(hwnd, closeGateTimerActive);
            }
            SetTimer(hwnd, OPEN_GATE_TIMER, 100, NULL);
        }
        else if(gate != NULL && !t.isGate()){
            if(openGateTimerActive){
                openGateTimerActive = !openGateTimerActive;
                KillTimer(hwnd, openGateTimerActive);
            }
            SetTimer(hwnd, CLOSE_GATE_TIMER, 100, NULL);
        }
        if(!t.isGate() || (passThroughGate(t) && gate->sprite == 4)) {
            character.X += character.dX;
            character.sheetX = (character.sheetX + 1) % 5;
            this->character.transformCharacter(this->getTile(character.Y / 64, character.X / 64));
        }
    }
    Tile newTile = this->getTile(character.Y / 64, (character.X - 32) / 64);
    if (gate != NULL && !newTile.isGate()) {
        if (openGateTimerActive) {
            KillTimer(hwnd, OPEN_GATE_TIMER);
            openGateTimerActive = false;
        }
        SetTimer(hwnd, CLOSE_GATE_TIMER, 100, NULL);
    }
        character.sheetY = 2;
}*/
void Level::moveRight(Tile*& gate, const RECT& rect, HWND hwnd){
    Tile t = this->getTile(character.Y / 64, (character.X + character.sizeX / 3 + character.dX)/ 64);
    if(t.tile != Wall && character.X + character.sizeX / 3 + character.dX <= rect.right - 200){
        if(t.isGate() && passThroughGate(t) && gate == NULL){
            gate = this->getTileAddr(character.Y / 64, (character.X + character.sizeX / 3 + character.dX)/ 64);
            if(closeGateTimerActive){
                closeGateTimerActive = !closeGateTimerActive;
                KillTimer(hwnd, closeGateTimerActive);
            }
            SetTimer(hwnd, OPEN_GATE_TIMER, 100, NULL);
        }
        if(gate != NULL && !t.isGate()){
            if(openGateTimerActive){
                openGateTimerActive = !openGateTimerActive;
                KillTimer(hwnd, openGateTimerActive);
            }
            SetTimer(hwnd, CLOSE_GATE_TIMER, 100, NULL);
        }
        if(!t.isGate() || (passThroughGate(t) && gate->sprite == 4)) {
            character.X += character.dX;
            character.sheetX = (character.sheetX + 1) % 5;
            this->character.transformCharacter(this->getTile(character.Y / 64, character.X / 64));
        }
    }
        character.sheetY = 2;
}
void Level::moveLeft(Tile*& gate, const RECT& rect, HWND hwnd){
    Tile t = this->getTile(character.Y / 64, (character.X - character.sizeX / 3 - character.dX) / 64);
    if(t.tile != Wall && character.X - character.sizeX / 3 - character.dX >= rect.left){
        if(t.isGate() && passThroughGate(t) && gate == NULL){
            gate = this->getTileAddr(character.Y / 64, (character.X - character.sizeX / 3 - character.dX)/ 64);
            if(closeGateTimerActive){
                closeGateTimerActive = !closeGateTimerActive;
                KillTimer(hwnd, CLOSE_GATE_TIMER);
            }
            SetTimer(hwnd, OPEN_GATE_TIMER, 100, NULL);
        }
        if(gate != NULL && !t.isGate()){
            if(openGateTimerActive){
                openGateTimerActive = !openGateTimerActive;
                KillTimer(hwnd, OPEN_GATE_TIMER);
            }
            SetTimer(hwnd, CLOSE_GATE_TIMER, 100, NULL);
        }
        if(!t.isGate() || (passThroughGate(t) && gate->sprite == 4)) {
            character.X -= character.dX;
            character.sheetX = (character.sheetX + 1) % 5;
            this->character.transformCharacter(this->getTile(character.Y / 64, character.X / 64));
        }
    }
    character.sheetY = 3;
}

void Level::moveUp(Tile*& gate, const RECT& rect, HWND hwnd){
    Tile t = this->getTile((character.Y - character.sizeY / 3 - character.dY) / 64, character.X / 64);

    if(t.tile != Wall && character.Y - character.sizeY / 3 - character.dY >= rect.top){
        if(t.isGate() && passThroughGate(t) && gate == NULL){
            gate = this->getTileAddr((character.Y - character.sizeY / 3 - character.dY) / 64, character.X / 64);
            SetTimer(hwnd, OPEN_GATE_TIMER, 100, NULL);
        }
        if(gate != NULL && !t.isGate()){
            SetTimer(hwnd, CLOSE_GATE_TIMER, 100, NULL);
        }
        if(!t.isGate() || (passThroughGate(t) && gate->sprite == 4)) {
            character.Y -= character.dY;
            character.sheetX = (character.sheetX + 1) % 5;
            this->character.transformCharacter(this->getTile(character.Y / 64, character.X / 64));
        }
    }
    character.sheetY = 0;
}
void Level::moveDown(Tile*& gate, const RECT& rect, HWND hwnd){
    Tile t = this->getTile((character.Y  + character.sizeY / 3 + character.dY) / 64, character.X / 64);

    if(t.tile != Wall && character.Y  + character.sizeY / 3 + character.dY <= rect.bottom){
        if(t.isGate() && passThroughGate(t) && gate == NULL){
            gate = this->getTileAddr((character.Y  + character.sizeY / 3 + character.dY) / 64, character.X / 64);
            SetTimer(hwnd, OPEN_GATE_TIMER, 100, NULL);
        }
        if(gate != NULL && !t.isGate()){
            SetTimer(hwnd, CLOSE_GATE_TIMER, 100, NULL);
        }
        if(!t.isGate() || (passThroughGate(t) && gate->sprite == 4)) {
            character.Y += character.dY;
            character.sheetX = (character.sheetX + 1) % 5;
            this->character.transformCharacter(this->getTile(character.Y / 64, character.X / 64));
        }
    }
    character.sheetY = 1;
}

void Level::drawLevel(HDC hdc, RECT* rect){
    HDC hdcBuffer = CreateCompatibleDC(hdc);
    HBITMAP hbmBuffer = CreateCompatibleBitmap(hdc, rect->right, rect->bottom);
    HBITMAP hbmOldBuffer = (HBITMAP) SelectObject(hdcBuffer, hbmBuffer);

    HDC hdcMem = CreateCompatibleDC(hdc);
    HBITMAP hbmOld;

    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 20; ++j) {
            switch(this->getTile(i, j).tile){
                case Wall:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmWall);
                    break;
                case Floor:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmFloor);
                    break;
                case RedGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedGate);
                    break;
                case GreenGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenGate);
                    break;
                case BlueGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueGate);
                    break;
                case CircleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmCircleGate);
                    break;
                case RectangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRectangleGate);
                    break;
                case TriangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmTriangleGate);
                    break;
                case RedCircleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedCircleGate);
                    break;
                case RedRectangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedRectangleGate);
                    break;
                case RedTriangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedTriangleGate);
                    break;
                case GreenCircleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenCircleGate);
                    break;
                case GreenRectangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenRectangleGate);
                    break;
                case GreenTriangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenTriangleGate);
                    break;
                case BlueCircleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueCircleGate);
                    break;
                case BlueRectangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueRectangleGate);
                    break;
                case BlueTriangleGate:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueTriangleGate);
                    break;
                case RedGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedGateVertical);
                    break;
                case GreenGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenGateVertical);
                    break;
                case BlueGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueGateVertical);
                    break;
                case CircleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmCircleGateVertical);
                    break;
                case RectangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRectangleGateVertical);
                    break;
                case TriangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmTriangleGateVertical);
                    break;
                case RedCircleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedCircleGateVertical);
                    break;
                case RedRectangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedRectangleGateVertical);
                    break;
                case RedTriangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedTriangleGateVertical);
                    break;
                case GreenCircleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenCircleGateVertical);
                    break;
                case GreenRectangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenRectangleGateVertical);
                    break;
                case GreenTriangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenTriangleGateVertical);
                    break;
                case BlueCircleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueCircleGateVertical);
                    break;
                case BlueRectangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueRectangleGateVertical);
                    break;
                case BlueTriangleGateVertical:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueTriangleGateVertical);
                    break;
                case RedTransformation:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRedTransformation);
                    break;
                case GreenTransformation:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmGreenTransformation);
                    break;
                case BlueTransformation:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmBlueTransformation);
                    break;
                case CircleTransformation:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmCircleTransformation);
                    break;
                case RectangleTransformation:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmRectangleTransformation);
                    break;
                case TriangleTransformation:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmTriangleTransformation);
                    break;
                case Finish:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmFinish);
                    break;
                case Speed:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmSpeed);
                    break;
                case Time:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmTime);
                    break;
                default:
                    hbmOld = (HBITMAP) SelectObject(hdcMem, hbmFloor);
                    break;
            }
            BitBlt(hdcBuffer, 64 * j, 64 * i, 64, 64, hdcMem, 64 * this->getTile(i, j).sprite, 0, SRCCOPY);
            SelectObject(hdcMem, hbmOld);
        }
    }

    if(music)
        hbmOld = (HBITMAP) SelectObject(hdcMem, hbmSidebar);
    else
        hbmOld = (HBITMAP) SelectObject(hdcMem, hbmSidebarNoMusic);

    BitBlt(hdcBuffer, 1280, 0, 200, 640, hdcMem, 0, 0, SRCCOPY);
    SelectObject(hdcMem, hbmOld);

    this->getCharacter().loadCharacter();
    SelectObject(hdcMem, this->getCharacter().hbmCharacterMask);
    BitBlt(hdcBuffer, this->getCharacter().X - 23, this->getCharacter().Y - 25, this->getCharacter().sizeX, this->getCharacter().sizeY, hdcMem, this->getCharacter().sheetX * this->getCharacter().sizeX, this->getCharacter().sheetY * this->getCharacter().sizeY, SRCAND);
    DeleteObject(this->getCharacter().hbmCharacterMask);

    hbmOld = (HBITMAP) SelectObject(hdcMem, this->getCharacter().hbmCharacter);
    BitBlt(hdcBuffer, this->getCharacter().X - 23, this->getCharacter().Y - 25, this->getCharacter().sizeX, this->getCharacter().sizeY, hdcMem, this->getCharacter().sheetX * this->getCharacter().sizeX, this->getCharacter().sheetY * this->getCharacter().sizeY, SRCPAINT);
    DeleteObject(this->getCharacter().hbmCharacter);


    BitBlt(hdc, 0, 0, rect->right, rect->bottom, hdcBuffer, 0, 0, SRCCOPY);

    HFONT hFont;
    LOGFONT logFont = {0};
    const TCHAR* fontName = _T("Comic Sans MS");

    logFont.lfHeight = -MulDiv(20, GetDeviceCaps(hdc, LOGPIXELSY), 72);
    logFont.lfWeight = FW_SEMIBOLD;
    _tcscpy(logFont.lfFaceName, fontName);

    hFont = CreateFontIndirect(&logFont);

    SetBkMode(hdc, OPAQUE);
    SetBkColor(hdc, RGB(36, 77, 227));
    SelectObject(hdc, hFont);
    SetTextColor(hdc, RGB(0, 0, 0));
    char buffer[4];
    sprintf(buffer, "%d", this->score);
    int len = score == 1000 ? 4 : 3;
    TextOut(hdc, score == 1000 ? 1345 : 1350, 200, buffer, len);
    DeleteObject(hFont);

    SelectObject(hdcMem, hbmOld);
    DeleteObject(hdcMem);
    DeleteObject(hbmBuffer);

    SelectObject(hdcBuffer, hbmOldBuffer);
    DeleteObject(hdcBuffer);
    DeleteObject(hbmOldBuffer);
}

bool Level::passThroughGate(const Tile& t){
    switch(this->character.color){
        case Red:
            if(t.tile == RedGate || t.tile == RedGateVertical)
                return true;

            switch(this->character.shape){
                case Circle:
                    if(t.tile == CircleGate || t.tile == CircleGateVertical || t.tile == RedCircleGate || t.tile == RedCircleGateVertical)
                        return true;
                    break;
                case Rect:
                    if(t.tile == RectangleGate || t.tile == RectangleGateVertical || t.tile == RedRectangleGate || t.tile == RedRectangleGateVertical)
                        return true;
                    break;
                case Triangle:
                    if(t.tile == TriangleGate || t.tile == TriangleGateVertical || t.tile == RedTriangleGate || t.tile == RedTriangleGateVertical)
                        return true;
                    break;
            }
            break;
        case Green:
            if(t.tile == GreenGate || t.tile == GreenGateVertical)
                return true;

            switch(this->character.shape){
                case Circle:
                    if(t.tile == CircleGate || t.tile == CircleGateVertical || t.tile == GreenCircleGate || t.tile == GreenCircleGateVertical)
                        return true;
                    break;
                case Rect:
                    if(t.tile == RectangleGate || t.tile == RectangleGateVertical || t.tile == GreenRectangleGate || t.tile == GreenRectangleGateVertical)
                        return true;
                    break;
                case Triangle:
                    if(t.tile == TriangleGate || t.tile == TriangleGateVertical || t.tile == GreenTriangleGate || t.tile == GreenTriangleGateVertical)
                        return true;
                    break;
            }
            break;
        case Blue:
            if(t.tile == BlueGate || t.tile == BlueGateVertical)
                return true;

            switch(this->character.shape){
                case Circle:
                    if(t.tile == CircleGate || t.tile == CircleGateVertical || t.tile == BlueCircleGate || t.tile == BlueCircleGateVertical)
                        return true;
                    break;
                case Rect:
                    if(t.tile == RectangleGate || t.tile == RectangleGateVertical || t.tile == BlueRectangleGate || t.tile == BlueRectangleGateVertical)
                        return true;
                    break;
                case Triangle:
                    if(t.tile == TriangleGate || t.tile == TriangleGateVertical || t.tile == BlueTriangleGate || t.tile == BlueTriangleGateVertical)
                        return true;
                    break;
            }
            break;
    }
    return false;
}

void Level::retry(){
    for (int i = 0; i < 10; ++i) {
        for (int j = 0; j < 20; ++j) {
            this->layout[i][j] = levels[this->level - 1][i][j];
        }
    }
    this->character = startingCharacters[this->level - 1];
    this->score = 1000;
}

void Level::timersHandler(HWND hwnd, HDC hdc, RECT* rect, WPARAM wParam){
    int x, y, type;
    switch(wParam){
        case OPEN_GATE_TIMER:
            if(closeGateTimerActive){
                KillTimer(hwnd, CLOSE_GATE_TIMER);
                closeGateTimerActive = !closeGateTimerActive;
            }
            if(gate != NULL && gate->sprite < 4){
                ++gate->sprite;
                hdc = GetDC(hwnd);
                GetClientRect(hwnd, rect);
                this->drawLevel(hdc, rect);
                ReleaseDC(hwnd, hdc);
                }
            else{
                KillTimer(hwnd, OPEN_GATE_TIMER);
                openGateTimerActive = !openGateTimerActive;
            }
            break;
        case CLOSE_GATE_TIMER:
            if(openGateTimerActive){
                KillTimer(hwnd, OPEN_GATE_TIMER);
                openGateTimerActive = !openGateTimerActive;
            }
            if(gate != NULL && gate->sprite > 0){
                --gate->sprite;
                hdc = GetDC(hwnd);
                GetClientRect(hwnd, rect);
                this->drawLevel(hdc, rect);
                ReleaseDC(hwnd, hdc);
            }
            else{
                gate = NULL;
                KillTimer(hwnd, CLOSE_GATE_TIMER);
                closeGateTimerActive = !closeGateTimerActive;
            }
            break;
        case RANDOM_TIMER:
            x = getRandomNumber(0, 19);
            y = getRandomNumber(0, 9);
            type = getRandomNumber(1, 2);

            if(powerup != NULL){
                powerup->tile = Floor;
                powerup->sprite = 0;
                powerup = NULL;
            }

            if(this->getTile(y, x).tile == Floor){
                powerup = this->getTileAddr(y, x);
                Tiles pu = type == 1 ? Speed : Time;
                this->placePowerUp(y, x, pu);
            }
            hdc = GetDC(hwnd);
            GetClientRect(hwnd, rect);
            this->drawLevel(hdc, rect);
            ReleaseDC(hwnd, hdc);
            break;
        case POWERUP_TIMER:
            if(powerup != NULL)
            powerup->sprite = (powerup->sprite + 1) % 5;
            hdc = GetDC(hwnd);
            GetClientRect(hwnd, rect);
            this->drawLevel(hdc, rect);
            ReleaseDC(hwnd, hdc);
            break;
        case SCORE_TIMER:
            this->decreaseScore(timeTimerActive);
            break;
        case SPEED_TIMER:
            if(speed_left == 0 || !speedTimerActive){
                speed_left = 5;
                speedTimerActive = false;
                character.dX = character.dY = 10;
                KillTimer(hwnd, SPEED_TIMER);
            }
            else{
                --speed_left;
                std::cout << "Speed left: " << speed_left << std::endl;
            }
            break;
        case TIME_TIMER:
            if(time_left == 0 || !timeTimerActive){
                time_left = 5;
                timeTimerActive = false;
                character.dX = character.dY = 10;
                KillTimer(hwnd, TIME_TIMER);
            }
            else{
                --time_left;
                std::cout << "Time left: " << time_left << std::endl;
            }
            break;
    }
}

int Level::getRandomNumber(int min, int max) {
    return min + rand() % (max - min + 1);
}
