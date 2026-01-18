#pragma once
#include "Agent.h"
#include "PackageManager.h"
#include "ProfitCalculator.h"
#include <vector>
#include <algorithm>
#include <cmath>
#include <iostream>
using namespace std;

class HiveMind {
private:
    vector<Agent*>& fleet; //referinta catre lista de agenti 
    PackageManager& packageManager; //referinta catre manager-ul de pachete
    vector<vector<char>> currentMap;

    int getDist(int x1, int y1, int x2, int y2) { //calculez distanta manhattan intre doua puncte (necesara pentru planificarea rutelor)
        return abs(x1 - x2) + abs(y1 - y2);
    }

    int getBFSDist(int x1, int y1, int x2, int y2, bool canFlyOverWalls) { //pt robor si scooter
        if (x1 == x2 && y1 == y2)
            return 0;
        if (currentMap.empty()) 
            return getDist(x1, y1, x2, y2); 
        if (canFlyOverWalls) {
            return getDist(x1, y1, x2, y2);
        }
        int rows = currentMap.size();
        int cols = currentMap[0].size();
        if (x1 < 0 || x1 >= rows || y1 < 0 || y1 >= cols) 
            return 9999;
        if (x2 < 0 || x2 >= rows || y2 < 0 || y2 >= cols) 
            return 9999;
        
        // BFS pentru a gasi drumul cel mai scurt
        vector<vector<bool>> visited(rows, vector<bool>(cols, false));
        queue<pair<pair<int,int>, int>> q; 
        q.push({{x1, y1}, 0});
        visited[x1][y1] = true;
        int dx[] = {-1, 1, 0, 0};
        int dy[] = {0, 0, -1, 1};
        while (!q.empty()) {
            auto current = q.front();
            q.pop();
            int cx = current.first.first;
            int cy = current.first.second;
            int dist = current.second;
            if (cx == x2 && cy == y2) {
                return dist; // am gasit destinatia
            }
            for (int i = 0; i < 4; i++) {
                int nx = cx + dx[i];
                int ny = cy + dy[i];
                if (nx >= 0 && nx < rows && ny >= 0 && ny < cols && 
                    !visited[nx][ny] && currentMap[nx][ny] != '#') {
                    visited[nx][ny] = true;
                    q.push({{nx, ny}, dist + 1});
                }
            }
        }
        return 9999; // nu exista drum 
    }
    
    int getRealDistance(Agent* a, int destX, int destY) {
        return getBFSDist(a->getX(), a->getY(), destX, destY, a->canFlyOverWalls());
    }

    pair<int, int> getNearestPower(Agent* a) { //caut cea mai apropiata sursa de curent
        pair<int, int> best = {a->getBaseX(), a->getBaseY()}; //presupun initial ca baza este cea mai apropiata
        int minDist = getDist(a->getX(), a->getY(), a->getBaseX(), a->getBaseY());
        
        vector<pair<int, int>> stations = packageManager.getChargingStations();  //verific toate statiile de incarcare de pe harta
        for (int i = 0; i < stations.size(); i++) {
            int d = getDist(a->getX(), a->getY(), stations[i].first, stations[i].second);
            if (d < minDist) { // daca gasesc o statie mai apropiata decat ce aveam deja, o memorez
                minDist = d;
                best = stations[i];
            }
        }
        return best;
    }

    int getCapacity(Agent* a) {
        string type = a->getType();
        if (type == "ROBOT") 
            return 4; //robotul poate duce 4 pachete deodata
        if (type == "SCOOTER")
            return 2; //scuterul 2 
        if (type == "DRONE") 
            return 1; //drona 1
        return 1; 
    }
    
public:
    HiveMind(vector<Agent*>& agents, PackageManager& pkgMgr)
        : fleet(agents), packageManager(pkgMgr) {}

