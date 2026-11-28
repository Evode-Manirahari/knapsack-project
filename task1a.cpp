#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

int main() {
    //define input
    int n = 4; // number of items
    int W = 5; //knapsack capacity
    vector<int> weight = {0,2,1,3,2};
    vector<int> value = {0,12,10,20,15};

    cout << "Number of items: " << n << endl;
    cout << "Knapsack capacity: " << W << endl;
    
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
