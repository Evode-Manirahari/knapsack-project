#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>
#include <limits>

using namespace std;

struct Item {
    int index;
    int weight;
    int value;
    double ratio;
};
long long operations = 0;


void merge(vector<Item>& items, int left, int mid, int right) {

    vector<Item> L;
    vector<Item> R;

    for (int i = left; i <= mid; i++) {
        L.push_back(items[i]);
    }

    for (int i = mid + 1; i <= right; i++) {
        R.push_back(items[i]);
    }

    int i = 0;
    int j = 0;
    int k = left;

    while (i < (int)L.size() && j < (int)R.size()) {
        operations++;

        if (L[i].ratio >= R[j].ratio) {
            items[k] = L[i];
            i++;
        } else {
            items[k] = R[j];
            j++;
        }

        k++;
    }

    while (i < (int)L.size()) {
        items[k] = L[i];
        i++;
        k++;
    }

    while (j < (int)R.size()) {
        items[k] = R[j];
        j++;
        k++;
    }
}

void mergeSort(vector<Item>& items, int left, int right) {

    if (left >= right) {
        return;
    }

    int mid = left + (right - left) / 2;

    mergeSort(items, left, mid);
    mergeSort(items, mid + 1, right);

    merge(items, left, mid, right);
}


void greedyKnapsack(vector<Item>& items, int W) {

    long long totalValue = 0;
    int remainingCapacity = W;
    vector<bool> selected(items.size() + 1, false);

    for (const Item& item : items) {

        operations++;

        if (item.weight > remainingCapacity) {
            break;
        }

        selected[item.index] = true;
        totalValue += item.value;
        remainingCapacity -= item.weight;
    }

    cout << "Greedy value: " << totalValue << endl;

    cout << "Selected items: ";

    for (int i = 1; i < (int)selected.size(); i++) {
        if (selected[i]) {
            cout << i << " ";
        }
    }

    cout << endl;
    cout << "Basic operations: " << operations << endl;
}



int main(int argc, char* argv[]) {

    // Get the test case number
    if (argc != 2) {
        cerr << "Usage: ./task2a <case_number>" << endl;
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
    int W;

    if (!(capacityFile >> W) || W < 0) {
        cerr << "Invalid capacity." << endl;
        return 1;
    }

    //Read weights and values
    vector<int> weight = {0};
    vector<int> value = {0};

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
    int n = (int)weight.size() - 1;

    if (weight.size() != value.size()) {
        cerr << "Invalid item data." << endl;
        return 1;
    }


    cout << "Number of items: " << n << endl;
    cout << "Knapsack capacity: " << W << endl;


    // Create items and calculate their ratios
    vector<Item> items;

    for (int i = 1; i <= n; i++) {

        Item item;

        item.index = i;
        item.weight = weight[i];
        item.value = value[i];

        if (weight[i] == 0) {
            if (value[i] > 0) {
                item.ratio = numeric_limits<double>::infinity();
            } else {
                item.ratio = 0.0;
            }
        } else {
            item.ratio = (double)value[i] / weight[i];
        }

        items.push_back(item);
    }

    // Sort by decreasing ratio
    mergeSort(items, 0, n - 1);

    // Solve using the greedy approach
    greedyKnapsack(items, W);

    return 0;
}

