#pragma once
#include "IMapGenerator.h"
#include <queue>
#include <vector>
#include <iostream>
#include <cmath> 

using namespace std;

class MapValidator {
public:
    //algoritm de cautare in latime (bfs) pt a verifica daca se poate ajunge de la start la tinta
    static bool isReachable(const MapData& mapData, const Position& start, const Position& target, bool isDrone = false) {
        if (start.x == target.x && start.y == target.y) {
            return true;
        }
        int rows = mapData.map.size();
        int cols = mapData.map[0].size();
        if (start.x < 0 || start.x >= rows || start.y < 0 || start.y >= cols) //verific daca nu ies din harta
            return false;
        if (target.x < 0 || target.x >= rows || target.y < 0 || target.y >= cols) 
            return false;

        vector<vector<bool>> visited(rows, vector<bool>(cols, false));//matrice pentru a tine evidenta celulelor prin care am trecut deja ca sa nu intram in bucle
        queue<Position> q;//coada pentru a explora harta pas cu pas, nivel cu nivel

        q.push(start); //incep explorarea de la pozitia de start
        visited[start.x][start.y] = true;

        while (!q.empty()) { //cat timp mai sunt celule de explorat in coada
            Position current = q.front();
            q.pop();
            
            //verific sus
            int susX = current.x - 1;
            int susY = current.y;
            if (susX >= 0 && !visited[susX][susY]) {  //verific limitele si daca nu am vizitat deja celula
                if (isDrone || mapData.map[susX][susY] != '#') {
                    if (susX == target.x && susY == target.y) 
                        return true;
                    visited[susX][susY] = true;
                    q.push(Position(susX, susY));
                }
            }

            //verific jos
            int josX = current.x + 1;
            int josY = current.y;
            if (josX < rows && !visited[josX][josY]) {
                if (isDrone || mapData.map[josX][josY] != '#') {
                    if (josX == target.x && josY == target.y) 
                        return true;
                    visited[josX][josY] = true;
                    q.push(Position(josX, josY));
                }
            }

            //verific stanga
            int stgX = current.x;
            int stgY = current.y - 1;
            if (stgY >= 0 && !visited[stgX][stgY]) {
                if (isDrone || mapData.map[stgX][stgY] != '#') {
                    if (stgX == target.x && stgY == target.y) 
                        return true;
                    visited[stgX][stgY] = true;
                    q.push(Position(stgX, stgY));
                }
            }

            //verific dreapta
            int drpX = current.x;
            int drpY = current.y + 1;
            if (drpY < cols && !visited[drpX][drpY]) {
                if (isDrone || mapData.map[drpX][drpY] != '#') {
                    if (drpX == target.x && drpY == target.y) 
                        return true;
                    visited[drpX][drpY] = true;
                    q.push(Position(drpX, drpY));
                }
            }
        }
        return false; 
    }

    //functie care valideaza daca toata configuratia hartii este ok
    static bool validateMap(const MapData& mapData) {
        if (mapData.map.size() == 0 || mapData.map[0].size() == 0) {
            cerr << "harta e goala\n";
            return false;
        }
        if (mapData.clients.size() == 0) {
            cerr << "nu exista niciun client pe harta\n";
            return false;
        }
        for (int i = 0; i < (int)mapData.clients.size(); i++) {
            const Position& client = mapData.clients[i];
            if (!isReachable(mapData, mapData.basePosition, client, false)) {
                cerr << "clientul " << i << " e inaccesibil\n";
                return false;
            }
        }
        for (int i = 0; i < (int)mapData.stations.size(); i++) {
            const Position& station = mapData.stations[i];
            if (!isReachable(mapData, mapData.basePosition, station, false)) {
                cerr << "statia " << i << " e inaccesibila\n";
                return false;
            }
        }
        cout << "Harta valida\n";
        return true;
    }

    //calculez distanta manhattan dintre doua puncte(suma diferentelor coordonatelor)
    static int manhattanDistance(const Position& a, const Position& b) {
        int distantaX, distantaY;
        if (a.x > b.x) { //modul
            distantaX = a.x - b.x;
        } else {
            distantaX = b.x - a.x;
        }

        if (a.y > b.y) {
            distantaY = a.y - b.y;
        } else {
            distantaY = b.y - a.y;
        }
        return distantaX + distantaY;
    }

    static void printMapStats(const MapData& mapData) {
        int rows = mapData.map.size();
        int cols = mapData.map[0].size();
        int walls = 0;

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (mapData.map[i][j] == '#') 
                    walls++;
            }
        }

        cout << "\nStatistici harta:\n";
        cout << "   Dimensiuni: " << rows << "x" << cols << "\n";
        cout << "   Clienti: " << mapData.clients.size() << "\n";
        cout << "   Ziduri: " << walls << "\n";
    }
};