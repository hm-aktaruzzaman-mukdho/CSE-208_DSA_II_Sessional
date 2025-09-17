#ifndef CLOSE_HASH_H
#define CLOSE_HASH_H

#include <iostream>
#include <string>
#include "Hash.hpp"
using namespace std;

enum ProbingType
{
    doublehash,
    custom
};

class CloseHash : public Hash
{
    const long long C1 = 64, C2 = 99;
    Node *hashtable;
    long long probtype;

    long long DoubleHash(string key, long long i)
    {
        return (gethash(key) + i * auxHash(key)) % tablesize;
    }

    long long CustomProb(string key, long long i)
    {
        return (gethash(key) + C1 * i * auxHash(key) + C2 * i * i) % tablesize;
    }

public:
    CloseHash(long long givensize, long long usingfunction, long long probtype)
    {
        this->tablesize = nextPrime(givensize);
        this->usingfunction = usingfunction;
        this->probtype = probtype;
        hashtable = new Node[tablesize];
    }

    ~CloseHash()
    {
        delete[] hashtable;
        resetCollisions();
        resetProbes();
    }

    void insert(string key, long long value)
    {
        // if (elementcount == tablesize)
        //     return;

        long long index1 = gethash(key), index2 = auxHash(key);

        long long index = index1 % tablesize;
        if (hashtable[index].key == "" || hashtable[index].key == "#")
        {
            hashtable[index].key = key;
            hashtable[index].value = value;
            elementcount++;
        }
        else
        {
            long long i = 0;
            if (elementcount == tablesize)
                return;
            while (hashtable[index].key != "" && hashtable[index].key != "#")
            {
                i++;
                if (i == tablesize)
                    return;
                switch (probtype)
                {
                case doublehash:
                    index = (index + index2) % tablesize;
                    break;

                case custom:
                    index = (index1 + C1 * i * index2 + C2 * i * i) % tablesize;
                    break;
                }
            }
            hashtable[index].key = key;
            hashtable[index].value = value;
            elementcount++;
            collisions++;
            cout<<i<<",";
        }
    }

    void Delete(string key)
    {
        // find the appropriate index and place ### in the key and -1 as the value
        long long index, i = 0;

        long long index1 = gethash(key), index2 = auxHash(key);

        index = (index1) % tablesize;

        while (hashtable[index].key != "")
        {
            if (hashtable[index].key == key)
            {
                hashtable[index].key = "#";
                hashtable[index].value = (-1);
                elementcount--;
                return;
            }
            if (i == tablesize)
                return;
            i++;
            switch (probtype)
            {
            case doublehash:
                index = (index + index2) % tablesize;
                break;

            case custom:
                index = (index1 + C1 * i * index2 + C2 * i * i) % tablesize;
                break;

            default:
                break;
            }
        }
    }

    long long Search(string key)
    {

        // long long index, i = 0; // index0=0;
        // long long index1 = gethash(key), index2 = auxHash(key);

        // index = (index1) % tablesize;
        // while (hashtable[index].key != "")
        // {
        //     // cout << "finding index search                  " << key << endl;

        //     i++;
        //     if (hashtable[index].key == key)
        //     {
        //         probes += i;
        //         return hashtable[index].value;
        //     }
        //     switch (probtype)
        //     {
        //     case doublehash:
        //         index = (index + index2) % tablesize;
        //         break;

        //     case custom:
        //         index = (index1 + C1 * i * index2 + C2 * i * i) % tablesize;
        //         break;

        //     default:
        //         break;
        //     }
        //     if (i == tablesize)
        //         return -1;
        // }
        // return -1;

        long long index1 = gethash(key), index2 = auxHash(key);

        long long index = index1 % tablesize;
        if (hashtable[index].key == key)
        {
            probes++;
            return hashtable[index].value;
        }
        else
        {
            long long i = 0;
            while (hashtable[index].key != "")
            {
                i++;
                switch (probtype)
                {
                case doublehash:
                    index = (index + index2) % tablesize;
                    break;

                case custom:
                    index = (index1 + C1 * i * index2 + C2 * i * i) % tablesize;
                    break;
                }
                if (hashtable[index].key == key)
                {
                    probes =probes+i+1;
                    cout << i << ", ";
                    return hashtable[index].value;
                }
                if (i == tablesize)
                    return -1;
            }
            return -1;
        }
    }
};

#endif