/*#include <iostream>
#include <vector>
#include "FileMapLoader.h"
#include "ProceduralMapGenerator.h"

using namespace std;

int main() {
    MapData hartaFinala; 

    cout << "Cum vrei sa obtii harta?" << endl;
    cout << "1" << endl;
    cout << "2" << endl;
    cout << "Alegerea ta: ";
    
    int optiune;
    cin >> optiune;

    if (optiune == 1) {
        FileMapLoader loader("map.txt");
        hartaFinala = loader.generate(0, 0, 0, 0); 
    } 
    else {
        ProceduralMapGenerator generator(10);
        hartaFinala = generator.generate(20, 20, 3, 2);
    }

    if (hartaFinala.map.size() > 0) {
        cout << "\n--- HARTA REZULTATA ---" << endl;
        for (int i = 0; i < hartaFinala.map.size(); i++) {
            for (int j = 0; j < hartaFinala.map[i].size(); j++) {
                cout << hartaFinala.map[i][j] << " ";
            }
            cout << endl;
        }
    }

    return 0;
}*/