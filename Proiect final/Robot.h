#pragma once
#include "Agent.h"
#include <vector>
#include <string>
#include <queue>//necesar pt coada utilizata in BFS
#include <map>//necesar pt a stoca parintii nodurilor pt reconstructia drumului
#include <algorithm>

using namespace std;

class Robot : public Agent {
public:
    Robot() : Agent(300, 1, 2, 1.0, 4) {}//int maxBat, int spd, int cons, double cost, int cap

    char getSymbol() const override { 
        return 'R'; 
    }
    string getType() const override { 
        return "ROBOT"; 
    }
    bool canFlyOverWalls() const override { 
        return false; 
    }

    // fac BFS pt a gasi drum printre ziduri
    void move(int destX, int destY, const vector<vector<char>>& map) override {
        if (x == destX && y == destY) 
            return;

        queue<pair<int, int>> deExplorat; //coada in care pun celulele ce treb explorate(primul intrat,primul iesit)
        deExplorat.push(make_pair(x, y)); //adaug pozitia curenta a robotului ca punct de plecare in coada

        std::map<pair<int, int>, pair<int, int>> urme;  //map care salveaza de unde am venit in fiecare celula pt a reface drumul la final
        urme[make_pair(x, y)] = make_pair(-1, -1);//pornesc de la (-1,-1)

        int dx[] = {-1, 1, 0, 0}; //vectori de directie pt a verifica vecinii
        int dy[] = {0, 0, -1, 1};

        bool amGasitClientul = false;

        // incep explorarea hartii cu BFS
        while (!deExplorat.empty()) {
            pair<int, int> curent = deExplorat.front(); //iau prima celula adaugata in coada pt a-i verifica vecinii
            deExplorat.pop();

            if (curent.first == destX && curent.second == destY) {
                amGasitClientul = true;
                break; //ma opresc daca am gasit destinatia
            }

            //verific toate cele 4 directii posibile din jurul celulei curente
            for (int i = 0; i < 4; i++) {
                int nx = curent.first + dx[i];
                int ny = curent.second + dy[i]; 
                if (nx >= 0 && nx < (int)map.size() && ny >= 0 && ny < (int)map[0].size() && map[nx][ny] != '#' && urme.find(make_pair(nx, ny)) == urme.end()) {
                    urme[make_pair(nx, ny)] = curent; //salvez faptul ca am ajuns in nx si ny din pozitia curenta 
                    deExplorat.push(make_pair(nx, ny)); //adaug vecinul in coada pt a-i explora si lui vecinii mai tarziu
                }
            }
        }

        if (amGasitClientul) { //daca am gasit un drum valid pana la destinatie
            pair<int, int> pasulUrmator = make_pair(destX, destY);
            while (urme[pasulUrmator].first != x || urme[pasulUrmator].second != y) { //ma intorc pe urme de la destinatie spre start pt a gasi primul pas de facut
                pasulUrmator = urme[pasulUrmator];
            }
            x = pasulUrmator.first;  //actualizez pozitia robotului cu coordonatele primului pas din drumul optim
            y = pasulUrmator.second;
            totalDistance++;
            battery -= consumption;
        }
    }
};