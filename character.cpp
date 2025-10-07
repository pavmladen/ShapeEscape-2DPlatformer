#include "character.h"
#include "tile.h"

Character::Character(){
    this->dX = this->dY = 10;
    this->sheetX = this->sheetY = 0;
}

Character::Character(Color c, Shape s, int x, int y, int sizex, int sizey){
    this->color = c;
    this->shape = s;
    this->X = x;
    this->Y = y;
    this->sizeX = sizex;
    this->sizeY = sizey;
    this->dX = this->dY = 10;
    this->sheetX = this->sheetY = 0;
}
void Character::loadCharacter(){
    if(this->color == Red){
        switch(this->shape){
        case Circle:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/redcircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/redcircleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        case Rect:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/redrectangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/redrectangleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        case Triangle:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/redtriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/redtriangleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        }
    }
    else if(this->color == Green){
        switch(this->shape){
        case Circle:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/greencircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/greencircleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        case Rect:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/greenrectangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/greenrectangleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        case Triangle:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/greentriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/greentriangleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        }
    }
    else if(this->color == Blue){
        switch(this->shape){
        case Circle:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/bluecircle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/bluecircleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        case Rect:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/bluerectangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/bluerectangleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        case Triangle:
            hbmCharacter = (HBITMAP) LoadImage(NULL, "sprites/bluetriangle.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            hbmCharacterMask = (HBITMAP) LoadImage(NULL, "sprites/bluetriangleWhite.bmp", IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
            break;
        }
    }
}

void Character::transformCharacter(const Tile& t){
    if(t.tile == RedTransformation){
        this->color = Red;
    }
    else if(t.tile == GreenTransformation){
        this->color = Green;
    }
    else if(t.tile == BlueTransformation){
        this->color = Blue;
    }
    else if(t.tile == CircleTransformation){
        this->shape = Circle;
    }
    else if(t.tile == RectangleTransformation){
        this->shape = Rect;
    }
    else if(t.tile == TriangleTransformation){
        this->shape = Triangle;
    }
}
