#include <iostream>
#include <vector>
#include <fstream>
#include "FileMapLoader.h"
#include "ProceduralMapGenerator.h"
#include "AgentFactory.h"
#include "PackageManager.h"
#include "HiveMind.h"
#include "ProfitCalculator.h"
using namespace std;

struct SimulationConfig {
    int mapWidth, mapHeight;         
    int maxTicks; 
    int maxStations;                
    int clientsCount;               
    int dronesCount, robotsCount, scootersCount; 
    int totalPackages;               
    int spawnFrequency;        
};

SimulationConfig loadConfig(const string& filename) {
    SimulationConfig config;
    ifstream file(filename);
    if (!file.is_open()) {
        cout << "nu se poate citi " << filename << ", se folosesc valori default\n";
        config.mapWidth = 20;
        config.mapHeight = 20;
        config.maxTicks = 1000;
        config.maxStations = 3;
        config.clientsCount = 10;
        config.dronesCount = 2;
        config.robotsCount = 3;
        config.scootersCount = 2;
        config.totalPackages = 50;
        config.spawnFrequency = 10;
        return config;
    }
    
    string line, key;
    while (getline(file, line)) { //citesc fisierul linie cu linie
        if (line.empty() || line[0] == '#') 
            continue; //ignor liniile goale sau comentariile
        
        size_t pos = line.find(':');
        if (pos == string::npos) 
            continue;
        
        key = line.substr(0, pos);
        string value = line.substr(pos + 1);
        value.erase(0, value.find_first_not_of(" \t")); //curat spatiile goale din jurul valorii

        if (key == "MAP_SIZE") sscanf(value.c_str(), "%d %d", &config.mapWidth, &config.mapHeight);
        else if (key == "MAX_TICKS") config.maxTicks = atoi(value.c_str());
        else if (key == "MAX_STATIONS") config.maxStations = atoi(value.c_str());
        else if (key == "CLIENTS_COUNT") config.clientsCount = atoi(value.c_str());
        else if (key == "DRONES") config.dronesCount = atoi(value.c_str());
        else if (key == "ROBOTS") config.robotsCount = atoi(value.c_str());
        else if (key == "SCOOTERS") config.scootersCount = atoi(value.c_str());
        else if (key == "TOTAL_PACKAGES") config.totalPackages = atoi(value.c_str());
        else if (key == "SPAWN_FREQUENCY") config.spawnFrequency = atoi(value.c_str());
    }
    file.close();
    return config;
}

void displayMap(const MapData& mapData) {
    cout << "          HARTA GENERATA                  \n";
    int rows = mapData.map.size();
    int cols = mapData.map[0].size();
    
    cout << "LEGENDA:\n [B] = Baza \n [D] = Client (destinatie)\n [S] = Statie de incarcare\n [#] = Zid\n [.] = Drum liber\n\n";
    
    for (int i = 0; i < rows; i++) {
        cout << "  "; 
        for (int j = 0; j < cols; j++) {
            cout << mapData.map[i][j];
        }
        cout << "\n"; 
    }
    
    cout << "\nSTATISTICI HARTA:\n Dimensiuni: " << rows << "x" << cols << "\n";
    cout << " Baza: (" << mapData.basePosition.x << ", " << mapData.basePosition.y << ")\n";
    cout << " Clienti: " << mapData.clients.size() << "\n Statii incarcare: " << mapData.stations.size() << "\n";
}

int main() {
    cout << "   HIVEMIND \n";
    SimulationConfig config = loadConfig("simulation_setup.txt");
    MapData hartaFinala;
    cout << "Selecteaza sursa hartii (1. Fisier / 2. Generare random): ";
    int optiune;
    cin >> optiune;
    try {
        if (optiune == 1) {
            FileMapLoader loader("map.txt");
            hartaFinala = loader.generate(0, 0, 0, 0);
        } else {
            ProceduralMapGenerator generator(15); 
            hartaFinala = generator.generate(config.mapWidth, config.mapHeight, config.clientsCount, config.maxStations);
        }
    } catch (const exception& e) {
        cout << "Eroare la crearea hartii: " << e.what() << "\n";
        return 1;
    }

    if (hartaFinala.map.empty()) 
        return 1;
    displayMap(hartaFinala); 

    PackageManager packageManager(config.spawnFrequency, config.totalPackages);
    packageManager.setBasePosition(hartaFinala.basePosition.x, hartaFinala.basePosition.y);
    
    for (int i = 0; i < (int)hartaFinala.map.size(); i++) { //parcurg harta pentru a pune statiile de incarcare s in sistem
        for (int j = 0; j < (int)hartaFinala.map[i].size(); j++) {
            if (hartaFinala.map[i][j] == 'S') {
                packageManager.addChargingStation(i, j);
            }
        }
    }

    for (int i = 0; i < (int)hartaFinala.clients.size(); i++) { //inregistrez clientii d de pe harta in managerul de pachete
        packageManager.addClient(hartaFinala.clients[i].x, hartaFinala.clients[i].y, "client_" + to_string(i + 1));
    }

    vector<Agent*> fleet = AgentFactory::createFleet(config.dronesCount, config.robotsCount, config.scootersCount); //factory pattern pt flota de agenti
    for (int i = 0; i < (int)fleet.size(); i++) {
        fleet[i]->setPosition(hartaFinala.basePosition.x, hartaFinala.basePosition.y);
        fleet[i]->setBasePosition(hartaFinala.basePosition.x, hartaFinala.basePosition.y);
    }
    
    AgentFactory::printFleetStats(fleet);
    HiveMind brain(fleet, packageManager);
    brain.setMap(hartaFinala.map);
    ProfitCalculator calculator(fleet, packageManager);

    cout << "\n START SIMULARE \n\n";
    for (int tick = 0; tick < config.maxTicks; tick++) {
        packageManager.spawnPackage(tick); //se creeaza pachete noi la intervalul setat
        packageManager.checkDeadlines(tick); //verific daca pachetele au expirat inainte de a fi ridicate
        brain.assignPackages(tick); //creierul decide cine ce pachet ia si unde merge fiecare agent

        for (int i = 0; i < (int)fleet.size(); i++) {
            if (!fleet[i]->isDead()) {
                fleet[i]->tick(hartaFinala.map);
            }
        }
        brain.checkDeliveries(tick, &calculator);//verificam daca agentii au ajuns la un client pentru a livra pachetele
        calculator.addTickCosts(); //calculez costul de functionare (baterie/carburant) pentru acest tick
        
        if (tick % 100 == 0 && tick > 0) { //afisez un sumar rapid la fiecare 100 de tick uri
            cout << "\n>>> TICK " << tick << " | Profit curent: " << calculator.getProfit() 
                 << " | Livrari reusite: " << packageManager.countDelivered() 
                 << " | Pachete ramase in baza: " << packageManager.getWaitingPackages().size() << "\n\n";
        }
    }

    calculator.finalize(); 
    calculator.printReport(); 
    calculator.saveReport("simulation.txt"); 

    for (int i = 0; i < (int)fleet.size(); i++) { //eliberez memoria ocupata de agenti
        delete fleet[i];
    }

    return 0;
}