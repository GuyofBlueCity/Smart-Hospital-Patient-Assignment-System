#include <bits/stdc++.h>
using namespace std;
// -----------------------------
// Edmonds-Karp BFS
// -----------------------------
bool bfs(int S, int T, vector<vector<int>> &residual, vector<int> &parent, vector<vector<int>> &adj) {
    fill(parent.begin(), parent.end(), -1);
    queue<int> q;
    q.push(S);
    parent[S] = -2; // mark source as visited
    while(!q.empty()) {
        int u = q.front(); q.pop();
        for(int v: adj[u]) {
            if(parent[v]==-1 && residual[u][v]>0) {
                parent[v] = u;
                if(v==T) return true; // found path to sink
                q.push(v);
            }
        }
    }
    return false;
}

// -----------------------------
// Main
// -----------------------------
int main() {
    int numPatients, numHospitals;
    cout << "Enter number of patients: ";
    cin >> numPatients;
    cout << "Enter number of hospitals: ";
    cin >> numHospitals;

    vector<string> patients(numPatients), hospitals(numHospitals);
    cout << "Enter patient names:\n";
    for(int i=0;i<numPatients;i++) cin >> patients[i];
    cout << "Enter hospital names:\n";
    for(int i=0;i<numHospitals;i++) cin >> hospitals[i];

    // Hospital capacities
    map<string,int> hospital_capacity;
    cout << "Enter bed capacity for each hospital:\n";
    for(int i=0;i<numHospitals;i++) {
        int cap;
        cin >> cap;
        hospital_capacity[hospitals[i]] = cap;
    }


    // Distances patient -> hospital
    map<string,map<string,int>> distances;
    cout << "Enter distances from each patient to each hospital:\n";
    for(auto &p: patients) {
        for(auto &h: hospitals) {
            int d;
            cout << "Distance " << p << " -> " << h << ": ";
            cin >> d;
            distances[p][h] = d;
        }
    }

    // Node indexing
    int S = 0;
    int T = numPatients + numHospitals + 1;
    int N = T + 1; // total nodes
    vector<int> P_idx(numPatients+1), H_idx(numHospitals+1);
    for(int i=0;i<numPatients;i++) P_idx[i] = i+1;
    for(int i=0;i<numHospitals;i++) H_idx[i] = numPatients + 1 + i;

    // Build capacity matrix and adjacency
    vector<vector<int>> capacity(N, vector<int>(N,0)), residual(N, vector<int>(N,0));
    vector<vector<int>> adj(N);
    
    // Source -> Patients
    for(int i=0;i<numPatients;i++) {
        capacity[S][P_idx[i]] = 1;
        adj[S].push_back(P_idx[i]);
        adj[P_idx[i]].push_back(S);
    }

    // Patients -> Hospitals
    for(int i=0;i<numPatients;i++) {
        for(int j=0;j<numHospitals;j++) {
            capacity[P_idx[i]][H_idx[j]] = 1;
            adj[P_idx[i]].push_back(H_idx[j]);
            adj[H_idx[j]].push_back(P_idx[i]);
        }
    }

    // Hospitals -> Sink
    for(int j=0;j<numHospitals;j++) {
        capacity[H_idx[j]][T] = hospital_capacity[hospitals[j]];
        adj[H_idx[j]].push_back(T);
        adj[T].push_back(H_idx[j]);
    }

    residual = capacity;




    // -----------------------------
    // Max-Flow Edmonds-Karp
    // -----------------------------
    vector<int> parent(N);
    int maxFlow = 0;
    while(bfs(S,T,residual,parent,adj)) {
        int path_flow = INT_MAX;
        int v = T;
        while(v != S) {
            int u = parent[v];
            path_flow = min(path_flow,residual[u][v]);
            v = u;
        }
        v = T;
        while(v != S) {
            int u = parent[v];
            residual[u][v] -= path_flow;
            residual[v][u] += path_flow;
            v = u;
        }
        maxFlow += path_flow;
    }

    cout << "\nMaximum patients assigned: " << maxFlow << "/" << numPatients << "\n";

 
   // -----------------------------
    // Assign nearest hospital (Dijkstra)
    // -----------------------------
    map<string,string> assignedHospital;
    map<string,int> remainingBeds = hospital_capacity;
    int remainingFlow = maxFlow;

    for(auto &p:patients){
        if(remainingFlow<=0) break;
        int bestDist = INT_MAX;
        string bestHosp = "";
        for(auto &h:hospitals){
            if(remainingBeds[h]>0 && distances[p][h]<bestDist){
                bestDist = distances[p][h];
                bestHosp = h;
            }
        }
        if(bestHosp!="") {
            assignedHospital[p] = bestHosp;
            remainingBeds[bestHosp]--;
            remainingFlow--;
        }
    }

    // Print assignment
    cout << "\nPatient Assignments (nearest hospital first):\n";
    for(auto &p:patients){
        if(assignedHospital.find(p)!=assignedHospital.end())
            cout << p << " -> " << assignedHospital[p] << " (Distance: " 
                 << distances[p][assignedHospital[p]] << ")\n";
        else
            cout << p << " -> Not Assigned\n";
    }

    return 0;
}
