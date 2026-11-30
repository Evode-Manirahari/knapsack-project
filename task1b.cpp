
#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <string>

using namespace std;


vector<int> weight, value;
vector<vector<int>> F;
long long operations = 0;
//Memory function
int MF(int i, int j) {

    // Base case
    if (i == 0 || j == 0) {
        return 0;
    }

    if (F[i][j] < 0) {
        operations++;
        int result;
        if (weight[i] > j) {
            result = MF(i - 1, j);
        } else {
            int skip = MF(i - 1, j);
            int select = value[i] + MF(i - 1, j - weight[i]);
            result = max(skip, select);
        }
        F[i][j] = result;
    }

    return F[i][j];
}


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
    int n = (int)weight.size() - 1;

    if (n == 0 || weight.size() != value.size()) {
        cerr << "Invalid item data." << endl;
        return 1;
    }


    cout << "Number of items: " << n << endl;
    cout << "Knapsack capacity: " << W << endl;

  


        //Create memo table: -1 = not computed yet
        F.assign(n + 1, vector<int>(W + 1, -1));
        for (int j = 0; j <= W; j++) F[0][j] = 0;   // row 0: no items
        for (int i = 0; i <= n; i++) F[i][0] = 0;   // column 0: no space
    
        int optimalValue = MF(n, W);                        // the memory function does the work
        
        cout << "Optimal value: " << optimalValue << endl;
        vector <int> selected;
        int j = W; // start with full capacity
        for (int i = n; i>=1;i--){
            operations++;
            if (MF(i, j) != MF(i - 1, j)) {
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
