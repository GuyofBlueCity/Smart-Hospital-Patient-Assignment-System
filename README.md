# Smart-Hospital-Patient-Assignment-System
This project is designed to assign patients to hospitals optimally so that the maximum number of patients are treated without exceeding hospital bed capacities, while minimizing travel distance

## Description
This project applies classical graph algorithms to optimally assign patients to hospitals while respecting bed capacities and minimizing travel distances. It demonstrates the use of maximum flow algorithms and shortest path algorithms in a real-world healthcare allocation scenario.

## Features
- Assigns patients to hospitals without exceeding capacities.
- Minimizes travel distance for ambulances.
- Classifies and orders patients based on emergency severity.
- Implements multiple graph algorithms for allocation and optimization.

## Algorithms Used
- Ford-Fulkerson / Edmonds-Karp (Max Flow) – Finds maximum patients that can be assigned respecting capacities.
- BFS – Efficiently finds augmenting paths in the residual graph.
- Dijkstra – Computes shortest paths to assign patients to nearest hospitals


## Implementation
- Language: *C++*
- Core focus: performance, modularity, and ease of modification.
- Utilizes adjacency lists, capacity matrices, and residual graphs.

## Code Overview
- Builds a bipartite graph between patients and hospitals.
- Applies Edmonds-Karp to compute maximum flow.
- Greedily assigns patients to the nearest available hospitals.
- Outputs patient-hospital mappings and total assignments.

## Input Structure
1. Number of patients and hospitals  
2. Names of patients and hospitals  
3. Bed capacities for each hospital  
4. Distance matrix (patient → hospital)

## Output
- Maximum number of patients assigned
- Final patient-to-hospital assignment list with distances

## Example Usage
```bash
$ g++ hospital_allocation.cpp -o hospital_allocation
$ ./hospital_allocation
Enter number of patients: 3
Enter number of hospitals: 2
...
Maximum patients assigned: 3/3
Patient Assignments (nearest hospital first):
P1 -> H1 (Distance: 5)
P2 -> H2 (Distance: 7)
P3 -> H1 (Distance: 9)
- Maximum number of patients assigned
- Final patient-to-hospital assignment list with distances
