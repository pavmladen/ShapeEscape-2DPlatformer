#ifndef TILE_H_INCLUDED
#define TILE_H_INCLUDED
enum Tiles{
    Floor = 1,
    Wall = 2,
    RedGate = 3,
    GreenGate = 4,
    BlueGate = 5,
    CircleGate = 6,
    RectangleGate = 7,
    TriangleGate = 8,
    RedCircleGate = 9,
    RedRectangleGate = 10,
    RedTriangleGate = 11,
    GreenCircleGate = 12,
    GreenRectangleGate = 13,
    GreenTriangleGate = 14,
    BlueCircleGate = 15,
    BlueRectangleGate = 16,
    BlueTriangleGate = 17,
    RedGateVertical = 18,
    GreenGateVertical = 19,
    BlueGateVertical = 20,
    CircleGateVertical = 21,
    RectangleGateVertical = 22,
    TriangleGateVertical = 23,
    RedCircleGateVertical = 24,
    RedRectangleGateVertical = 25,
    RedTriangleGateVertical = 26,
    GreenCircleGateVertical = 27,
    GreenRectangleGateVertical = 28,
    GreenTriangleGateVertical = 29,
    BlueCircleGateVertical = 30,
    BlueRectangleGateVertical = 31,
    BlueTriangleGateVertical = 32,
    RedTransformation = 33,
    GreenTransformation = 34,
    BlueTransformation = 35,
    CircleTransformation = 36,
    RectangleTransformation = 37,
    TriangleTransformation = 38,
    Start = 39,
    Finish = 40,
    Speed = 41,
    Time = 42
};

struct Tile{
    Tiles tile;
    unsigned int sprite;

    Tile(){
        this->tile = Floor;
        this->sprite = 0;
    }
    Tile(const Tile& other){
        this->tile = other.tile;
        this->sprite = other.sprite;
    }
    Tile& operator=(const Tile& other) {
        if (this != &other) {
            this->tile = other.tile;
            this->sprite = other.sprite;
        }
        return *this;
    }
    Tile(Tiles t, unsigned int s){
        this->tile = t;
        this->sprite = s;
    }

    bool isGate(){
    if(this->tile == RedGate || this->tile == GreenGate || this->tile == BlueGate || this->tile == CircleGate|| this->tile == RectangleGate || this->tile == TriangleGate
    || this->tile == RedCircleGate || this->tile == RedRectangleGate || this->tile == RedTriangleGate || this->tile == GreenCircleGate
    || this->tile == GreenRectangleGate || this->tile == GreenTriangleGate || this->tile == BlueCircleGate || this->tile == BlueRectangleGate
    || this->tile == BlueTriangleGate || this->tile == RedGateVertical || this->tile == GreenGateVertical || this->tile == BlueGateVertical
    || this->tile == CircleGateVertical || this->tile == RectangleGateVertical || this->tile == TriangleGateVertical || this->tile == RedCircleGateVertical
    || this->tile == RedRectangleGateVertical || this->tile == RedTriangleGateVertical || this->tile == GreenCircleGateVertical || this->tile == GreenRectangleGateVertical
    || this->tile == GreenTriangleGateVertical || this->tile == BlueCircleGateVertical || this->tile == BlueRectangleGateVertical || this->tile == BlueTriangleGateVertical)
        return true;
    return false;
}
};
#endif // TILE_H_INCLUDED
