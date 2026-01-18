#pragma once
#include "IMapGenerator.h"
#include "MapValidator.h"
#include <fstream>
#include <iostream>
#include <vector>
#include <string>
using namespace std;

class FileMapLoader : public IMapGenerator {
private:
    string filename;

public:
    FileMapLoader(const string& file) : filename(file) {}

    MapData generate(int width, int height, int nrclients, int nrstations) override {
        ifstream file(filename);
        if (!file.is_open()) {
            cout << "Nu am putut deschide fisierul " << filename << "!" << endl;
            return MapData(); // se ret o harta goala daca nu merge
        }

        MapData mapData;
        int widthh, heightt;
        if (!(file >> widthh >> heightt)) {
            cout << "Nu am putut citi dimensiunile" << endl;
            return mapData;
        } 
        mapData.map.resize(heightt, vector<char>(widthh)); //redimensionez la numarul de linii
        bool base = false;
        for (int i = 0; i < heightt; i++) {
            for (int j = 0; j < widthh; j++) {
                char c;
                if (file >> c) {
                    mapData.map[i][j] = c;
                    if (c == 'B') {
                        mapData.basePosition = Position(i, j); //salvez unde e baza
                        base = true;
                    } 
                    else if (c == 'D') {
                        mapData.clients.push_back(Position(i, j)); //adaug un client nou in lista
                    } 
                    else if (c == 'S') {
                        mapData.stations.push_back(Position(i, j)); //adaug o statie noua in lista
                    }
                }
            }
        }
        file.close();

        if (base == false) {
            cout << "Nu am gasit nicio baza" << endl;
        }
        if (mapData.clients.size() == 0) {
            cout << " Nu am gasit niciun client" << endl;
        }

       /* if (MapValidator::validateMap(mapData)) {
            cout << "Toate punctele sunt accesibile" << endl;
        } else {
            cout << "Exista zone blocate de ziduri" << endl;
        }*/
       // MapValidator::printMapStats(mapData);

        return mapData;
    }
};