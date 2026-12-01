#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;


struct Node {
    int i;
    int j;
    int value;
    Node* next;
};

vector<Node*> table;
int n, W;
vector<int> weight, value;
long long k;
long long operations = 0;
long long entries = 0;
long long collisions = 0;
int hashChoice = 1;

int bn = 0;
int bw = 0;





long long hashFunction(int i, int j, int W) {

    // First hash function
    if (hashChoice == 1) {
        return ((long long)(i - 1) * W + j) % k;
    }

    // Second hash function: fixed-width binary encoding
    long long rij = (1LL << (bn + bw))
                  + ((long long)i << bw)
                  + j;

    return rij % k;
}



// search() function
Node* search(int i, int j, int W) {
    long long index = hashFunction(i, j, W);
    Node* current = table[index];
    while (current != nullptr) {
        operations++;                        // one key comparison
        if (current->i == i && current->j == j) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

//  insert() function 

void insert(int i, int j, int val, int W) {
    long long index = hashFunction(i, j, W);

    if (table[index] != nullptr) {
        collisions++;
    }

    table[index] = new Node{i, j, val, table[index]};
    entries++;
}




//Memory function hash table
int MF(int i, int j) {

    // Base case
    if (i == 0) {
        return 0;
    }

    // Search for an already calculated answer
    Node* found = search(i, j, W);

    if (found != nullptr) {
        return found->value;
    }
        operations++;
        int result;
        if (weight[i] > j) {
            result = MF(i - 1, j);
        } else {
            int skip = MF(i - 1, j);
            int select = value[i] + MF(i - 1, j - weight[i]);
            result = max(skip, select);
        }
        // Save the answer in the hash table
        insert(i, j, result, W);
    

    return result;
}


bool isPrime(long long x) {
    if (x < 2) {
        return false;
    }

    for (long long d = 2; d <= x / d; d++) {
        if (x % d == 0) {
            return false;
        }
    }

    return true;
}

long long nextPrime(long long x) {
    while (!isPrime(x)) {
        x++;
    }

    return x;
}


int main(int argc, char* argv[]) {
    // Read dataset
    // Validate and choose k
    // Initialize hash table
    // Solve Knapsack
    // Get the test case number
    if (argc < 2 || argc > 4) {
        cerr << "Usage: ./task1c <case_number> [k] [hash_choice]" << endl;
        return 1;
    }

    string testCase = argv[1];

    // Check that the test case contains digits
    if (testCase.empty()) {
        cerr << "Invalid test case." << endl;
        return 1;
    }

    for (char c : testCase) {
        if (c < '0' || c > '9') {
            cerr << "Invalid test case." << endl;
            return 1;
        }
    }

    // Convert 7 to 07, but keep 10 as 10
    if (testCase.length() == 1) {
        testCase = "0" + testCase;
    }

    
    string prefix = "p" + testCase;

    // First, look in the current directory
    string path = prefix;

    // If the files aren't there, try data/
    if (!ifstream(path + "_c.txt") || !ifstream(path + "_w.txt") || !ifstream(path + "_v.txt")) {

        path = "data/" + prefix;
    }

    // Open the three input files
    ifstream capacityFile(path + "_c.txt");
    ifstream weightFile(path + "_w.txt");
    ifstream valueFile(path + "_v.txt");

    
    
    // Check for missing files
    if (!capacityFile || !weightFile || !valueFile) {
        cerr << "Error opening input files." << endl;
        return 1;
    }

    // Read capacity
    W = 0;

    if (!(capacityFile >> W) || W < 0) {
        cerr << "Invalid capacity." << endl;
        return 1;
    }

    //Read weights and values
     weight = {0};
     value = {0};

    int number;

    while (weightFile >> number) {
        if (number < 0) {
            cerr << "Invalid weight." << endl;
            return 1;
        }
        weight.push_back(number);
    }

    while (valueFile >> number) {
        value.push_back(number);
    }

    if (!weightFile.eof() || !valueFile.eof()) {
        cerr << "Invalid data in input file." << endl;
        return 1;
    }

    //Determine the number of items
    n = (int)weight.size() - 1;

    if (weight.size() != value.size()) {
        cerr << "Invalid item data." << endl;
        return 1;
    }


    cout << "Number of items: " << n << endl;
    cout << "Knapsack capacity: " << W << endl;


    // Choose about 10% of the full DP table size
    long long fullSize = (long long)(n + 1) * (W + 1LL);

    k = nextPrime(max(11LL, (fullSize + 9) / 10));

    // Allow manual k for experiments
    if (argc >= 3) {
        try {
            string bucketText = argv[2];
            size_t used = 0;

            k = stoll(bucketText, &used);

            if (used != bucketText.size() || k <= 0) {
                cerr << "Invalid k." << endl;
                return 1;
            }
        } catch (...) {
            cerr << "Invalid k." << endl;
            return 1;
        }
    }

    // Choose which hash function to use
    if (argc == 4) {
        string choice = argv[3];

        if (choice != "1" && choice != "2") {
            cerr << "Hash choice must be 1 or 2." << endl;
            return 1;
        }

        hashChoice = stoi(choice);
    }
    // Calculate the required number of bits
    while ((1LL << bn) < (long long)n + 1) {
        bn++;
    }

    while ((1LL << bw) < (long long)W + 1) {
        bw++;
    }
    // Create k empty buckets
    table.assign(static_cast<size_t>(k), nullptr);


    // Solve the Knapsack problem
    int optimalValue = MF(n, W);

    cout << "Optimal value: " << optimalValue << endl;

    // Find which items were selected
    vector<int> selected;
    int j = W;

    for (int i = n; i >= 1; i--) {
        operations++;

        if (MF(i, j) != MF(i - 1, j)) {
            selected.push_back(i);
            j = j - weight[i];
        }
    }

    reverse(selected.begin(), selected.end());

    cout << "Selected items: ";
    for (int item : selected) {
        cout << item << " ";
    }
    cout << endl;

    // Print hash table information
    cout << "Hash buckets (k): " << k << endl;
    cout << "Hash entries: " << entries << endl;
    cout << "Collisions: " << collisions << endl;
    cout << "Hash function: " << hashChoice << endl;
    cout << "Space taken (buckets + nodes): " << k + entries << endl;
    cout << "Basic operations: " << operations << endl;

    // Free the memory used by the linked-list nodes
    for (Node* head : table) {
        while (head != nullptr) {
            Node* next = head->next;
            delete head;
            head = next;
        }
    }

    return 0;
}



