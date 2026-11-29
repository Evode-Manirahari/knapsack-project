
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;

int main(int argc, char* argv[]) {

    // Get the test case number
    if (argc != 2) {
        cerr << "Usage: ./task1a <case_number>" << endl;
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

    if (n == 0 || weight.size() != value.size()) {
        cerr << "Invalid item data." << endl;
        return 1;
    }


    cout << "Number of items: " << n << endl;
    cout << "Knapsack capacity: " << W << endl;

    //Create DP table
    vector<vector<int>> F(n+1, vector<int>(W +1,0));
    long long operations = 0;


    for (int i = 1; i <= n; i++) {
        for (int j = 1; j<= W; j++){
            if (weight[i] >j) {
                F[i][j]= F [i-1][j];
            } else {
                    int skip = F[i-1][j];
                    int select = value[i]+ F[i-1][j-weight[i]];
                    F[i][j] = max (skip, select);
                }
                operations++;
            }
        }
        cout << "optimal value: " << F[n][W] << endl;
        vector <int> selected;
        int j = W; // start with full capacity
        for (int i = n; i>=1;i--){
            operations++;
            if (F[i][j] != F[i-1][j]) {
                selected.push_back(i);
                j = j - weight[i];
            }

        }
        reverse(selected.begin(), selected.end());
        cout<< "Selected items: ";
        for (int item : selected) {
            cout << item << " ";
        }
        cout << endl;

        cout << "Basic operations: " << operations << endl;
        
    
    return 0;
}
