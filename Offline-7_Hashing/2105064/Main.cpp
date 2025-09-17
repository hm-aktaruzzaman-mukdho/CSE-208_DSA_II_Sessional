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

#define seed1 2002
#define seed2 14

using namespace std;

string generateRandomWord(long long length)
{
    static const string alphabet = "abcdefghijklmnopqrstuvwxyz";
    long long alphabet_size = 26;
    string word;

    for (long long i = 0; i < length; i++)
    {
        long long index = rand() % alphabet_size;
        word += alphabet[index];
    }

    return word;
}

void shuffleStrings(std::string *array, long long size)
{
    mt19937 rng;
    rng.seed(seed2);

    for (long long i = size - 1; i > 0; i--)
    {
        long long j = uniform_int_distribution<long long>(0, i)(rng);
        swap(array[i], array[j]);
    }
}

const long long N = 10000, T = 0.1 * N;

int main()
{
    int chainlength;
    cout<<"Enter the maximum chain length for Openhashing : ";cin>>chainlength;
    srand(seed1);
    string *words = new string[N];
    string *testWords = new string[N];
    long long size[3] = {5000, 10000, 20000};
    double report[3][3][2][2];

    for (long long i = 0; i < N; i++)
    {
        long long length = 5 + rand() % 6;
        string word = generateRandomWord(length);
        words[i] = word;
        testWords[i] = word;
    }

    shuffleStrings(testWords, N);

    Openhash muhash();

    long long n = 0;
    FILE *file1 = freopen("error.txt", "w", stdout);
    for (long long i : size)
    {

        for (long long j = 1; j <= 2; j++)
        {
            Openhash *openHash = new Openhash(i, j, chainlength);

            cout << "\n\n-------------Inserting for tablesize :     " << i << endl;

            cout << "Using function : " << j << endl;
            for (long long m = 0; m < N; m++)
            {
                if (openHash->Search(words[m]) == -1)
                    openHash->insert(words[m], openHash->getSize() + 1);
            }
            // cout << "\n---------------Insertion done \n";
            // cout << openHash->getSize() << endl;

            openHash->resetProbes();

            for (long long m = 0; m < T; m++)
                openHash->Search(testWords[m]);

            report[n][0][j - 1][0] = openHash->getCollisions();
            report[n][0][j - 1][1] = (double)openHash->getProbes() / T;

            cout << "\n-------------Deleting Items-----------\n";

            for (int k = 0; k < 8000; k++)
            {
                // if (k % 500 == 0)
                //     cout << endl;
                // cout << k << ",";
                openHash->Delete(testWords[k]);
            }

            cout << endl
                 << endl
                 << openHash->getSize() << endl
                 << endl;

            // openHash->printlengthtrack();
            cout << "-------------Deletions Complete---------------\n";

            delete openHash;
        }

        for (long long j = 1; j <= 2; j++)
        {
            for (long long k = 0; k < 2; k++)
            {
                CloseHash *closedHash = new CloseHash(i, j, k);

                cout << "\n Inserting for closedhashing table size :" << i << endl;
                cout << "Using function : " << j << endl;
                for (long long m = 0; m < N; m++)
                {
                    if (m % 500 == 0)
                        cout << endl;
                    if (closedHash->Search(words[m]) == -1)
                        closedHash->insert(words[m], closedHash->getSize() + 1);
                }

                cout << "\n Finished Insertion" << endl;

                closedHash->resetProbes();

                cout << endl
                     << endl
                     << "---------------Searching for :      " << i << endl;
                if (k == 0)
                {
                    cout << "Double hashing with function " << j << endl;
                }
                else
                {
                    cout << "Custom probing with function " << j << endl;
                }

                for (long long m = 0; m < T; m++)
                {
                    closedHash->Search(testWords[m]);
                    if (m % 100 == 0)
                        cout << endl;
                }

                cout << "\n-------------Deleting Items Closehash-----------\n";
                cout << endl
                     << endl
                     << closedHash->getSize() << endl;

                // for (int k = 0; k < 5000; k++)
                // {
                //     if (k % 500 == 0)
                //         cout << endl;
                //     cout << k << ",";
                //     closedHash->Delete(words[k]);
                // }

                cout << endl
                     << endl
                     << closedHash->getSize() << endl;

                cout << "-------------Deletions Complete Closehash---------------\n";

                report[n][k + 1][j - 1][0] = closedHash->getCollisions();
                report[n][k + 1][j - 1][1] = (double)closedHash->getProbes() / T;
                cout << "\n---> Collisions  " << closedHash->getCollisions() << endl;
                cout << "\n---> Probes  " << closedHash->getProbes() << endl;

                cout << "\n------------------Searching Done:" << endl;

                delete closedHash;
            }
        }
        n++;
    }
    fclose(file1);

    ofstream file("report.txt");

    file << " " << setw(68) << setfill('_') << "" << endl;
    file << setfill(' ');
    file << "| Hash       | Collision         | Hash Function 1 | Hash Function 2 |" << endl;
    file << "| Table Size | Resolution Method | Colls. | Probes | Colls. | Probes |" << endl;
    file << "|" << setw(69) << setfill('_') << "|" << endl;
    file << setfill(' ');

    long long i = 0;

    for (long long n : size)
    {
        file << "| N = " << setw(7) << left << size[i];

        for (long long j = 0; j < 3; j++)
        {
            if (j == 0)
                file << "| Separate Chaining | ";
            else if (j == 1)
                file << "|" << setw(34) << right << "| Double Hashing    | ";
            else
                file << "|" << setw(34) << right << "| Custom Probing    | ";

            for (long long k = 0; k < 2; k++)
            {
                file << defaultfloat << setw(5) << setprecision(5) << right << report[i][j][k][0] << "  ";
                file << fixed << setw(2) << setprecision(3) << " " << report[i][j][k][1] << "  ";

                file << "| ";
            }

            file << endl;
        }

        file << "|" << setw(69) << setfill('_') << "|" << endl;
        file << setfill(' ');
        i++;
    }

    file.close();

    return 0;
}
