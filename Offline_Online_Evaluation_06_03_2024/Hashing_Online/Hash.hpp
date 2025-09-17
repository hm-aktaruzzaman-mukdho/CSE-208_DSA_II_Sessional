#ifndef HASH_H
#define HASH_H

#include <iostream>
#include <string>
using namespace std;

bool isPrime(long long num)
{
    if (num <= 1)
        return false;
    if (num <= 3)
        return true;
    if (num % 2 == 0 || num % 3 == 0)
        return false;

    for (long long i = 5; i * i <= num; i += 6)
        if (num % i == 0 || num % (i + 2) == 0)
            return false;

    return true;
}

long long nextPrime(long long num)
{
    while (true)
    {
        if (isPrime(num))
            return num;
        num++;
    }
}

class Hash
{
protected:
    long long tablesize, elementcount, collisions, probes;
    long long usingfunction;
    enum rehashtype
    {
        shrink,
        expand,
        same // No change
    };
    class Node
    {
    public:
        string key;
        /*
            ""  -- means this slot was never filled so search should stop here
            # -- means there was a key previously which was deleteed later so search myst not stop here.
        */
        long long value;
        Node *next;
        Node(string key = "", long long value = -1, Node *next = NULL)
        {
            this->key = key;
            this->value = value;
            this->next = next;
        }
    };

    

    // This functions might change later.
    long long h1(string k)
    {
        char *key = (char *)k.c_str();
        unsigned int *lkey = (unsigned int *)key;
        long long intlength = k.size() / 4;
        unsigned int sum = 0;

        for (long long i = 0; i < intlength; i++)
            sum += lkey[i];

        // Now deal with the extra chars at the end
        long long extra = k.size() - intlength * 4;
        char temp[4];
        lkey = (unsigned int *)temp;
        lkey[0] = 0;

        for (long long i = 0; i < extra; i++)
            temp[i] = key[intlength * 4 + i];

        sum += lkey[0];

        return sum % tablesize;
    }

    long long h2(string key)
    {
        long long hashVal = 0;

        for (long long i = 0; i < key.length(); i++)
            hashVal = 37 * hashVal + key[i];

        hashVal %= tablesize;

        if (hashVal < 0)
            hashVal += tablesize;

        return hashVal;
    }

    long long auxHash(string key)
    {
        long long i, sum;
        for (i = 0, sum = 0; i < key.length(); i++)
            sum += key[i];
        return sum % tablesize;
    }

    long long gethash(string key)
    {
        if (usingfunction == 1)
        {
            return h1(key) % tablesize;
        }
        else if (usingfunction == 2)
        {
            return h2(key) % tablesize;
        }
        else
        {
            return h2(key) % tablesize;
        }
    }

public:
    Hash()
    {
        elementcount = 0;
        collisions = 0;
        probes = 0;
    }

    // virtual void insert(string key, long long value)=0;
    // virtual void Delete(string key)=0;
    // virtual long long Search(string key)=0;

    void resetCollisions() { collisions = 0; }
    long long getCollisions() { return collisions; }
    void resetProbes() { probes = 0; }
    long long getProbes() { return probes; }
    long long getSize() { return elementcount; }
};

#endif