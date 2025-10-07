#ifndef CHARACTER_H_INCLUDED
#define CHARACTER_H_INCLUDED
#include <windows.h>
#include "tile.h"

enum Shape{
    Circle,
    Rect,
    Triangle
};

enum Color{
    Red,
    Green,
    Blue
};

struct Character{
public:
    Character();
    Character(Color c, Shape s, int x, int y, int sizex, int sizey);
    void loadCharacter();
    void transformCharacter(const Tile& t);
    Color color;
    Shape shape;
    int X;
    int Y;
    int dX;
    int dY;
    int sheetX;
    int sheetY;
    int sizeX;
    int sizeY;
    HBITMAP hbmCharacter;
    HBITMAP hbmCharacterMask;
};

#endif // CHARACTER_H_INCLUDED
