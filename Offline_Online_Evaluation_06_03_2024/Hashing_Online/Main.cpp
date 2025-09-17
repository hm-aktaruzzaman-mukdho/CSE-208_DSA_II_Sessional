#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <random>
#include <algorithm>
#include <fstream>
#include <iomanip>

#include "OpenHash.hpp"
#include "CloseHash.hpp"


int main()
{
    int string_len,k;
    cin>>string_len>>k;
    string dna;
    cin>>dna;
    Openhash oh(string_len,1,k);
    for(int i=0;i<string_len;i++)
    {
        string newstring="";
        for(int j=0;j<k;j++)
        {
            newstring+=dna[(j+i)%string_len];
        }
        //newstring=dna.substr(i,k);
        cout<<newstring<<endl;
        oh.insert(newstring);
    }
    oh.printmars();
}