#pragma once
#include "Agent.h"
#include <cmath>
#include <vector>
#include <string>
using namespace std;

class Drone : public Agent {
public:
    Drone() : Agent(100, 3, 10, 15.0, 1) {} //int maxBat, int spd, int cons, double cost, int cap

    char getSymbol() const override {
        return '^';
    }

    string getType() const override {
        return "DRONE";
    }

    bool canFlyOverWalls() const override {
        return true; //drona ignora zidurile
    }

    void move(int destX, int destY, const vector<vector<char>>& map) override {
        int vitezaRamasa = speed; // speed=3 pasi in fiec tick
        while (vitezaRamasa > 0 && (x != destX || y != destY)) { //cat timp mai are pasi de facut si nu a ajuns la destinatie
            int pasX = 0;
            int pasY = 0;
            if (x < destX) 
                pasX = 1;
            else if (x > destX) 
                pasX = -1;
            if (y < destY) 
                pasY = 1;
            else if (y > destY) 
                pasY = -1;
            int viitorX = x + pasX; //aici verific sa nu iasa in afara hartii 
            int viitorY = y + pasY;
            if (viitorX >= 0 && viitorX < (int)map.size() && viitorY >= 0 && viitorY < (int)map[0].size()) { //daca ma aflu in interiorul hartii
                x = viitorX;
                y = viitorY;
                totalDistance++; 
                vitezaRamasa--;
            } else {
                break; //altfel ma opresc daca ies din limitele hartii
            }
        }
        battery -= consumption; //scad 10% pe fiec tick indiferent de cati pasi face in acel tick
    }
};