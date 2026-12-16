#include <iostream>
#include <string>
#include <sstream>
#include <iomanip>
#include <limits>
#include <climits>
#include <fstream>
#include <cstdlib>
using namespace std;
string numberToString(int number) {
    stringstream ss;
    ss << number;
    return ss.str();
}

// Smart Rental Car Management System
// Data Structures: Linked List, Stack, Queue, BST, Min Heap and Graph
// File Handling: cars.txt, customers.txt, transactions.txt,
//                bookings.txt and maintenance.txt
// Data is loaded at startup and saved after every menu operation.

// ================= BRANCH INFORMATION =================

const int BRANCH_COUNT = 6;

string branches[BRANCH_COUNT] = {
    "Islamabad",
    "Rawalpindi",
    "Wah",
    "Taxila",
    "Lahore",
    "Peshawar"
};

// ================= CAR LINKED LIST =================

struct Car {
    int id;
    string model;
    double pricePerDay;
    int branch;
    bool available;
    Car* next;
};

class CarList {
private:
    Car* head;

public:
    CarList() {
        head = NULL;
    }

    Car* find(int id) {
        Car* temp = head;

        while (temp != NULL) {
            if (temp->id == id)
                return temp;

            temp = temp->next;
        }

        return NULL;
    }

    bool add(int id, string model, double price, int branch) {
        if (find(id) != NULL)
            return false;

        Car* newCar = new Car;

        newCar->id = id;
        newCar->model = model;
        newCar->pricePerDay = price;
        newCar->branch = branch;
        newCar->available = true;
        newCar->next = head;

        head = newCar;

        return true;
    }

    void display() {
        Car* temp = head;

        if (temp == NULL) {
            cout << "\nNo cars available.\n";
            return;
        }

        cout << "\n========== CAR RECORDS ==========\n";

        while (temp != NULL) {
            cout << "\nCar ID: " << temp->id;
            cout << "\nModel: " << temp->model;
            cout << "\nPrice Per Day: " << temp->pricePerDay;
            cout << "\nBranch: " << branches[temp->branch];
            cout << "\nStatus: "
                 << (temp->available ? "Available" : "Rented");
            cout << "\n----------------------------\n";

            temp = temp->next;
        }
    }

    Car* getHead() {
        return head;
    }

