/*#include <iostream>
#include <vector>
#include "FileMapLoader.h"
#include "ProceduralMapGenerator.h"
#include "AgentFactory.h" 

using namespace std;

int main() {

    MapData hartaFinala;

    cout << "Cum vrei sa obtii harta? (1-Fisier, 2-Random): ";
    int optiune;
    cin >> optiune;

    if (optiune == 1) {
        FileMapLoader loader("map.txt");
        hartaFinala = loader.generate(0, 0, 0, 0); 
    } else {
        ProceduralMapGenerator generator(10);
        hartaFinala = generator.generate(20, 20, 3, 2);
    }

    if (hartaFinala.map.empty()) {
        cout << "Eroare la harta!"; return 1;
    }

    vector<Agent*> flota = AgentFactory::createFleet(1, 1, 1);

    for (Agent* a : flota) {
        a->setX(hartaFinala.basePosition.x);
        a->setY(hartaFinala.basePosition.y);
    }

    int tintaX = 10;
    int tintaY = 10;
    cout << "\nTinta agentilor este: " << tintaX << "," << tintaY << endl;

    for (int tick = 1; tick <= 5; tick++) {
        cout << "\n--- SECUNDA (TICK) " << tick << " ---" << endl;

        for (Agent* a : flota) {
            a->move(tintaX, tintaY, hartaFinala.map);
            
            cout << a->getType() << " s-a mutat la: " 
                 << a->getX() << "," << a->getY() 
                 << " | Baterie: " << a->getBattery() << endl;
        }
    }
    AgentFactory::printFleetStats(flota);

    for (Agent* a : flota) delete a;

    return 0;
}*/