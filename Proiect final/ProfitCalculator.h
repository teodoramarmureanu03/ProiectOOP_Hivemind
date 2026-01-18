#pragma once
#include "Agent.h"
#include "PackageManager.h"
#include <vector>
#include <iostream>
#include <fstream>
#include <iomanip>
using namespace std;

class ProfitCalculator {
private:
    int totalRewards;
    int totalCosts;
    int totalPenalties;
    
    int packagesDelivered;
    int packagesLate;
    int packagesFailed;
    int agentsDead;
    int totalTicks;
    
    vector<Agent*>& fleet;
    PackageManager& packageManager;
    
public:
    ProfitCalculator(vector<Agent*>& agents, PackageManager& pkgMgr)
        : totalRewards(0), totalCosts(0), totalPenalties(0),
          packagesDelivered(0), packagesLate(0), packagesFailed(0),
          agentsDead(0), totalTicks(0),
          fleet(agents), packageManager(pkgMgr) {}
    
    void addTickCosts() {
        for (int i = 0; i < (int)fleet.size(); i++) {
        Agent* agent = fleet[i];
            if (!agent->isIdle() && !agent->isDead()) {  //verific daca agentul e activ(nu e in baza si nu e mort)
                totalCosts += (int)agent->getCostPerTick();
            }
        }
        totalTicks++;
    }
    
    void calculateRewards() {
        packagesDelivered = packageManager.countDelivered();
        packagesLate = packageManager.countLate();
        packagesFailed = packageManager.countFailed();
    
        const vector<Package>& allPackages = packageManager.getAllPackages();
        totalRewards = 0;
        for (int i = 0; i < (int)allPackages.size(); i++) {
            if (allPackages[i].getStatus() == 2 || allPackages[i].getStatus() == 3) { //daca au fost livrate cu succes(la timp sau intarziat)
                totalRewards += allPackages[i].getReward(); //adun reward-ul la cel total
            }
        }
    }
    
    void finalize() {
    calculateRewards();
    for (int i = 0; i < (int)fleet.size(); i++) { //parcurg lista de agenti
        if (fleet[i]->isDead()) {
            agentsDead++;
            totalPenalties += 500; //adaug o penalizare de 500 credite pentru fiecare agent mort
        }
    }
    packagesDelivered = packageManager.countDelivered(); 
    packagesLate = packageManager.countLate();          
    packagesFailed = packageManager.countFailed();    
    totalPenalties += packagesFailed * 200; //fiecare pachet nelivrat scade profitul cu 200 credite
    totalPenalties += packagesLate * 50; //fiecare pachet care a intarziat scade profitul cu 50 credite
}
    
    int calculateProfit() const {
        return totalRewards - totalCosts - totalPenalties;
    }
    
    void printReport() const {
        cout << "\n";
        cout << "           RAPORT FINAL \n";
        cout << "\n";
        cout << "PACHETE:\n";
        cout << "  Livrate la timp: " << packagesDelivered << "\n";
        cout << "  Livrate intarziat: " << packagesLate << "\n";
        cout << "  Nelivrate: " << packagesFailed << "\n";
        cout << "  TOTAL: " << (packagesDelivered + packagesLate + packagesFailed) << "\n";
        
        cout << "AGENTI:\n";
        cout << "  Morti: " << agentsDead << "\n";
        cout << "  Supravietuitori: " << (fleet.size() - agentsDead) << "\n";
        
        cout << "PROFIT FINAL:\n";
        cout << "  Rewards (livrari):  +" << totalRewards << " credite\n";
        cout << "  Costuri operare:    -" << totalCosts << " credite\n";
        cout << "  Penalizari:         -" << totalPenalties << " credite\n";
        int profit = calculateProfit();
        cout << "  PROFIT: ";
        if (profit > 0) {
            cout << "+" << profit << " credite\n";
        } else if (profit < 0) {
            cout << "-" << profit << " credite\n";
        } else {
            cout << "0 credite\n";
        }
    }
    
    void saveReport(const string& filename) const {
        ofstream file(filename);
        if (!file.is_open()) {
            cout << "Nu pot crea fisierul " << filename << "\n";
            return;
        }
        file << "       RAPORT FINAL HIVEMIND\n";
        
        file << "Durata: " << totalTicks << " ticks\n\n";
        
        file << "STATISTICI PACHETE:\n";
        file << "  Livrate la timp: " << packagesDelivered << "\n";
        file << "  Livrate intarziat: " << packagesLate << "\n";
        file << "  Nelivrate: " << packagesFailed << "\n";
        file << "  TOTAL: " << (packagesDelivered + packagesLate + packagesFailed) << "\n";
        
        file << "STATISTICI AGENTI:\n";
        file << "  Morti: " << agentsDead << "\n";
        file << "  Supravietuitori: " << (fleet.size() - agentsDead) << "\n";
        
        file << "PROFIT:\n";
        file << "  Rewards: +" << totalRewards << " credite\n";
        file << "  Costuri operare: -" << totalCosts << " credite\n";
        file << "  Penalizari: -" << totalPenalties << " credite\n";
        file << "  PROFIT NET: " << calculateProfit() << " credite\n\n";
        file.close();
    }
    
    void addReward(int reward) {
        totalRewards += reward;
    }
    int getProfit() const { return calculateProfit(); }
};