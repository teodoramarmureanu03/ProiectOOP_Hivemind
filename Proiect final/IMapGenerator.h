//interfata cu ajutorul pattern-ului Strategy
#pragma once
#include <vector>
#include <utility>
#include <string>
#include <queue>
using namespace std;

struct Position {
    int x, y;
    Position(int x, int y) {
        this->x = x;
        this->y = y;
    }
};

struct MapData {
    vector<vector<char>> map;   
    Position basePosition;   
    vector<Position> clients;  
    vector<Position> stations; 
    MapData() : basePosition(0, 0) {}
};

class IMapGenerator { //interfata
public:
    virtual ~IMapGenerator() = default;
    virtual MapData generate(int width, int height, int nrclients, int nrstations) = 0;
};