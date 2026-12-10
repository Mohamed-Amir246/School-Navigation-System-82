#include <iostream>
#include <string>
using namespace std;

struct EdgeNode {
    int neighborID;
    EdgeNode* next;
};

bool searchEdge(EdgeNode* head, int targetID) {
    EdgeNode* current = head;
    while (current != NULL) {
        if (current->neighborID == targetID) {
            return true;
        }
        current = current->next;
    }
    return false;
}

void insertEdge(EdgeNode*& head, int targetID) {
    if (searchEdge(head, targetID)) {
        cout << "Road already exists!\n";
        return;
    }

    EdgeNode* newNode = new EdgeNode;
    newNode->neighborID = targetID;
    newNode->next = NULL;

    if (head == NULL) {
        head = newNode;
    }
    else {
        EdgeNode* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newNode;
    }
}

void deleteEdge(EdgeNode*& head, int targetID) {
    EdgeNode* temp = head;
    EdgeNode* prev = NULL;

    if (temp != NULL && temp->neighborID == targetID) {
        head = temp->next;
        delete temp;
        return;
    }

    while (temp != NULL && temp->neighborID != targetID) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        return;
    }

    prev->next = temp->next;
    delete temp;
}

void clearEdges(EdgeNode*& head) {
    while (head != NULL) {
        EdgeNode* temp = head;
        head = head->next;
        delete temp;
    }
}

void displayEdges(EdgeNode* head) {
    if (head == NULL) {
        cout << "No connected roads";
        return;
    }

    EdgeNode* temp = head;
    while (temp != NULL) {
        cout << temp->neighborID;
        if (temp->next != NULL) {
            cout << " -> ";
        }
        temp = temp->next;
    }
}

void sortEdges(EdgeNode* head) {
    for (EdgeNode* i = head; i != NULL; i = i->next) {
        EdgeNode* minNode = i;
        for (EdgeNode* j = i->next; j != NULL; j = j->next) {
            if (j->neighborID < minNode->neighborID) {
                minNode = j;
            }
        }
        int temp = i->neighborID;
        i->neighborID = minNode->neighborID;
        minNode->neighborID = temp;
    }
}

struct LocationNode {
    int id;
    string name;
    EdgeNode* adjHead;
    LocationNode* left;
    LocationNode* right;

    LocationNode(int id, string name) {
        this->id = id;
        this->name = name;
        this->adjHead = NULL;
        this->left = NULL;
        this->right = NULL;
    }
};

LocationNode* searchLocation(LocationNode* root, int key) {
    if (root == NULL || root->id == key) {
        return root;
    }
    if (key > root->id) {
        return searchLocation(root->right, key);
    }
    else {
        return searchLocation(root->left, key);
    }
}

LocationNode* insertLocation(LocationNode* root, int id, string name) {
    if (root == NULL) {
        return new LocationNode(id, name);
    }
    if (id < root->id) {
        root->left = insertLocation(root->left, id, name);
    }
    else if (id > root->id) {
        root->right = insertLocation(root->right, id, name);
    }
    return root;
}

int countLocations(LocationNode* root) {
    if (root == NULL) {
        return 0;
    }
    return 1 + countLocations(root->left) + countLocations(root->right);
}

void inorderLocations(LocationNode* root) {
    if (root == NULL) {
        return;
    }
    inorderLocations(root->left);
    cout << "[" << root->id << "] " << root->name << " | Roads: ";
    displayEdges(root->adjHead);
    cout << endl;
    inorderLocations(root->right);
}

void preorderLocations(LocationNode* root) {
    if (root == NULL) {
        return;
    }
    cout << "[" << root->id << "] " << root->name << endl;
    preorderLocations(root->left);
    preorderLocations(root->right);
}

LocationNode* getSuccessor(LocationNode* curr) {
    curr = curr->right;
    while (curr != NULL && curr->left != NULL) {
        curr = curr->left;
    }
    return curr;
}

