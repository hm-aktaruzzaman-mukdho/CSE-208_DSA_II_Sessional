#include <iostream>
#include <string>
#include "Red_Black_Tree.cpp"

using namespace std;

class ordered_map
{
    RBTree tree;

    int size = 0;

public:
    void Insert(int key, string str)
    {
        size++;
        tree.Insert(key, str);
        tree.Print();
    }

    void Erase(int key)
    {
        if (size == 0)
        {
            cout << key << " not found" << endl;
            return;
        }
        size--;
        if(tree.RBT_Delete(key))
        {
            tree.Print();
        }
        cout<<key<<" not found"<<endl;
    }

    void Clear()
    {
        if (size == 0)
        {
            cout << "unsuccessfull" << endl;
            return;
        }
        size=0;
        tree.clear();
        cout << "successful" << endl;
    }

    void find(int key)
    {
        if (tree.Search(key))
            cout << key << " found" << endl;
        else
            cout << key << " not found" << endl;
    }

    void Empty()
    {
        if (size == 0)
        {
            cout << "yes" << endl;
        }
        else
        {
            cout << "no" << endl;
        }
    }

    void Size()
    {
        cout << size << endl;
    }

    void Iteration()
    {
        tree.Interation();
    }
};

int main()
{
    freopen("in.txt", "r", stdin);
    ordered_map mm;
    int count=0;
    while (true)
    {
        string command;
        cin >> command;
        count++;
        cout<<endl;
        cout<<"Cmd "<<count<<": "<<command<<" ";
        
        if (command == "Clr")
        {
            cout<<endl;
            mm.Clear();
        }
        else if (command == "Em")
        {
            cout<<endl;
            mm.Empty();
        }
        else if (command == "I")
        {
            int key;
            string ss;
            cin >> key;
            cin >> ss;
            cout<<key<<" "<<ss<<endl;
            mm.Insert(key, ss);
        }
        else if (command == "F")
        {
            int key;
            cin >> key;
            cout<<key<<endl;
            mm.find(key);
        }
        else if (command == "E")
        {
            int key;
            cin >> key;
            cout<<key<<endl;
            mm.Erase(key);
        }
        else if (command == "S")
        {
            cout<<endl;
            mm.Size();
        }

        else if (command == "Itr")
        {
            cout<<endl;
            mm.Iteration();
        }
        else
        {
            cout << "Wrong Input" << endl;
            break;
        }
    }

    return 0;
}