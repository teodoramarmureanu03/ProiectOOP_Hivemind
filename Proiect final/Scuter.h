#pragma once
#include "Agent.h"
#include <vector>
#include <string>
#include <queue>
#include <map>
#include <algorithm>
using namespace std;

class Scooter : public Agent {
public:
    Scooter() : Agent(200, 2, 5, 4.0, 2) {} //int maxBat, int spd, int cons, double cost, int cap

    char getSymbol() const override { 
        return 'S'; 
    }
    string getType() const override { 
        return "SCOOTER"; 
    }
    bool canFlyOverWalls() const override {
        return false; 
    } 
    //BFS
    void move(int destX, int destY, const vector<vector<char>>& map_data) override { //scuterul se poate misca 2 pasi intr-un tick 
        int vitezaRamasa = speed;
        while (vitezaRamasa > 0 && (x != destX || y != destY)) {
            queue<pair<int, int>> q;  // initializez coada pentru algoritmul bfs
            q.push(make_pair(x, y)); 
            std::map<pair<int, int>, pair<int, int>> urme; // map pentru a retine parintele fiecarui nod vizitat (pentru reconstructia drumului)
            urme[make_pair(x, y)] = make_pair(-1, -1);

            // vectori pentru directiile de miscare
            int dx[] = {-1, 1, 0, 0};
            int dy[] = {0, 0, -1, 1};
            bool gasit = false;
            while (!q.empty()) { //incepem cautarea drumului minim pana la destinatie
                pair<int, int> curent = q.front(); 
                q.pop();
                if (curent.first == destX && curent.second == destY) {  // daca am gasit coordonatele destinatiei
                    gasit = true; 
                    break; 
                }

                for (int i = 0; i < 4; i++) { //verific vecinii celulei curente
                    int nx = curent.first + dx[i], ny = curent.second + dy[i];
                    // verific daca vecinul e valid:e in harta, nu e zid si nu e deja vizitat
                    if (nx >= 0 && nx < (int)map_data.size() && ny >= 0 && ny < (int)map_data[0].size() && map_data[nx][ny] != '#' && urme.find(make_pair(nx, ny)) == urme.end()) {
                        urme[make_pair(nx, ny)] = curent;
                        q.push(make_pair(nx, ny));
                    }
                }
            }
            // daca am gasit drumul, fac primul pas din el
            if (gasit) {
                pair<int, int> pas = make_pair(destX, destY);
                // reconstruiesc drumul inapoi pana la pozitia actuala a scuterului
                while (urme[pas].first != x || urme[pas].second != y) {
                    pas = urme[pas];
                }
                // actualizex coordonatele scuterului cu noul pas
                x = pas.first; 
                y = pas.second;
                // incrementez distanta totala parcursa
                totalDistance++;
                vitezaRamasa--;
            } else {
                // daca nu exista drum pana la destinatie, opresc miscarea
                break;
            }
        }
        battery -= consumption; 
    }
};