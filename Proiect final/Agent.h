#pragma once
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>
using namespace std;

class Agent {
protected:
    int id;                          
    static int nextId;

    int x, y;                        
    int targetX, targetY;            

    int battery;                     
    int maxBattery;                  
    int consumption;                 

    int speed;                       
    double costPerTick;              
    int capacity;                   

    int state;   // 0=idle, 1=moving, 2=charging, 3=dead

    vector<int> packages;       
    int totalDistance;               
    int deliveries;                  

    int baseX, baseY;

public:
    Agent(int maxBat, int spd, int cons, double cost, int cap) {
        id = nextId++;
        x = 0;
        y = 0;
        targetX = 0;
        targetY = 0;
        
        battery = maxBat;
        maxBattery = maxBat;
        consumption = cons;
        
        speed = spd;
        costPerTick = cost;
        capacity = cap;
        
        state = 0;
        totalDistance = 0;
        deliveries = 0;
        
        baseX = 0;
        baseY = 0;
    }

    virtual ~Agent() = default;

    virtual void move(int destX, int destY, const vector<vector<char>>& map) = 0;
    virtual char getSymbol() const = 0;
    virtual string getType() const = 0;
    virtual bool canFlyOverWalls() const = 0;

    void tick(const vector<vector<char>>& map) {
        int batteryBefore = battery;
        if (state == 0) { // idle
            if (isAtBase()) {
                charge();
                if (battery > batteryBefore) {
                cout << getType() << " " << id 
                     << " se incarca in baza: de la " << batteryBefore << " la " 
                     << getBattery() << "%\n";
            }
            }
        }
        else if (state == 1) { // move
            move(targetX, targetY, map);
            if (battery <= 0) {
                state = 3; 
                battery = 0;
            }
            if (x == targetX && y == targetY) {
                state = 0;
                cout << getType() << " " << id 
                 << " a ajuns la destinatie (" << x << ", " << y 
                 << ") , Baterie: " << getBattery() << "\n";
                if (isAtBase()) {
                    state = 2; // charging
                }
            }else{
                if (battery != batteryBefore) {
                cout << getType() << " " << id 
                     << " se deplaseaza: (" << x << ", " << y 
                     << ") , Baterie: de la " << batteryBefore << " la " 
                     << getBattery() << "\n";
            }
        }
    }
        else if (state == 2) { // charg
            charge();
            cout << getType() << " " << id 
             << " se incarca: de la " << batteryBefore << " la " 
             << getBattery() << "\n";
            if (battery >= maxBattery) {
                state = 0;
            }
        }
    }

    void charge() {
        //incarcare cu 25% /tick
        int chargeAmount = maxBattery / 4;
        battery = min(maxBattery, battery + chargeAmount);
    }

    void setTarget(int destX, int destY) {
        targetX = destX;
        targetY = destY;
        if (state != 3) {
            state = 1;
        }
    }

    bool needsCharging() const {
        int procent = (battery * 100) / maxBattery;
        if (procent < 30) {
            return true;
        } else {
            return false;
}
    }
    
    bool canReachDestination(int destX, int destY) const {
        int distance = abs(destX - x) + abs(destY - y);
        int ticksNeeded = (distance + speed - 1) / speed;
        int batteryNeeded = ticksNeeded * consumption;
        batteryNeeded = (int)(batteryNeeded * (130/100)); //baterie de siguranta (30%)
        if (battery >= batteryNeeded) {
            return true;
        } else {
            return false;
        }
    }

    bool canTakePackage() const {
        if (state == 3) 
            return false;
        if (packages.size() >= capacity) 
            return false;
        return true;
    }

    void addPackage(int packageId) {
        if (canTakePackage()) {
            packages.push_back(packageId);
        }
    }

    void removePackage(int packageId) {
        for (size_t i = 0; i < packages.size(); i++) {
            if (packages[i] == packageId) {
                packages.erase(packages.begin() + i);
                break; 
            }
        }
    }

    void clearPackages() {
        packages.clear();
    }

    string getStateString() const {
        if (state == 0) 
            return "IDLE";
        if (state == 1) 
            return "MOVING";
        if (state == 2) 
            return "CHARGING";
        if (state == 3) 
            return "DEAD";
        return "IDK";
    }

    void printStatus() const {
        cout << getType() << " " << id 
             << "Pos:(" << x << "," << y << ") "
             << "Bat:" << getBattery() << " "
             << "State:" << getStateString() << " "
             << "Packages:" << packages.size() << "/" << capacity << endl;
    }
    bool isAtBase() const {
        if (x == baseX && y == baseY) {
            return true;
        } else {
            return false;
        }
    }

    void setBasePosition(int bx, int by) {
        baseX = bx;
        baseY = by;
    }

    int getBaseX() const { return baseX; }
    int getBaseY() const { return baseY; }
    int getId() const { return id; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getBattery() const { return battery; }
    int getMaxBattery() const { return maxBattery; }
    int getSpeed() const { return speed; }
    int getConsumption() const { return consumption; }
    double getCostPerTick() const { return costPerTick; }
    int getCapacity() const { return capacity; }
    int getState() const { return state; }
    const vector<int>& getPackages() const { return packages; }
    int getTotalDistance() const { return totalDistance; }
    int getDeliveries() const { return deliveries; }
    
    bool isDead() const { return state == 3; }
    bool isIdle() const { return state == 0; }
    bool isMoving() const { return state == 1; }
    bool isCharging() const { return state == 2; }
    
    int getBatteryPercent() const {
        return (battery * 100) / maxBattery;
    }
    
    void setState(int newState) { state = newState; }
    void setPosition(int newX, int newY) { 
        x = newX; 
        y = newY; 
    }
    void setX(int newX) { x = newX; }
    void setY(int newY) { y = newY; }
    void incrementDeliveries() { deliveries++; }
    void addDistance(int dist) { totalDistance += dist; }
};

int Agent::nextId = 1;