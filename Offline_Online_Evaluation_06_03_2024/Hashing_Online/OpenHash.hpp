#ifndef OPEN_HASH_H
#define OPEN_HASH_H

#include <iostream>
#include <cstring>
#include "Hash.hpp"
using namespace std;

class Openhash : public Hash
{
    Node **hashtable;
    long long initialtablesize;
    int maxchainlength = 0;
    int chainlengthlimit;
    int *lengthtrack;
    int insertcount = 0, deletecount = 0;

public:
    Openhash(long long givensize, long long usingfunction, long long chainlengthlimit)
    {
        this->initialtablesize = this->tablesize = nextPrime(givensize); // Getting the prime number for the table size.
        this->usingfunction = usingfunction;                             // The function we are going to use selected by the user..

        this->chainlengthlimit = chainlengthlimit;
        // Creating and initializing the chain length tracking array.
        lengthtrack = new int[tablesize];
        memset(lengthtrack, 0, sizeof(int) * tablesize);
        // cout<<sizeof(lengthtrack)<<endl;

        hashtable = new Node *[tablesize];
        for (long long i = 0; i < tablesize; i++)
            hashtable[i] = NULL;
    }

    void insert(string key, long long value = 1)
    {
        //Condition for rehash
        if ((maxchainlength > chainlengthlimit && insertcount >= 100))
        {
            insertcount = 0;
            rehash(expand);
        }

        long long index = gethash(key);
        if (hashtable[index] == NULL)
        {
            hashtable[index] = new Node(key, value);
        }
        else
        {
            collisions++;
            Node *nodelist = hashtable[index];
            while (nodelist != NULL)
            {
                if (nodelist->key == key)
                {
                    nodelist->value++;
                    return;
                }
                nodelist = nodelist->next;
            }
            hashtable[index] = new Node(key, value, hashtable[index]);
        }

        lengthtrack[index]++;
        if (maxchainlength < lengthtrack[index])
            maxchainlength = lengthtrack[index];

        elementcount++;
        insertcount++;
    }

    void Delete(string key)
    {
        // Rehashing condition
        if (deletecount >= 100)
        {
            // cout<<"Checking maxchainlength "<<endl;
            //  Updating maxchainlength
            maxchainlength = 0;
            for (long long i = 0; i < tablesize; i++)
            {
                // cout<<"in "<<deletecount<<endl;
                if (lengthtrack[i] > maxchainlength)
                    maxchainlength = lengthtrack[i];
            }
            // cout<<"\n"<<maxchainlength<<"  "<<chainlengthlimit<<endl;

            if (maxchainlength < (0.8 * chainlengthlimit))
            {
                cout << "Rehash triggered";
                deletecount = 0;
                rehash(shrink);
            }
        }
        // cout<<"--"<<maxchainlength<<"--";

        long long index = gethash(key);

        if (hashtable[index] == NULL)
            return;
        else
        {
            Node *temp = hashtable[index];
            // Node *child=temp->next;

            if (temp->key == key) // The element we are deleting is at the head
            {
                hashtable[index] = temp->next;
                delete temp;
                elementcount--;
                deletecount++;
                lengthtrack[index]--;
                return;
            }

            while (temp->next != NULL)
            {
                if (temp->next->key == key) // Deleting and returning when we have found the node to delete.
                {
                    Node *temp2 = temp->next;
                    temp->next = temp->next->next;
                    delete temp2;
                    elementcount--;
                    deletecount++;
                    lengthtrack[index]--;
                    return;
                }
                temp = temp->next;
            }
        }
    }

    long long Search(string key)
    {
        long long index = gethash(key);

        Node *temp = hashtable[index];
        while (temp != NULL)
        {
            this->probes++;
            if (temp->key == key)
            {

                return temp->value;
            }
            temp = temp->next;
        }
        return -1;
    }

    void printmars()
    {
        for (long long i = 0; i < tablesize; i++)
        {
            Node *listtoprint = hashtable[i];
            while(listtoprint!=NULL)
            {
                cout<<listtoprint->key<<" "<<listtoprint->value<<endl;
                listtoprint=listtoprint->next;
            }
        }
    }

    void printlengthtrack()
    {
        cout << tablesize << "  " << initialtablesize << endl;
        for (int i = 0; i < tablesize; i++)
        {
            if (lengthtrack[i] > 4)
                cout << lengthtrack[i] << ",";
            if (i % 100 == 0)
            {
                cout << endl;
            }
        }
    }

    void rehash(rehashtype action)
    {
        long long oldtablesize = tablesize, oldcollision = collisions;
        Node **oldhashtable = hashtable;
        cout << endl
             << "Before rehashing\n";
        cout << "Old table size : " << oldtablesize << endl;
        cout << "Collisions : " << getCollisions() << endl;
        cout << elementcount << endl;

        float variable = (1.0 * elementcount) / tablesize;
        cout << "Load factor : " << variable << endl;
        cout << "Maximum chain length : " << maxchainlength << endl;

        if (action == expand)
        {
            tablesize = nextPrime(tablesize * 2);
        }
        else if (action == shrink && (tablesize / 2) >= initialtablesize)
        {
            tablesize = nextPrime(tablesize / 2);
        }
        else
        {
            return;
        }

        hashtable = new Node *[tablesize];
        for (long long i = 0; i < tablesize; i++)
            hashtable[i] = NULL;

        resetCollisions();
        elementcount = 0;
        probes = 0;
        // sizeof(lengthtrack);
        lengthtrack = (int *)realloc(lengthtrack, sizeof(int) * tablesize);
        memset(lengthtrack, 0, sizeof(int) * tablesize);
        maxchainlength = 0;

        for (long long i = 0; i < oldtablesize; i++)
        {
            Node *nodelist = oldhashtable[i];
            while (nodelist != NULL)
            {
                // cout<<nodelist->key<<nodelist->value<<endl;
                insert(nodelist->key, nodelist->value);
                nodelist = nodelist->next;
            }
        }

        for (long long i = 0; i < oldtablesize; i++)
        {
            Node *nodelist = oldhashtable[i];
            while (nodelist != NULL)
            {
                // cout<<nodelist->key<<nodelist->value<<endl;
                Node *todelete = nodelist;
                nodelist = nodelist->next;
                delete todelete;
            }
        }

        cout << endl
             << "After rehashing\n";
        cout << "New table size : " << tablesize << endl;
        cout << "Collisions : " << getCollisions() << endl;
        variable = (1.0 * elementcount) / tablesize;
        cout << "Load factor : " << variable << endl;
        cout << "Maximum chain length : " << maxchainlength << endl;

        delete[] oldhashtable;
    }

    ~Openhash()
    {
        tablesize = 0;
        resetCollisions();
        resetProbes();
        delete lengthtrack;
        for (long long i = 0; i < tablesize; i++)
        {
            Node *nodelist = hashtable[i];
            while (nodelist != NULL)
            {
                // cout<<nodelist->key<<nodelist->value<<endl;
                Node *todelete = nodelist;
                nodelist = nodelist->next;
                delete todelete;
            }
        }
        delete[] hashtable;
    }
};

#endif