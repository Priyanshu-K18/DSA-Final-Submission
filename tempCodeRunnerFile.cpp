#include <bits/stdc++.h>
#include "graph.h"
#include "priority_dispatch.h"
#include "disaster_manager.h"

using namespace std;

// Input file formats (simple):
// input/city_map.txt:
//
// # nodes edges
// N M
// u v w
// u v w
// ...
//
// input/teams.txt:
// TeamName node
// TeamName node
//
// input/events.txt:
// lines beginning with
// DISASTER node urgency id
// or
// BLOCK u v
//
// Example files provided in input/ folder below.

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    // Paths
    string cityMapFile = "input/city_map.txt";
    string teamsFile = "input/teams.txt";
    string eventsFile = "input/events.txt";
    string logFile = "logs/simulation_log.txt";
    string reportFile = "output/report.txt";

    // Prepare manager
    DisasterManager manager;
    manager.openLog(logFile);

    // Read city map
    ifstream fcity(cityMapFile);
    if (!fcity.is_open()) {
        cerr << "Failed to open " << cityMapFile << "\n";
        return 1;
    }
    int N,M;
    fcity >> N >> M;
    Graph g(N);
    for(int i=0;i<M;i++){
        int u,v,w;
        fcity >> u >> v >> w;
        g.addEdge(u,v,w);
    }
    manager.initGraph(g);
    fcity.close();

    // Read teams
    ifstream fteams(teamsFile);
    if (!fteams.is_open()) {
        cerr << "Failed to open " << teamsFile << "\n";
        return 1;
    }
    string tname;
    int tnode;
    while(fteams >> tname >> tnode) {
        manager.addTeam(Team(tname, tnode));
    }
    fteams.close();

    // Read events (DISASTER or BLOCK). DISASTER lines pushed into PQ; BLOCK applied immediately.
    ifstream fevents(eventsFile);
    if (!fevents.is_open()) {
        cerr << "Failed to open " << eventsFile << "\n";
        return 1;
    }
    string line;
    int disasterCounter = 0;
    while(getline(fevents, line)) {
        if (line.empty()) continue;
        if (line[0]=='#') continue;
        stringstream ss(line);
        string type; ss >> type;
        if (type == "DISASTER") {
            int node, urgency;
            int id = ++disasterCounter;
            ss >> node >> urgency;
            manager.pushDisaster(Disaster(node, urgency, id));
        } else if (type == "BLOCK") {
            int u,v; ss >> u >> v;
            manager.blockEdge(u,v);
        } else {
            // ignore unknown
        }
    }
    fevents.close();

    // Log initial state
    manager.logfile << "Initial teams:\n";
    for (auto &tn : manager.teamOrder) {
        const Team &t = manager.teams[tn];
        manager.logfile << t.name << " at node " << t.location << "\n";
    }
    manager.logfile << "Starting simulation...\n";

    // Run simulation
    manager.simulate();

    // Write report
    manager.writeReport(reportFile);

    // Close log
    manager.closeLog();

    cout << "Simulation finished. Log -> " << logFile << " Report -> " << reportFile << "\n";
    return 0;
}