LocationNode* deleteLocation(LocationNode* root, int x) {
    if (root == NULL) {
        return root;
    }

    if (root->id > x) {
        root->left = deleteLocation(root->left, x);
    }
    else if (root->id < x) {
        root->right = deleteLocation(root->right, x);
    }
    else {
        if (root->left == NULL) {
            LocationNode* temp = root->right;
            clearEdges(root->adjHead);
            delete root;
            return temp;
        }
        if (root->right == NULL) {
            LocationNode* temp = root->left;
            clearEdges(root->adjHead);
            delete root;
            return temp;
        }

        clearEdges(root->adjHead);
        LocationNode* succ = getSuccessor(root);
        root->id = succ->id;
        root->name = succ->name;
        root->adjHead = succ->adjHead;
        succ->adjHead = NULL;
        root->right = deleteLocation(root->right, succ->id);
    }
    return root;
}

const int MAX_SIZE = 100;

int stackArr[MAX_SIZE];
int topIdx = -1;

bool isStackEmpty() {
    return topIdx == -1;
}

bool isStackFull() {
    return topIdx == MAX_SIZE - 1;
}

int stackSize() {
    return topIdx + 1;
}

void push(int val) {
    if (isStackFull()) {
        cout << "Stack is full!\n";
        return;
    }
    topIdx++;
    stackArr[topIdx] = val;
}

void pop() {
    if (isStackEmpty()) {
        cout << "Stack is empty!\n";
        return;
    }
    topIdx--;
}

int peekStack() {
    if (isStackEmpty()) {
        return -1;
    }
    return stackArr[topIdx];
}

int queueArr[MAX_SIZE];
int frontIdx = -1;
int rearIdx = -1;

bool isQueueEmpty() {
    return (frontIdx == -1 || frontIdx > rearIdx);
}

bool isQueueFull() {
    return rearIdx == MAX_SIZE - 1;
}

int queueSize() {
    if (isQueueEmpty()) {
        return 0;
    }
    return (rearIdx - frontIdx + 1);
}

void enqueue(int val) {
    if (isQueueFull()) {
        cout << "Queue is full!\n";
        return;
    }
    if (frontIdx == -1) {
        frontIdx = 0;
    }
    rearIdx++;
    queueArr[rearIdx] = val;
}

void dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue is empty!\n";
        return;
    }
    frontIdx++;
    if (frontIdx > rearIdx) {
        frontIdx = -1;
        rearIdx = -1;
    }
}

int frontQueue() {
    if (isQueueEmpty()) {
        return -1;
    }
    return queueArr[frontIdx];
}

void removeEdgeFromAll(LocationNode* root, int deletedID) {
    if (root == NULL) {
        return;
    }
    deleteEdge(root->adjHead, deletedID);
    removeEdgeFromAll(root->left, deletedID);
    removeEdgeFromAll(root->right, deletedID);
}

bool isVisited(int visited[], int count, int id) {
    for (int i = 0; i < count; i++) {
        if (visited[i] == id) {
            return true;
        }
    }
    return false;
}

void dfsExplore(LocationNode* root, int startID) {
    LocationNode* startNode = searchLocation(root, startID);
    if (startNode == NULL) {
        cout << "Start location ID not found!\n";
        return;
    }

    int visited[MAX_SIZE];
    int visitedCount = 0;

    topIdx = -1;
    push(startID);

    cout << "DFS Path (Initial Stack Size: " << stackSize() << "): ";
    while (!isStackEmpty()) {
        int currentID = peekStack();
        pop();

        if (!isVisited(visited, visitedCount, currentID)) {
            visited[visitedCount] = currentID;
            visitedCount++;

            LocationNode* currLoc = searchLocation(root, currentID);
            if (currLoc != NULL) {
                cout << "[" << currLoc->id << " " << currLoc->name << "] ";

                EdgeNode* edge = currLoc->adjHead;
                while (edge != NULL) {
                    if (!isVisited(visited, visitedCount, edge->neighborID)) {
                        push(edge->neighborID);
                    }
                    edge = edge->next;
                }
            }
        }
    }
    cout << "\nTotal Visited: " << visitedCount << " | Remaining Stack Size: " << stackSize() << endl;
}

