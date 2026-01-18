#pragma once
#include "Agent.h"
#include "Drona.h"
#include "Robot.h"
#include "Scuter.h"
#include <vector>
#include <string>
#include <iostream>
#include <algorithm>
#include <stdexcept>
using namespace std;

class AgentFactory {
public:
    static Agent* createAgent(string type) { //creare de agent dupa nume
        if (type == "DRONE" || type == "D" || type == "d") {
            return new Drone();
        }
        else if (type == "ROBOT" || type == "R" || type == "r") {
            return new Robot();
        }
        else if (type == "SCOOTER" || type == "S" || type == "SCUTER" || type == "s") {
            return new Scooter();
        }
        else {
            throw invalid_argument("Tip de agent necunoscut: " + type);
        }
    }

    static vector<Agent*> createFleet(int dronesCount, int robotsCount, int scootersCount) { //creez o flota de agenti
        vector<Agent*> fleet;

        for (int i = 0; i < dronesCount; i++) fleet.push_back(new Drone());
        for (int i = 0; i < robotsCount; i++) fleet.push_back(new Robot());
        for (int i = 0; i < scootersCount; i++) fleet.push_back(new Scooter());

        return fleet;
    }

    static void printFleetStats(const vector<Agent*>& fleet) { //afisez niste informatii despre agentii creati
        int drones = 0, robots = 0, scooters = 0;
        int alive = 0, dead = 0;
        double totalCost = 0.0;

        for (const Agent* agent : fleet) {
            if (agent->getType() == "DRONE") drones++;
            else if (agent->getType() == "ROBOT") robots++;
            else if (agent->getType() == "SCOOTER") scooters++;

            if (agent->isDead()) dead++;
            else alive++;

            totalCost += agent->getCostPerTick();
        }

        cout << "\nSTATISTICI AGENTI CREATI:\n";
        cout << "   Total agenti: " << fleet.size() << "\n";
        cout << "    Drone:   " << drones << " (cost: " << (drones * 15) << "/tick)\n";
        cout << "    Roboti:  " << robots << " (cost: " << (robots * 1) << "/tick)\n";
        cout << "    Scutere: " << scooters << " (cost: " << (scooters * 4) << "/tick)\n";
        cout << "   Activi: " << alive << "   Morti: " << dead << "\n";
        cout << "   Cost total/tick: " << totalCost << "\n\n";
    }
};