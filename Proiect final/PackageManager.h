#pragma once
#include "Client.h"
#include "Package.h"
#include <vector>
#include <iostream>
#include <cstdlib>
#include <ctime>

using namespace std;

//clasa care gestioneaza ciclul de viata al pachetelor si interactiunea cu clientii
class PackageManager {
private:
    vector<Client> clients; 
    vector<Package> packages;
    vector<pair<int, int>> chargingStations; 
    int spawnFrequency;//intervalul de timp la care apare un pachet nou
    int totalPackagesToSpawn;//nrl maxim de pachete ce vor fi create
    int packagesSpawned;//contor pentru pachetele create pana in prezent
    int baseX, baseY;        

public:
    PackageManager(int frequency, int totalPackages)
        : spawnFrequency(frequency), 
          totalPackagesToSpawn(totalPackages), 
          packagesSpawned(0) {
        srand(time(0)); 
    }

    void setBasePosition(int x, int y) { baseX = x; baseY = y; }
    void addChargingStation(int x, int y) { chargingStations.push_back({x, y}); } //adaug o statie de incarcare in lista de resurse a hartii
    vector<pair<int, int>> getChargingStations() const { return chargingStations; } // returnez lista de statii de incarcare pentru a fi folosita de agenti
    void addClient(int x, int y, const string& name) { clients.push_back(Client(x, y, name)); }// adaug un client nou

    void spawnPackage(int currentTick) { //creez un pachet nou la intervale regulate si il atribui unui client aleatoriu
        if (currentTick % spawnFrequency != 0 || packagesSpawned >= totalPackagesToSpawn) return;
        if (clients.empty()) return;

        int randomClientId = rand() % (int)clients.size();
        packages.push_back(Package(randomClientId, currentTick, baseX, baseY));
        packagesSpawned++;
    
        Package& p = packages.back(); //extrag datele pachetului pentru afisare
        const Client& target = clients[p.getClientId()];
        
        cout << "\n\nTICK " << currentTick << " | PACHET_NOU: #" << p.getId() 
             << " | Destinatie: " << target.getName() 
             << " | Reward: " << p.getReward() 
             << " | Deadline: " << p.getDeadline() << " ticks" << endl;
    }

    // returnez o lista de pointeri catre pachetele care asteapta sa fie preluate (status 0)
    vector<Package*> getWaitingPackages() {
        vector<Package*> waiting;
        for (int i = 0; i < packages.size(); i++) {
            if (packages[i].getStatus() == 0) waiting.push_back(&packages[i]);
        }
        return waiting;
    }   

    const Client& getClientForPackage(const Package& pkg) const { 
        return clients[pkg.getClientId()]; 
    }
    
    Package* getPackageById(int id) {
        for (int i = 0; i < packages.size(); i++) {
            if (packages[i].getId() == id) return &packages[i];
        }
        return nullptr;
    }

    void checkDeadlines(int currentTick) {
        for (int i = 0; i < packages.size(); i++) {
            if (packages[i].getStatus() == 0 && packages[i].isLate(currentTick)) { //daca statusul este in asteptare(0) si metoda isLate returneaza true
                packages[i].setStatus(4); // marcam pachetul ca esuat
                cout << "TICK " << currentTick << " | EXPIRAT | Pachet #" << packages[i].getId() << " in depozit!" << endl;
            }
        }
    }

    int countDelivered() const {
        int count = 0;
        for (int i = 0; i < (int)packages.size(); i++) {
            if (packages[i].getStatus() == 2) {
                count++;
            }
        }
        return count;
    }
    int countLate() const {
        int count = 0;
        for (int i = 0; i < (int)packages.size(); i++) {
            if (packages[i].getStatus() == 3) {
                count++;
            }
        }
        return count;
    }
    int countFailed() const {
        int count = 0;
        for (int i = 0; i < (int)packages.size(); i++) {
            if (packages[i].getStatus() == 4) {
                count++;
            }
        }
        return count;
    }
    int getTotalRewards() const {
        int total = 0;
        for (int i = 0; i < (int)packages.size(); i++) {
            if (packages[i].getStatus() == 2 || packages[i].getStatus() == 3) {
                total += packages[i].getReward();
            }
        }
        return total;
    }

    const vector<Client>& getClients() const { return clients; } //ofer acces la lista de clienti
    const vector<Package>& getAllPackages() const { return packages; } //ofer acces la lista completa de pachete (pt statistici finale)
};