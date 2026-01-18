#pragma once
#include <string>
#include <ctime>
#include <cstdlib>
using namespace std;

class Package {
private:
    int id;                     
    int destinationClientId;   
    int reward;     // intre 200 si 800
    int deadline;  //in cate tick-uri expira (10-20)
    int creationTick;   //cand a fost creat       
    int status;     // 0=waiting, 1=pe drum, 2=livrat, 3=intarziat, 4=esuat
    int currentX;
    int currentY;

public:
    static int nextId;
    Package(int clientId, int tick, int baseX, int baseY)
        : id(nextId++), destinationClientId(clientId), 
          creationTick(tick), status(0), currentX(baseX), currentY(baseY) {
        
        reward = 200 + rand() % 601; //generez random reward si deadline
        deadline = 10 + rand() % 11;    
    }

    bool isLate(int currentTick) const {
        if (currentTick - creationTick > deadline) {
            return true;  
        } else {
            return false;
        }
    }

    int getLatePenalty(int currentTick) const {
        int ticksLate = (currentTick - creationTick) - deadline;
        if (ticksLate <= 0) return 0;
        return ticksLate * 50; // -50 credite/tick intarizere
    }

    void deliver(int currentTick) {
        if (isLate(currentTick)) {
            status = 3; // intarziat
        } else {
            status = 2; // livrat
        }
    }

    int getId() const { return id; }
    int getClientId() const { return destinationClientId; }
    int getReward() const { return reward; }
    int getDeadline() const { return deadline; }
    int getCreationTick() const { return creationTick; }
    int getStatus() const { return status; }
    int getX() const { return currentX; }
    int getY() const { return currentY; }

    void setPosition(int x, int y) { 
        currentX = x; 
        currentY = y; 
    }
    void setStatus(int newStatus) { status = newStatus; }
};

int Package::nextId = 1;
