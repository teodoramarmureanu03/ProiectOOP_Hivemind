#pragma once
#include "IMapGenerator.h"
#include "MapValidator.h"
#include <iostream>
#include <vector>
#include <cstdlib> //pt functiile rand si srand
#include <ctime>  
using namespace std;

class ProceduralMapGenerator : public IMapGenerator {
private:
    int maxAttempts; //nr maxim de incercari pentru a genera o harta valida

    Position findFreePosition(const vector<vector<char>>& map) { //functie care cauta drum liber pe harta adica punct
        int rows = map.size();
        int cols = map[0].size();
        for (int i = 0; i < 1000; i++) {
            int r = rand() % rows; 
            int c = rand() % cols; 
            // daca am nimerit un spatiu liber, returnez pozitia
            if (map[r][c] == '.') {
                return Position(r, c);
            }
        }
        return Position(0, 0);  //returnez pozitia 0,0 daca nu gasesc nimic
    }

public:
    ProceduralMapGenerator(int attempts = 10) : maxAttempts(attempts) {
        srand(time(0)); 
    }

    // functia principala care construieste harta propriu zisa
    MapData generate(int width, int height, int nrclients, int nrstations) override {
        cout << "generare random harta " << width << "x" << height << endl;
        MapData mapData;
        int currentAttempt = 0;
        while (currentAttempt < maxAttempts) {
            currentAttempt++;
            cout << "   incercarea " << currentAttempt << endl;

            mapData.map.assign(height, vector<char>(width, '.')); //umplu toata matricea hartii cu simbolul de drum liber(.)
            mapData.clients.clear();  //curat lista de clienti de la incercarea precedenta
            mapData.stations.clear(); //curat lista de statii de la incercarea precedenta

            for (int i = 0; i < height; i++) { //pun ziduri la intamplare 
                for (int j = 0; j < width; j++) {
                    if (rand() % 100 < 20) { //exista o sansa de 20% ca un patratel sa devina zid
                        mapData.map[i][j] = '#';
                    }
                }
            }

            int bx = height / 2; //plasez baza aprox in centrul hartii
            int by = width / 2;
            mapData.map[bx][by] = 'B';
            mapData.basePosition = Position(bx, by);

            for (int i = 0; i < nrclients; i++) {  //caut locuri libere pentru destinatiile de livrare (d)
                Position p = findFreePosition(mapData.map);
                mapData.map[p.x][p.y] = 'D'; //marchez clientul pe matrice
                mapData.clients.push_back(p); //adaug coordonatele in lista de clienti
            }

            for (int i = 0; i < nrstations; i++) { //caut locuri libere pentru punctele de incarcare (s)
                Position p = findFreePosition(mapData.map);
                mapData.map[p.x][p.y] = 'S'; //marchez statia pe matrice
                mapData.stations.push_back(p); //adaug coordonatele in lista de statii
            }

            if (MapValidator::validateMap(mapData)) {
                cout << "harta valida gasita la incercarea " << currentAttempt << endl;
                MapValidator::printMapStats(mapData); 
                return mapData;
            } else {
                cout << "harta inaccesibila - se reincearca..." << endl;
            }
        }
        
        cout << "nu s-a putut genera o harta valida in " << maxAttempts << " incercari" << endl;
        return mapData;
    }
};