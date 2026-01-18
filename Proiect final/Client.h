#pragma once
#include <string>
using namespace std;

class Client {
private:
    int x, y;           
    string name;        
    int id;

public:
    static int nextId;
    Client(int posX, int posY, const string& clientName) 
        : x(posX), y(posY), name(clientName), id(nextId++) {}

    int getX() const { return x; }
    int getY() const { return y; }
    string getName() const { return name; }
    int getId() const { return id; }
};

int Client::nextId = 1;