void bfsExplore(LocationNode* root, int startID) {
    LocationNode* startNode = searchLocation(root, startID);
    if (startNode == NULL) {
        cout << "Start location ID not found!\n";
        return;
    }

    int visited[MAX_SIZE];
    int visitedCount = 0;

    frontIdx = -1;
    rearIdx = -1;

    visited[visitedCount] = startID;
    visitedCount++;
    enqueue(startID);

    cout << "BFS Path (Initial Queue Size: " << queueSize() << "): ";
    while (!isQueueEmpty()) {
        int currentID = frontQueue();
        dequeue();

        LocationNode* currLoc = searchLocation(root, currentID);
        if (currLoc != NULL) {
            cout << "[" << currLoc->id << " " << currLoc->name << "] ";

            EdgeNode* edge = currLoc->adjHead;
            while (edge != NULL) {
                if (!isVisited(visited, visitedCount, edge->neighborID)) {
                    visited[visitedCount] = edge->neighborID;
                    visitedCount++;
                    enqueue(edge->neighborID);
                }
                edge = edge->next;
            }
        }
    }
    cout << "\nTotal Visited: " << visitedCount << " | Remaining Queue Size: " << queueSize() << endl;
}

int getValidInt() {
    int num;
    while (!(cin >> num)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input! Please enter a valid number: ";
    }
    return num;
}

