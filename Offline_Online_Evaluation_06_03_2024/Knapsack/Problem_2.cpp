#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <climits>
#include <cmath>
#include <iomanip>
#include "colour.hpp"

using namespace std;

// Structure to represent items with weight and value
struct Item
{
    long long weight;
    long long value;
};

int knapSack(vector<Item> &items, const long long capacity)
{
    int itemcount = items.size();
    // Finding the summation of value from the val array
    long long sum_val = 0;
    for (int i = 0; i < itemcount; i++)
        sum_val += items[i].value;

    vector<long long> selected_items;

    vector<vector<long long>> knapsack(itemcount + 1, vector<long long>(sum_val * itemcount + 1));

    for (int i = 0; i <= itemcount; i++)
        knapsack[i][0] = 0;

    for (long long i = 1; i < sum_val * itemcount; i++)
        knapsack[0][i] = INT_MAX;

    for (int i = 1; i <= itemcount; i++)
        for (long long v = 1; v <= sum_val; v++)
        {
            long long temp;
            if ((v - items[i - 1].value) < 0)
                temp = INT_MAX;
            else
                temp = knapsack[i - 1][v - items[i - 1].value];
            knapsack[i][v] = min(knapsack[i - 1][v], items[i - 1].weight + temp);
        }

    long long optimal_val = -1;
    for (long long v = 0; v < sum_val; v++)
        if (knapsack[itemcount][v] <= capacity)
            optimal_val = v;

    int w = optimal_val;
    for (int i = itemcount; i > 0 && w > 0; --i) {
        if (knapsack[i][w] != knapsack[i - 1][w]) {
            selected_items.push_back(i);
            w -= items[i - 1].value;
        }
    }


    //print selected_items
    cout<<"Original Instance :"<<endl; 
    cout<<"Answer :"<<optimal_val<<endl;
    cout<<"Used Weight :"<<knapsack[itemcount][optimal_val]<<endl;
    cout<<"Indices :";
    for(int i=0;i<selected_items.size();i++)
        cout<<selected_items[i]<<" ";
    cout<<endl<<endl<<endl;
    return optimal_val;
}

int knapSack_FPSAT(const vector<Item> &items, const int capacity, const long double eps)
{
    // Calculating all the rounding related items.
    long long itemcount = items.size();
    // find the max value of the items array
    long long max_val = max_element(items.begin(), items.end(), [](const Item &a, const Item &b)
                                    { return a.value < b.value; })
                            ->value;
    // cout << max_val << endl;
    long double theta = (eps * max_val) / (2.0 * itemcount);

    // rounding all the value of the items array by dividing it with theta and taking it's ceiling
    vector<Item> rounded_items(itemcount);
    for (int i = 0; i < itemcount; i++)
    {
        rounded_items[i].value = ceil(items[i].value / theta);
        rounded_items[i].weight= items[i].weight;
        // cout<<rounded_items[i].value<<"  "<<rounded_items[i].weight<<endl;
    }

    // Finding the summation of value from the modified val array
    long long sum_val = 0;
    for (int i = 0; i < itemcount; i++)
        sum_val += rounded_items[i].value;

    vector<long long> selected_items;
    vector<vector<long long>> knapsack(itemcount + 1, vector<long long>(sum_val + 1));

    for (long long i = 0; i <= itemcount; i++)
    {
        knapsack[i][0] = 0;
    }

    for (long long i = 1; i <= sum_val ; i++)
    {
        knapsack[0][i] = INT_MAX;
    }

    for (long long i = 1; i <= itemcount; i++)
    {
        for (long long v = 1; v <= sum_val; v++)
        {
            long long temp;
            if ((v - rounded_items[i - 1].value) < 0)
            {
                // cout<<v - val[i - 1]<<","<<endl;
                temp = INT_MAX;
            }
            else
            {
                temp = knapsack[i - 1][v - rounded_items[i - 1].value];
            }
            knapsack[i][v] = min(knapsack[i - 1][v], rounded_items[i - 1].weight + temp);
        }
    }

    int optimal_val = -1;
    for (int v = 0; v < sum_val; v++)
    {
        //cout << knapsack[itemcount][v] << endl;
        if (knapsack[itemcount][v] <= capacity)
            optimal_val = v;
    }

    long long w = optimal_val;
    for (int i = itemcount; i > 0 && w > 0; --i)
    {
        if (knapsack[i][w] != knapsack[i - 1][w])
        {
            selected_items.push_back(i);
            w -= rounded_items[i - 1].value;
        }
    }

    // Answer of original instance (rounded up):
    long long rounded_up = 0;
    for (int i = 0; i < selected_items.size(); i++)
    {
        rounded_up += items[selected_items[i]-1].value;
    }

    // print selected_items
    cout << setprecision(16) << "Rounded Instance with Eps :" << dye::yellow(eps) << endl;
    cout << "Theta :" << dye::yellow(theta) << endl;
    cout << "Answer :" << dye::yellow(optimal_val) << endl;
    cout << "Answer of reduced instance multiplied by theta:" << dye::yellow(1.0 * optimal_val * theta) << endl;
    cout << "Indices :";
    for (int i = 0; i < selected_items.size(); i++)
        cout << dye::yellow(selected_items[i]) << " ";
    cout << endl;
    cout << "Answer of original instance (rounded up):" << dye::yellow(rounded_up) << endl;
    cout << "Used Weight :" << dye::yellow(knapsack[itemcount][optimal_val]) << endl;
    //cout << "Ratio :" << dye::yellow((optimal_val * theta) / rounded_up) << endl;

    return rounded_up;
}

int main()
{
    ifstream infile("in6.txt"); // Assuming input file name is input.txt
    if (!infile)
    {
        cerr << dye::red("Error: Unable to open input file.") << endl;
        return 1;
    }

    long long n, W;
    infile >> n >> W;
    vector<Item> items(n);
    for (int i = 0; i < n; ++i)
    {
        infile >> items[i].value >> items[i].weight;
    }
    //Calculating the original instance value
    long long original_value=knapSack(items,W);

    // Write a for each loop that will call the knapSack function with each value in an array.
    int size = 4;
    long double epochs[size] = {0.5, 0.2, 0.1, 0.05};
    for (int i = 0; i < size; i++)
    {
        long long rounded_up=knapSack_FPSAT(items, W, epochs[i]);
        cout << "Ratio :" << dye::yellow(1.0*original_value / rounded_up) << endl;
        cout << endl
             << endl;
    }

    return 0;
}