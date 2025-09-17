#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <climits>

using namespace std;

// Structure to represent items with weight and value
struct Item {
    long long weight;
    long long value;
};

// Function to solve the knapsack problem and print the optimal value and selected indices
// Returns the maximum value that
// can be put in a knapsack of capacity W
int knapSack(vector<Item>& items,const long long capacity)
{
    int itemcount = items.size();
    // Finding the summation of value from the val array
    long long sum_val = 0;
    for (int i = 0; i < itemcount; i++)
        sum_val += items[i].value;
    // cout << max_val << endl;

    vector<long long> selected_items;

    vector<vector<long long>> knapsack(itemcount + 1, vector<long long>(sum_val * itemcount + 1));

    for (int i = 0; i <= itemcount; i++)
    {
        knapsack[i][0] = 0;
    }

    for (long long i = 1; i < sum_val * itemcount; i++)
    {
        knapsack[0][i] = INT_MAX;
    }

    for (int i = 1; i <= itemcount; i++)
    {
        for (long long v = 1; v <= sum_val; v++)
        {
            long long temp;
            if((v - items[i - 1].value)<0)
            {
                //cout<<v - val[i - 1]<<","<<endl;
                temp=INT_MAX;
            } 
            else
            {
                temp=knapsack[i - 1][v - items[i - 1].value];
            }  
            knapsack[i][v] = min(knapsack[i - 1][v], items[i - 1].weight + temp);
        }
    }

    long long optimal_val =-1;
    for (long long v=0;v<sum_val;v++)
    {
        //cout << knapsack[itemcount][v] << endl;
        if (knapsack[itemcount][v] <= capacity)
            optimal_val = v;
    }

    int w = optimal_val;
    for (int i = itemcount; i > 0 && w > 0; --i) {
        if (knapsack[i][w] != knapsack[i - 1][w]) {
            selected_items.push_back(i);
            w -= items[i - 1].value;
        }
    }


    //print selected_items 
    cout<<"Answer :"<<optimal_val<<endl;
    cout<<"Used Weight :"<<knapsack[itemcount][optimal_val]<<endl;
    cout<<"Indices :";
    for(int i=0;i<selected_items.size();i++)
        cout<<selected_items[i]<<" ";
    cout<<endl;
    

    return optimal_val;
}


int main() {
    ifstream infile("in2.txt"); // Assuming input file name is input.txt
    if (!infile) {
        cerr << "Error: Unable to open input file." << endl;
        return 1;
    }

    int n, W;
    infile >> n >> W;
    vector<Item> items(n);
    for (int i = 0; i < n; ++i) {
        infile >> items[i].value >> items[i].weight;
    }

    knapSack(items, W);

    return 0;
}