int main() {
    LocationNode* root = NULL;

    root = insertLocation(root, 20, "SS");
    root = insertLocation(root, 10, "Main Gate");
    root = insertLocation(root, 30, "Central Library");
    root = insertLocation(root, 25, "PH");
    root = insertLocation(root, 40, "MC");

    LocationNode* n10 = searchLocation(root, 10);
    LocationNode* n20 = searchLocation(root, 20);
    LocationNode* n25 = searchLocation(root, 25);
    LocationNode* n30 = searchLocation(root, 30);

    insertEdge(n10->adjHead, 30);
    insertEdge(n10->adjHead, 20);
    insertEdge(n20->adjHead, 25);
    insertEdge(n25->adjHead, 40);
    insertEdge(n30->adjHead, 40);
    insertEdge(n30->adjHead, 10);

    int choice;
    do {
        cout << "\n========================================\n";
        cout << "   Campus Navigation Explorer (Total: " << countLocations(root) << ")\n";
        cout << "========================================\n";
        cout << "1. Add New Location\n";
        cout << "2. Search Location by ID\n";
        cout << "3. Update Location Name\n";
        cout << "4. Delete Location\n";
        cout << "5. Add One-Way Road (From -> To)\n";
        cout << "6. Remove One-Way Road (From -> To)\n";
        cout << "7. Sort Roads of a Location\n";
        cout << "8. Display All Locations (Sorted by ID)\n";
        cout << "9. Display Tree Structure (Preorder)\n";
        cout << "10. Explore Campus Depth-First (DFS)\n";
        cout << "11. Explore Campus Breadth-First (BFS)\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        choice = getValidInt();

        if (choice == 1) {
            int id;
            string name;
            cout << "Enter Location ID: ";
            id = getValidInt();
            if (searchLocation(root, id) != NULL) {
                cout << "Error: Location ID already exists!\n";
            }
            else {
                cout << "Enter Location Name: ";
                cin.ignore(1000, '\n');
                getline(cin, name);
                root = insertLocation(root, id, name);
                cout << "Location added successfully.\n";
            }
        }
        else if (choice == 2) {
            int id;
            cout << "Enter Location ID to search: ";
            id = getValidInt();
            LocationNode* found = searchLocation(root, id);
            if (found == NULL) {
                cout << "Location not found.\n";
            }
            else {
                cout << "Found -> [" << found->id << "] " << found->name << " | Roads: ";
                displayEdges(found->adjHead);
                cout << endl;
            }
        }
        else if (choice == 3) {
            int id;
            cout << "Enter Location ID to update: ";
            id = getValidInt();
            LocationNode* found = searchLocation(root, id);
            if (found == NULL) {
                cout << "Location not found.\n";
            }
            else {
                string newName;
                cout << "Current Name: " << found->name << "\nEnter New Name: ";
                cin.ignore(1000, '\n');
                getline(cin, newName);
                found->name = newName;
                cout << "Location updated successfully.\n";
            }
        }
        else if (choice == 4) {
            if (root == NULL) {
                cout << "Campus map is empty!\n";
            }
            else {
                int id;
                cout << "Enter Location ID to delete: ";
                id = getValidInt();
                if (searchLocation(root, id) == NULL) {
                    cout << "Location ID not found.\n";
                }
                else {
                    removeEdgeFromAll(root, id);
                    root = deleteLocation(root, id);
                    cout << "Location and its connected roads deleted.\n";
                }
            }
        }
        else if (choice == 5) {
            int fromID, toID;
            cout << "Enter Source Location ID: ";
            fromID = getValidInt();
            cout << "Enter Destination Location ID: ";
            toID = getValidInt();

            LocationNode* src = searchLocation(root, fromID);
            LocationNode* dest = searchLocation(root, toID);

            if (src == NULL || dest == NULL) {
                cout << "Error: One or both locations do not exist!\n";
            }
            else if (fromID == toID) {
                cout << "Error: Cannot connect a location to itself!\n";
            }
            else if (searchEdge(src->adjHead, toID)) {
                cout << "Error: Road already exists!\n";
            }
            else {
                insertEdge(src->adjHead, toID);
                cout << "Road added from " << fromID << " to " << toID << ".\n";
            }
        }
        else if (choice == 6) {
            int fromID, toID;
            cout << "Enter Source Location ID: ";
            fromID = getValidInt();
            cout << "Enter Destination Location ID to remove: ";
            toID = getValidInt();

            LocationNode* src = searchLocation(root, fromID);
            if (src == NULL) {
                cout << "Source location not found!\n";
            }
            else if (!searchEdge(src->adjHead, toID)) {
                cout << "Road does not exist!\n";
            }
            else {
                deleteEdge(src->adjHead, toID);
                cout << "Road removed successfully.\n";
            }
        }
        else if (choice == 7) {
            int id;
            cout << "Enter Location ID to sort its roads: ";
            id = getValidInt();
            LocationNode* loc = searchLocation(root, id);
            if (loc == NULL) {
                cout << "Location not found!\n";
            }
            else {
                sortEdges(loc->adjHead);
                cout << "Sorted Roads for " << loc->name << ": ";
                displayEdges(loc->adjHead);
                cout << endl;
            }
        }
        else if (choice == 8) {
            if (root == NULL) {
                cout << "Campus map is empty!\n";
            }
            else {
                cout << "\n--- Campus Directory (Total Locations: " << countLocations(root) << ") ---\n";
                inorderLocations(root);
            }
        }
        else if (choice == 9) {
            if (root == NULL) {
                cout << "Campus map is empty!\n";
            }
            else {
                cout << "\n--- Tree Preorder Traversal ---\n";
                preorderLocations(root);
            }
        }
        else if (choice == 10) {
            int startID;
            cout << "Enter Starting Location ID for DFS: ";
            startID = getValidInt();
            dfsExplore(root, startID);
        }
        else if (choice == 11) {
            int startID;
            cout << "Enter Starting Location ID for BFS: ";
            startID = getValidInt();
            bfsExplore(root, startID);
        }
        else if (choice == 0) {
            cout << "Exiting program...\n";
        }
        else {
            cout << "Invalid choice! Please select a number from 0 to 11.\n";
        }

    } while (choice != 0);

    return 0;
}


