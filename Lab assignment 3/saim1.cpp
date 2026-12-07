




#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
using namespace std;

// Structure of Plane
struct Plane {
    string name;
    int fuel;
    int time;
    int passengers;

    // Constructor
    Plane(string n, int f, int t, int p) {
        name = n;
        fuel = f;
        time = t;
        passengers = p;
    }
};

// 1 = Fuel, 2 = Time, 3 = Passengers
int criteria = 1;

// Function to select priority key
int key(const Plane &p) {

    if (criteria == 1)
        return p.fuel;

    if (criteria == 2)
        return p.time;

    return p.passengers;
}

// Check priority
bool hasPriority(const Plane &a, const Plane &b) {
    return key(a) < key(b);
}

// Min Heap
vector<Plane> heap;

// Insert Plane
void insertPlane(Plane p) {

    heap.push_back(p);

    int i = heap.size() - 1;

    while (i > 0 && hasPriority(heap[i], heap[(i - 1) / 2])) {

        swap(heap[i], heap[(i - 1) / 2]);

        i = (i - 1) / 2;
    }
}

// Delete Minimum
Plane deleteMin() {

    Plane top = heap[0];

    heap[0] = heap.back();

    heap.pop_back();

    int i = 0;
    int n = heap.size();

    while (true) {

        int l = 2 * i + 1;
        int r = 2 * i + 2;
        int best = i;

        if (l < n && hasPriority(heap[l], heap[best]))
            best = l;

        if (r < n && hasPriority(heap[r], heap[best]))
            best = r;

        if (best == i)
            break;

        swap(heap[i], heap[best]);

        i = best;
    }

    return top;
}

// Print Heap Tree
void printTree(int i, int level) {

    if (i >= (int)heap.size())
        return;

    printTree(2 * i + 2, level + 1);

    for (int k = 0; k < level; k++)
        cout << "        ";

    cout << heap[i].name << " (" << key(heap[i]) << ")\n";

    printTree(2 * i + 1, level + 1);
}

// Run Different Priorities
void run(int c, string title, vector<Plane> planes) {

    criteria = c;

    heap.clear();

    cout << "==================================================\n";
    cout << title << "\n";
    cout << "==================================================\n";

    // Insert all planes
    for (int i = 0; i < planes.size(); i++) {
        insertPlane(planes[i]);
    }

    // Display Min Heap
    cout << "Min Heap (tree format):\n";

    printTree(0, 0);

    // Landing Order
    cout << "\nLanding order:\n";

    int n = 1;

    while (!heap.empty()) {

        Plane p = deleteMin();

        cout << n++ << ". " << p.name
             << " (Fuel: " << p.fuel
             << ", Time: " << p.time
             << ", Passengers: " << p.passengers << ")\n";
    }

    cout << "\n";
}

int main() {

    // Create Plane List
    vector<Plane> planes;

    planes.push_back(Plane("PK101", 50, 30, 180));
    planes.push_back(Plane("PK202", 20, 45, 120));
    planes.push_back(Plane("PK303", 80, 10, 250));
    planes.push_back(Plane("PK404", 35, 25, 90));
    planes.push_back(Plane("PK505", 15, 60, 300));
    planes.push_back(Plane("PK606", 60, 15, 150));

    // Fuel Priority
    run(1, "FUEL PRIORITY (least fuel lands first)", planes);

    // Time Priority
    run(2, "TIME PRIORITY (least arrival time lands first)", planes);

    // Passenger Priority
    run(3, "PASSENGER PRIORITY (fewest passengers lands first)", planes);

    return 0;
}

