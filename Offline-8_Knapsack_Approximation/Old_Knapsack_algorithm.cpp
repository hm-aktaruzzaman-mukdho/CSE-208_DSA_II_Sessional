// A dynamic programming based
// solution for 0-1 Knapsack problem
#include <bits/stdc++.h>
using namespace std;

// A utility function that returns
// maximum of two integers
int max(int a, int b) { return (a > b) ? a : b; }

// Returns the maximum value that
// can be put in a knapsack of capacity W
int knapSack(int capacity, int wt[], int val[], int itemcount)
{
    // Finding the summation of value from the val array
    int sum_val = 0;
    for (int i = 0; i < itemcount; i++)
        sum_val += val[i];
    // cout << max_val << endl;

    vector<int> selected_items;

    vector<vector<long long>> knapsack(itemcount + 1, vector<long long>(sum_val * itemcount + 1));

    for (int i = 0; i <= itemcount; i++)
    {
        knapsack[i][0] = 0;
    }

    for (int i = 1; i < sum_val * itemcount; i++)
    {
        knapsack[0][i] = INT_MAX;
    }

    for (int i = 1; i <= itemcount; i++)
    {
        for (int v = 1; v <= itemcount * sum_val; v++)
        {
            long long temp;
            if((v - val[i - 1])<0)
            {
                //cout<<v - val[i - 1]<<","<<endl;
                temp=INT_MAX;
            } 
            else
            {
                temp=knapsack[i - 1][v - val[i - 1]];
            }  
            knapsack[i][v] = min(knapsack[i - 1][v], wt[i - 1] + temp);
        }
    }

    int optimal_val =-1;
    for (int v=0;v<sum_val*itemcount;v++)
    {
        //cout << knapsack[itemcount][v] << endl;
        if (knapsack[itemcount][v] <= capacity)
            optimal_val = v;
    }

    int w = optimal_val;
    for (int i = itemcount; i > 0 && w > 0; --i) {
        if (knapsack[i][w] != knapsack[i - 1][w]) {
            selected_items.push_back(i);
            w -= val[i - 1];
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

// Driver Code
int main()
{
    int profit[] = {30, 45, 140, 15, 154, 7, 77, 15};
    int weight[] = {15, 15, 17, 50, 50, 25, 23, 50};
    int W = 65;
    int n = sizeof(profit) / sizeof(profit[0]);

    cout << knapSack(W, weight, profit, 8);

    return 0;
}

// This code is contributed by Debojyoti Mandal