    void setMap(const vector<vector<char>>& map) {
        currentMap = map;
    }
    // functia principala care aloca pachete si gestioneaza bateria la fiecare tick
    void assignPackages(int currentTick) {
        vector<Package*> waiting = packageManager.getWaitingPackages();
        bool activeWork = !waiting.empty(); //verific daca mai exista pachete ce asteapta sa fie preluate din depozit

        for (int i = 0; i < fleet.size(); i++) { // verific daca exista agenti care inca mai au pachete in inventar
            if (!fleet[i]->getPackages().empty()) { 
                activeWork = true; 
                break; 
            }
        }
        if (!activeWork) return; //daca nu mai sunt pachete si toti agentii sunt goi, oprim procesarea pentru acest tick

        // --gestionare energie
        for (int i = 0; i < fleet.size(); i++) {
            Agent* a = fleet[i];
            if (a->isDead() || a->getBatteryPercent() <= 0) //ignor agentii care au ramas fara baterie sau care au murit
                continue;
            if (a->getBatteryPercent() < 35 && !a->isAtBase()) { //daca bateria scade sub 35% si agentul nu e la baza, il trimitem la incarcat
                pair<int, int> power = getNearestPower(a);
                if (a->getX() != power.first || a->getY() != power.second) { //setez tinta spre statie
                    a->setTarget(power.first, power.second);
                    cout << "[INCARCARE] Agent " << a->getId() << " merge la incarcat la statia (" 
                         << power.first << "," << power.second << ")\n";
                }
                continue; 
            }
            if (a->isIdle() && a->getPackages().empty() && !a->isAtBase()) { //daca agentul e liber si nu are pachete, il trimitem inapoi la baza
                if (a->getX() != a->getBaseX() || a->getY() != a->getBaseY()) {
                    a->setTarget(a->getBaseX(), a->getBaseY());
                }
            }
            if (a->getBatteryPercent() < 98 && a->isIdle()) { //daca e la baza sau statie si bateria e sub 98%, activam incarcarea
                a->setState(2); //starea 2=incarcare
            }
        }
        
        // --distribuirea pachetelor
        if (waiting.empty()) 
            return;
        sort(waiting.begin(), waiting.end(), [currentTick](Package* a, Package* b) { //sortez pachetele dupa deadline(cele mai urgente sa fie primele)
            return (a->getDeadline() - (currentTick - a->getCreationTick())) < 
                   (b->getDeadline() - (currentTick - b->getCreationTick()));
        });

        for (int i = 0; i < fleet.size(); i++) { //parcurgem agentii pentru a le da de lucru
            Agent* a = fleet[i];
            if (!a->isAtBase() || !a->isIdle() || a->isCharging() || a->getBatteryPercent() < 70) 
                continue;
            int maxCap = getCapacity(a);
            for (int p = 0; p < waiting.size() && (int)a->getPackages().size() < maxCap; p++) { //ii dau agentului pachete pana la capacitatea maxima
                Package* pkg = waiting[p];
                if (pkg->getStatus() != 0) 
                    continue; // ignor pachetul daca e deja luat

                int ticksLeft = pkg->getDeadline() - (currentTick - pkg->getCreationTick());//calculez cate tick-uri mai are agentul la dispozitie sa duca pachetul la client pana sa expire
                if (ticksLeft < 10 || a->getPackages().empty()) { //daca pachetul e urgent (sub 10 ticks) sau e primul pachet din grup, il ia imediat
                    a->addPackage(pkg->getId());
                    pkg->setStatus(1); //marcat ca fiind in curs de livrare

                    if (a->getPackages().size() == 1) {
                        const Client& target = packageManager.getClientForPackage(*pkg);
                        a->setTarget(target.getX(), target.getY());
                    }
                    cout << "[PRELUARE] Agent " << a->getId() << " a preluat Pachet #" << pkg->getId() << "\n";
                } else {
                    // logica de batching: adaugam pachete noi doar daca sunt aproape de destinatia primului pachet
                    Package* first = packageManager.getPackageById(a->getPackages()[0]);
                    const Client& c1 = packageManager.getClientForPackage(*first);
                    const Client& c2 = packageManager.getClientForPackage(*pkg);

                    // daca destinatiile sunt la mai putin de 15 pasi distanta, le grupam
                    if (getDist(c1.getX(), c1.getY(), c2.getX(), c2.getY()) < 15) {
                        a->addPackage(pkg->getId());
                        pkg->setStatus(1);
                        cout << "\n[PRELUARE AGAIN] Adaugat Pachet #" << pkg->getId() << " la grupul agentului " << a->getId() << "\n\n";
                    }
                }
            }
        }
    }
    
    void checkDeliveries(int currentTick, ProfitCalculator* calculator = nullptr) { //verific daca agentii au ajuns la clienti si proceseaza livrarea
        for (int i = 0; i < fleet.size(); i++) {
            Agent* a = fleet[i];
            if (a->getPackages().empty() || a->isDead()) 
                continue;
            
            const vector<Client>& allClients = packageManager.getClients();
            for (int c = 0; c < allClients.size(); c++) {  //verific daca agentul se afla pe aceeasi pozitie cu vreun client
                const Client& client = allClients[c];
                if (a->getX() == client.getX() && a->getY() == client.getY()) {
                    vector<int> currentBag = a->getPackages();
                    vector<int> deliveredNow;

                    for (int j = 0; j < currentBag.size(); j++) { //verific pachetele din inventar pentru a vedea care apartin acestui client
                        Package* pkg = packageManager.getPackageById(currentBag[j]);
                        if (pkg && pkg->getClientId() == client.getId() - 1) {
                            pkg->deliver(currentTick); // marchez pachetul ca livrat
                            if (calculator) 
                                calculator->addReward(pkg->getReward()); //adaug banii la profit
                            deliveredNow.push_back(pkg->getId());
                            a->incrementDeliveries();
                            cout << "\n[LIVRARE] Agent " << a->getId() << " a livrat Pachet #" << pkg->getId() << " la " << client.getName() << "\n\n";
                        }
                    }
                    for (int k = 0; k < deliveredNow.size(); k++) { //scot pachetele livrate din inventarul agentului
                        a->removePackage(deliveredNow[k]);
                    }

                    if (!a->getPackages().empty()) { //dupa livrare, daca mai are pachete merge la urmatorul client, altfel se intoarce la baza
                        Package* next = packageManager.getPackageById(a->getPackages()[0]);
                        const Client& nextC = packageManager.getClientForPackage(*next);
                        a->setTarget(nextC.getX(), nextC.getY());
                    } else {
                        a->setTarget(a->getBaseX(), a->getBaseY());
                    }
                }
            }
        }
    }
};