    void saveToFile() {
        ofstream out("cars.txt");
        Car* temp = head;

        while (temp != NULL) {
            out << temp->id << "|" << temp->model << "|"
                << temp->pricePerDay << "|" << temp->branch << "|"
                << temp->available << endl;
            temp = temp->next;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in("cars.txt");
        string line;

        while (getline(in, line)) {
            stringstream ss(line);
            string idText, model, priceText, branchText, availableText;

            getline(ss, idText, '|');
            getline(ss, model, '|');
            getline(ss, priceText, '|');
            getline(ss, branchText, '|');
            getline(ss, availableText, '|');

            int id = atoi(idText.c_str());
            double price = atof(priceText.c_str());
            int branch = atoi(branchText.c_str());
            int available = atoi(availableText.c_str());

            if (branch >= 0 && branch < BRANCH_COUNT &&
                add(id, model, price, branch)) {
                Car* car = find(id);
                car->available = (available != 0);
            }
        }
        in.close();
    }

    ~CarList() {
        while (head != NULL) {
            Car* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ================= CUSTOMER LINKED LIST =================

struct Customer {
    int id;
    string name;
    string phone;
    Customer* next;
};

class CustomerList {
private:
    Customer* head;

public:
    CustomerList() {
        head = NULL;
    }

    bool add(int id, string name, string phone) {
        Customer* temp = head;

        while (temp != NULL) {
            if (temp->id == id)
                return false;

            temp = temp->next;
        }

        Customer* newCustomer = new Customer;

        newCustomer->id = id;
        newCustomer->name = name;
        newCustomer->phone = phone;
        newCustomer->next = head;

        head = newCustomer;

        return true;
    }

    bool exists(int id) {
        Customer* temp = head;

        while (temp != NULL) {
            if (temp->id == id)
                return true;

            temp = temp->next;
        }

        return false;
    }

    void display() {
        Customer* temp = head;

        if (temp == NULL) {
            cout << "\nNo customers registered.\n";
            return;
        }

        cout << "\n========== CUSTOMERS ==========\n";

        while (temp != NULL) {
            cout << "\nCustomer ID: " << temp->id;
            cout << "\nName: " << temp->name;
            cout << "\nPhone: " << temp->phone;
            cout << "\n----------------------------\n";

            temp = temp->next;
        }
    }

    void saveToFile() {
        ofstream out("customers.txt");
        Customer* temp = head;

        while (temp != NULL) {
            out << temp->id << "|" << temp->name << "|"
                << temp->phone << endl;
            temp = temp->next;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in("customers.txt");
        string line;

        while (getline(in, line)) {
            stringstream ss(line);
            string idText, name, phone;

            getline(ss, idText, '|');
            getline(ss, name, '|');
            getline(ss, phone, '|');

            int id = atoi(idText.c_str());
            if (id > 0)
                add(id, name, phone);
        }
        in.close();
    }

    ~CustomerList() {
        while (head != NULL) {
            Customer* temp = head;
            head = head->next;
            delete temp;
        }
    }
};

// ================= STACK: TRANSACTION HISTORY =================

class TransactionStack {
private:
    string data[100];
    int top;

public:
    TransactionStack() {
        top = -1;
    }

    void push(string transaction) {
        if (top == 99) {
            cout << "\nTransaction history is full.\n";
            return;
        }

        data[++top] = transaction;
    }

    void display() {
        if (top == -1) {
            cout << "\nNo transaction history.\n";
            return;
        }

        cout << "\n========== TRANSACTION HISTORY ==========\n";

        for (int i = top; i >= 0; i--) {
            cout << data[i] << endl;
        }
    }

    void saveToFile() {
        ofstream out("transactions.txt");

        // Save oldest to newest so the stack order is restored on loading.
        for (int i = 0; i <= top; i++) {
            out << data[i] << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in("transactions.txt");
        string line;

        while (getline(in, line)) {
            if (top < 99)
                push(line);
        }
        in.close();
    }
};

// ================= QUEUE: BOOKING REQUESTS =================

struct Booking {
    int customerId;
    int carId;
    int days;
};

class BookingQueue {
private:
    Booking data[100];
    int front;
    int rear;
    int count;

public:
    BookingQueue() {
        front = 0;
        rear = -1;
        count = 0;
    }

    bool enqueue(Booking b) {
        if (count == 100)
            return false;

        rear = (rear + 1) % 100;
        data[rear] = b;
        count++;

        return true;
    }

    bool dequeue(Booking &b) {
        if (count == 0)
            return false;

        b = data[front];

        front = (front + 1) % 100;
        count--;

        return true;
    }

    bool isEmpty() {
        return count == 0;
    }

    void display() {
        if (count == 0) {
            cout << "\nNo pending bookings.\n";
            return;
        }

        cout << "\n========== PENDING BOOKINGS ==========\n";

        for (int i = 0; i < count; i++) {
            int index = (front + i) % 100;

            cout << "\nCustomer ID: " << data[index].customerId;
            cout << "\nCar ID: " << data[index].carId;
            cout << "\nDays: " << data[index].days;
            cout << "\n----------------------------\n";
        }
    }

    void saveToFile() {
        ofstream out("bookings.txt");

        for (int i = 0; i < count; i++) {
            int index = (front + i) % 100;
            out << data[index].customerId << "|"
                << data[index].carId << "|"
                << data[index].days << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in("bookings.txt");
        string line;

        while (getline(in, line)) {
            stringstream ss(line);
            string customerText, carText, daysText;

            getline(ss, customerText, '|');
            getline(ss, carText, '|');
            getline(ss, daysText, '|');

            Booking b;
            b.customerId = atoi(customerText.c_str());
            b.carId = atoi(carText.c_str());
            b.days = atoi(daysText.c_str());

            if (b.customerId > 0 && b.carId > 0 && b.days > 0)
                enqueue(b);
        }
        in.close();
    }
};

// ================= BST: CAR SEARCHING =================

struct BSTNode {
    int id;
    Car* car;
    BSTNode* left;
    BSTNode* right;
};

class CarBST {
private:
    BSTNode* root;

    BSTNode* insertNode(BSTNode* node, Car* car) {
        if (node == NULL) {
            BSTNode* newNode = new BSTNode;

            newNode->id = car->id;
            newNode->car = car;
            newNode->left = NULL;
            newNode->right = NULL;

            return newNode;
        }

        if (car->id < node->id)
            node->left = insertNode(node->left, car);

        else if (car->id > node->id)
            node->right = insertNode(node->right, car);

        return node;
    }

    BSTNode* searchNode(BSTNode* node, int id) {
        if (node == NULL || node->id == id)
            return node;

        if (id < node->id)
            return searchNode(node->left, id);

        return searchNode(node->right, id);
    }

    void inorder(BSTNode* node) {
        if (node == NULL)
            return;

        inorder(node->left);

        cout << "\nCar ID: " << node->id
             << " | Model: " << node->car->model
             << " | Price: " << node->car->pricePerDay
             << " | Status: "
             << (node->car->available ? "Available" : "Rented");

        inorder(node->right);
    }

    void deleteTree(BSTNode* node) {
        if (node == NULL)
            return;

        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }

public:
    CarBST() {
        root = NULL;
    }

    void insert(Car* car) {
        root = insertNode(root, car);
    }

    Car* search(int id) {
        BSTNode* result = searchNode(root, id);

        if (result == NULL)
            return NULL;

        return result->car;
    }

    void display() {
        if (root == NULL) {
            cout << "\nBST is empty.\n";
            return;
        }

        cout << "\n========== CARS SORTED BY ID ==========\n";
        inorder(root);
        cout << endl;
    }

    ~CarBST() {
        deleteTree(root);
    }
};

// ================= MIN HEAP: MAINTENANCE PRIORITY =================

struct Maintenance {
    int carId;
    int priority;
    string problem;
};

class MaintenanceHeap {
private:
    Maintenance heap[100];
    int size;

    void swapItems(int a, int b) {
        Maintenance temp = heap[a];
        heap[a] = heap[b];
        heap[b] = temp;
    }

    void heapifyUp(int index) {
        while (index > 0) {
            int parent = (index - 1) / 2;

            if (heap[parent].priority <= heap[index].priority)
                break;

            swapItems(parent, index);
            index = parent;
        }
    }

    void heapifyDown(int index) {
        while (true) {
            int smallest = index;
            int left = 2 * index + 1;
            int right = 2 * index + 2;

            if (left < size &&
                heap[left].priority < heap[smallest].priority)
                smallest = left;

            if (right < size &&
                heap[right].priority < heap[smallest].priority)
                smallest = right;

            if (smallest == index)
                break;

            swapItems(index, smallest);
            index = smallest;
        }
    }

public:
    MaintenanceHeap() {
        size = 0;
    }

    bool insert(Maintenance m) {
        if (size == 100)
            return false;

        heap[size] = m;
        heapifyUp(size);
        size++;

        return true;
    }

    bool removeHighestPriority(Maintenance &m) {
        if (size == 0)
            return false;

        m = heap[0];

        heap[0] = heap[size - 1];
        size--;

        if (size > 0)
            heapifyDown(0);

        return true;
    }

    void display() {
        if (size == 0) {
            cout << "\nNo maintenance requests.\n";
            return;
        }

        cout << "\n========== MAINTENANCE REQUESTS ==========\n";

        for (int i = 0; i < size; i++) {
            cout << "\nCar ID: " << heap[i].carId;
            cout << "\nPriority: " << heap[i].priority;
            cout << "\nProblem: " << heap[i].problem;
            cout << "\n----------------------------\n";
        }
    }

    void saveToFile() {
        ofstream out("maintenance.txt");

        for (int i = 0; i < size; i++) {
            out << heap[i].carId << "|" << heap[i].priority
                << "|" << heap[i].problem << endl;
        }
        out.close();
    }

    void loadFromFile() {
        ifstream in("maintenance.txt");
        string line;

        while (getline(in, line)) {
            stringstream ss(line);
            string carText, priorityText, problem;

            getline(ss, carText, '|');
            getline(ss, priorityText, '|');
            getline(ss, problem, '|');

            Maintenance m;
            m.carId = atoi(carText.c_str());
            m.priority = atoi(priorityText.c_str());
            m.problem = problem;

            if (m.carId > 0 && m.priority >= 1 && m.priority <= 3)
                insert(m);
        }
        in.close();
    }
};

// ================= GRAPH: BRANCH ROUTES =================

class BranchGraph {
private:
    int adj[BRANCH_COUNT][BRANCH_COUNT];

    void dfsHelper(int vertex, bool visited[]) {
        visited[vertex] = true;

        cout << branches[vertex] << " -> ";

        for (int i = 0; i < BRANCH_COUNT; i++) {
            if (adj[vertex][i] != 0 && !visited[i]) {
                dfsHelper(i, visited);
            }
        }
    }

public:
    BranchGraph() {
        for (int i = 0; i < BRANCH_COUNT; i++) {
            for (int j = 0; j < BRANCH_COUNT; j++) {
                adj[i][j] = 0;
            }
        }

        // Branch connections and sample distances in kilometers

        addEdge(0, 1, 15);
        addEdge(0, 2, 45);
        addEdge(1, 2, 30);
        addEdge(2, 3, 12);
        addEdge(1, 4, 375);
        addEdge(4, 5, 520);
        addEdge(3, 4, 390);
    }

    void addEdge(int u, int v, int distance) {
        adj[u][v] = distance;
        adj[v][u] = distance;
    }

    void showBranches() {
        cout << "\n========== RENTAL BRANCHES ==========\n";

        for (int i = 0; i < BRANCH_COUNT; i++) {
            cout << i + 1 << ". " << branches[i] << endl;
        }
    }

    void BFS(int start) {
        bool visited[BRANCH_COUNT] = {false};
        int q[BRANCH_COUNT];

        int front = 0;
        int rear = 0;

        visited[start] = true;
        q[rear++] = start;

        cout << "\nBFS Traversal:\n";

        while (front < rear) {
            int current = q[front++];

            cout << branches[current] << " -> ";

            for (int i = 0; i < BRANCH_COUNT; i++) {
                if (adj[current][i] != 0 && !visited[i]) {
                    visited[i] = true;
                    q[rear++] = i;
                }
            }
        }

        cout << "END\n";
    }

    void DFS(int start) {
        bool visited[BRANCH_COUNT] = {false};

        cout << "\nDFS Traversal:\n";

        dfsHelper(start, visited);

        cout << "END\n";
    }

    void dijkstra(int start, int destination) {
        int distance[BRANCH_COUNT];
        bool visited[BRANCH_COUNT] = {false};
        int parent[BRANCH_COUNT];

        for (int i = 0; i < BRANCH_COUNT; i++) {
            distance[i] = INT_MAX;
            parent[i] = -1;
        }

        distance[start] = 0;

        for (int count = 0; count < BRANCH_COUNT; count++) {
            int u = -1;

            for (int i = 0; i < BRANCH_COUNT; i++) {
                if (!visited[i] &&
                    (u == -1 || distance[i] < distance[u])) {
                    u = i;
                }
            }

            if (u == -1 || distance[u] == INT_MAX)
                break;

            visited[u] = true;

            for (int v = 0; v < BRANCH_COUNT; v++) {
                if (adj[u][v] != 0 && !visited[v] &&
                    distance[u] + adj[u][v] < distance[v]) {

                    distance[v] = distance[u] + adj[u][v];
                    parent[v] = u;
                }
            }
        }

        if (distance[destination] == INT_MAX) {
            cout << "\nNo route available.\n";
            return;
        }

        int path[BRANCH_COUNT];
        int count = 0;

        int current = destination;

        while (current != -1) {
            path[count++] = current;
            current = parent[current];
        }

        cout << "\nShortest Route:\n";

        for (int i = count - 1; i >= 0; i--) {
            cout << branches[path[i]];

            if (i > 0)
                cout << " -> ";
        }

        cout << "\nTotal Distance: "
             << distance[destination] << " KM\n";
    }
};

// ================= FILE HANDLING =================

void saveAllData(CarList &cars, CustomerList &customers,
                 TransactionStack &transactions, BookingQueue &bookings,
                 MaintenanceHeap &maintenance) {
    cars.saveToFile();
    customers.saveToFile();
    transactions.saveToFile();
    bookings.saveToFile();
    maintenance.saveToFile();
}

// ================= INPUT FUNCTIONS =================

int getInt(string message) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid input. Enter a number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double getDouble(string message) {
    double value;

    while (true) {
        cout << message;

        if (cin >> value && value >= 0) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }

        cout << "Invalid amount. Enter a non-negative number.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string getString(string message) {
    string value;

    cout << message;
    getline(cin, value);

    return value;
}

// ================= MAIN PROGRAM =================

int main() {

    CarList cars;
    CustomerList customers;

    TransactionStack transactions;
    BookingQueue bookings;

    CarBST carTree;
    MaintenanceHeap maintenance;

    BranchGraph graph;

    // Load previously saved records when the program starts.
    cars.loadFromFile();
    customers.loadFromFile();
    transactions.loadFromFile();
    bookings.loadFromFile();
    maintenance.loadFromFile();

    // Rebuild the BST using the cars loaded from the file.
    Car* loadedCar = cars.getHead();
    while (loadedCar != NULL) {
        carTree.insert(loadedCar);
        loadedCar = loadedCar->next;
    }

    cout << "\nSaved project data loaded successfully.\n";

    int choice;

    do {
        cout << "\n\n========================================\n";
        cout << "     SMART RENTAL CAR MANAGEMENT SYSTEM\n";
        cout << "========================================\n";

        cout << "1. Add New Car\n";
        cout << "2. Display All Cars\n";
        cout << "3. Add New Customer\n";
        cout << "4. Display Customers\n";
        cout << "5. Search Car Using BST\n";
        cout << "6. Display Cars Sorted by ID\n";
        cout << "7. Add Booking Request\n";
        cout << "8. Process Next Booking\n";
        cout << "9. Display Pending Bookings\n";
        cout << "10. Return Rented Car\n";
        cout << "11. Display Transaction History\n";
        cout << "12. Add Maintenance Request\n";
        cout << "13. Process Urgent Maintenance\n";
        cout << "14. Display Maintenance Requests\n";
        cout << "15. Show Branches\n";
        cout << "16. BFS Traversal\n";
        cout << "17. DFS Traversal\n";
        cout << "18. Find Shortest Branch Route\n";
        cout << "0. Exit\n";

        cout << "========================================\n";

        choice = getInt("Enter your choice: ");

        switch (choice) {

        // ADD CAR
        case 1: {
            int id = getInt("Enter Car ID: ");

            string model = getString("Enter Car Model: ");

            double price = getDouble("Enter Price Per Day: ");

            graph.showBranches();

            int branch = getInt("Select Branch (1-6): ") - 1;

            if (branch < 0 || branch >= BRANCH_COUNT) {
                cout << "\nInvalid branch.\n";
                break;
            }

            if (cars.add(id, model, price, branch)) {

                Car* newCar = cars.find(id);
                carTree.insert(newCar);

                cout << "\nCar added successfully.\n";

                transactions.push("New Car Added: " + numberToString(id));
            }
            else {
                cout << "\nCar ID already exists.\n";
            }

            break;
        }

        // DISPLAY CARS
        case 2:
            cars.display();
            break;

        // ADD CUSTOMER
        case 3: {
            int id = getInt("Enter Customer ID: ");

            string name = getString("Enter Customer Name: ");

            string phone = getString("Enter Phone Number: ");

            if (customers.add(id, name, phone)) {

                cout << "\nCustomer registered successfully.\n";

                transactions.push("New Customer Registered: " +
                                 numberToString (id));
            }
            else {
                cout << "\nCustomer ID already exists.\n";
            }

            break;
        }

        // DISPLAY CUSTOMERS
        case 4:
            customers.display();
            break;

        // SEARCH CAR USING BST
        case 5: {
            int id = getInt("Enter Car ID to Search: ");

            Car* car = carTree.search(id);

            if (car != NULL) {
                cout << "\nCar Found!\n";
                cout << "Car ID: " << car->id << endl;
                cout << "Model: " << car->model << endl;
                cout << "Price: " << car->pricePerDay << endl;
                cout << "Branch: " << branches[car->branch] << endl;
                cout << "Status: "
                     << (car->available ? "Available" : "Rented") << endl;
            }
            else {
                cout << "\nCar not found.\n";
            }

            break;
        }

        // DISPLAY BST
        case 6:
            carTree.display();
            break;

        // ADD BOOKING
        case 7: {
            Booking b;

            b.customerId = getInt("Enter Customer ID: ");
            b.carId = getInt("Enter Car ID: ");
            b.days = getInt("Enter Rental Days: ");

            if (!customers.exists(b.customerId)) {
                cout << "\nCustomer does not exist.\n";
                break;
            }

            if (cars.find(b.carId) == NULL) {
                cout << "\nCar does not exist.\n";
                break;
            }

            if (b.days <= 0) {
                cout << "\nRental days must be greater than zero.\n";
                break;
            }

            if (bookings.enqueue(b)) {
                cout << "\nBooking request added to queue.\n";
            }
            else {
                cout << "\nBooking queue is full.\n";
            }

            break;
        }

        // PROCESS BOOKING
        case 8: {
            Booking b;

            if (!bookings.dequeue(b)) {
                cout << "\nNo pending bookings.\n";
                break;
            }

            Car* car = cars.find(b.carId);

            if (car == NULL || !customers.exists(b.customerId)) {
                cout << "\nBooking rejected: Invalid customer or car.\n";
                break;
            }

            if (!car->available) {
                cout << "\nBooking rejected: Car is already rented.\n";
                break;
            }

            double total = car->pricePerDay * b.days;

            car->available = false;

            cout << "\n========== BOOKING CONFIRMED ==========\n";
            cout << "Customer ID: " << b.customerId << endl;
            cout << "Car ID: " << b.carId << endl;
            cout << "Rental Days: " << b.days << endl;
            cout << "Total Amount: Rs. " << total << endl;

            transactions.push("Car Booked: " + numberToString(b.carId));

            break;
        }

        // DISPLAY BOOKINGS
        case 9:
            bookings.display();
            break;

        // RETURN CAR
        case 10: {
            int id = getInt("Enter Car ID to Return: ");

            Car* car = cars.find(id);

            if (car == NULL) {
                cout << "\nCar not found.\n";
            }
            else if (car->available) {
                cout << "\nThis car is not currently rented.\n";
            }
            else {
                car->available = true;

                cout << "\nCar returned successfully.\n";

                transactions.push("Car Returned: " + numberToString(id));
            }

            break;
        }

        // TRANSACTION HISTORY
        case 11:
            transactions.display();
            break;

        // ADD MAINTENANCE
        case 12: {
            Maintenance m;

            m.carId = getInt("Enter Car ID: ");

            if (cars.find(m.carId) == NULL) {
                cout << "\nCar not found.\n";
                break;
            }

            m.problem = getString("Enter Maintenance Problem: ");

            m.priority = getInt(
                "Enter Priority (1=High, 2=Medium, 3=Low): ");

            if (m.priority < 1 || m.priority > 3) {
                cout << "\nInvalid priority.\n";
                break;
            }

            if (maintenance.insert(m)) {
                cout << "\nMaintenance request added.\n";
            }
            else {
                cout << "\nMaintenance heap is full.\n";
            }

            break;
        }

        // PROCESS MAINTENANCE
        case 13: {
            Maintenance m;

            if (maintenance.removeHighestPriority(m)) {

                cout << "\n========== URGENT MAINTENANCE ==========\n";
                cout << "Car ID: " << m.carId << endl;
                cout << "Problem: " << m.problem << endl;
                cout << "Priority: " << m.priority << endl;

                transactions.push("Maintenance Processed: " + numberToString(m.carId));
            }
            else {
                cout << "\nNo maintenance requests.\n";
            }

            break;
        }

        // DISPLAY MAINTENANCE
        case 14:
            maintenance.display();
            break;

        // SHOW BRANCHES
        case 15:
            graph.showBranches();
            break;

        // BFS
        case 16: {
            graph.showBranches();

            int start = getInt("Enter Starting Branch (1-6): ") - 1;

            if (start >= 0 && start < BRANCH_COUNT)
                graph.BFS(start);
            else
                cout << "\nInvalid branch.\n";

            break;
        }

        // DFS
        case 17: {
            graph.showBranches();

            int start = getInt("Enter Starting Branch (1-6): ") - 1;

            if (start >= 0 && start < BRANCH_COUNT)
                graph.DFS(start);
            else
                cout << "\nInvalid branch.\n";

            break;
        }

        // SHORTEST ROUTE
        case 18: {
            graph.showBranches();

            int start = getInt("Enter Starting Branch (1-6): ") - 1;

            int destination = getInt("Enter Destination Branch (1-6): ") - 1;

            if (start >= 0 && start < BRANCH_COUNT &&
                destination >= 0 && destination < BRANCH_COUNT) {

                graph.dijkstra(start, destination);
            }
            else {
                cout << "\nInvalid branch selection.\n";
            }

            break;
        }

        case 0:
            cout << "\nThank you for using Rental Car Management System!\n";
            break;

        default:
            cout << "\nInvalid choice. Try again.\n";
        }

        // Save all records after every menu operation.
        saveAllData(cars, customers, transactions, bookings, maintenance);

    } while (choice != 0);

    return 0;
}
