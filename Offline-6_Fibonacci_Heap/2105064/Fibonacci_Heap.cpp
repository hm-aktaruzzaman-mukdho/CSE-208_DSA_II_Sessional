#include <iostream>
#include <cstring>
#include <unordered_map>
#include <cmath>
#include <vector>
#include <fstream>
#include <queue>

using namespace std;

std::ofstream outputFile("integer.txt");
// The node class for fibonacci heap
class Node
{
public:
    int key;
    int value;
    int degree = 0;    // The number of child of this node.Default value is 0
    bool mark = false; // Marks if this node has lost a child after this was made the chile pointer of another node.

    Node *parent = NULL; // Pointer to it's parent
    Node *child = NULL;  // Only one child pointer is enough since the childs will be linked together in a doubly linked list.
    Node *left = this;
    Node *right = this;
};

// This is the implementation of a max Fibonacci heap.
class Fibonacci_Heap
{
public:
    Node *maximum = NULL;
    Node *rootlist = NULL; // Points to the first node of the doubly linked list of the root of various heap ordered binomial trees
    int nodecount = 0;

    unordered_map<int, Node *> umap;

    bool is_empty()
    {
        return nodecount == 0;
    }

    Node *find_max()
    {
        return maximum;
    }

    void insert(int key, int value)
    {
        Node *newnode = new Node;
        newnode->key = key;
        newnode->value = value;
        umap[value] = newnode;
        // if (maximum == NULL) // It also implies that the root list is also null
        // {
        //     maximum = newnode;
        //     rootlist = newnode;
        // }
        // else
        // {
        //     // Inserting the newnode to right of the maximum.
        //     maximum->right->left = newnode;
        //     newnode->right = maximum->right;
        //     newnode->left = maximum;
        //     maximum->right = newnode;
        // }

        // if (maximum->key < newnode->key)
        //     maximum = newnode;

        merge_with_rootlist(newnode);
        if (maximum == NULL || maximum->key < newnode->key)
            maximum = newnode;

        nodecount++;
    }

    void Delete(int value)
    {
        increase_key(value, maximum->key + 1);
        extract_max();
    }

    void consolidate()
    {
        int checkarraysize = ceil((log(nodecount)) / (log(2)));
        Node *array[checkarraysize];
        for (int i = 0; i < checkarraysize; i++)
            array[i] = NULL;

        vector<Node *> nodesofrootlist;

        Node *temp = rootlist;
        do
        {
            // outputFile << "Root list extract infinity" << endl;
            nodesofrootlist.push_back(temp);
            temp = temp->right;
        } while (temp != rootlist);

        for (int w = 0; w < nodesofrootlist.size(); w++)
        {
            // outputFile << "Rootlist go through" << endl;
            Node *x = nodesofrootlist[w];
            int d = x->degree;
            while (array[d] != NULL)
            {
                // outputFile << "Found same rank" << endl;
                Node *y = array[d];
                if (x->key < y->key)
                {
                    swap(x, y);
                }

                heap_link(y, x);
                array[d] = NULL;
                d++;
            }
            array[d] = x;
        }

        for (int i = 0; i < checkarraysize; i++)
        {
            // outputFile << "Finding maximum" << endl;
            if (array[i] != NULL)
            {
                if (array[i]->key > maximum->key)
                    maximum = array[i];
            }
        }
    }

    Node *extract_max()
    {
        Node *toreturn = maximum;
        umap[maximum->value] = NULL;
        if (toreturn != NULL)
        {
            if (toreturn->child != NULL)
            {
                vector<Node *> child_list;
                Node *x = toreturn->child;
                do
                {
                    // outputFile << "Child list extraction" << endl;
                    child_list.push_back(x);
                    x = x->left;
                } while (x != toreturn->child);

                while (!child_list.empty())
                {
                    // outputFile << "Child merge" << endl;
                    Node *temp = child_list.back();
                    merge_with_rootlist(temp);
                    child_list.pop_back();
                }
            }
            remove_from_rootlist(toreturn);
            umap[toreturn->value] = NULL;

            if (toreturn == toreturn->right)
            {
                rootlist = maximum = NULL;
            }
            else
            {
                maximum = toreturn->right;
                consolidate();
            }
        }

        return toreturn;
        // If there was atleast one element in the heap the function will come here.
    }

    void increase_key(int value, int new_key)
    {
        Node *nodetochange = umap[value];

        if (nodetochange->key > new_key)
            return;
        nodetochange->key = new_key;
        Node *parent = nodetochange->parent;
        if (parent != NULL && parent->key < nodetochange->key)
        {
            cut(parent, nodetochange);
            cascade_cut(parent);
        }
        if (nodetochange->key > maximum->key)
        {
            maximum = nodetochange;
        }
    }

    void cut(Node *parent, Node *child)
    {
        remove_from_childlist(parent, child);
        parent->degree--;
        merge_with_rootlist(child);
        child->parent = NULL;
        child->mark = false;
    }

    void cascade_cut(Node *node)
    {
        Node *parent = node->parent;
        if (parent != NULL)
        {
            if (node->mark == false)
            {
                node->mark = true;
            }
            else
            {
                cut(parent, node);
                cascade_cut(parent);
            }
        }
    }

    /*
        Parent degree and mark will be updated by the merge and remove function

    */

    void heap_link(Node *node, Node *parent)
    {
        remove_from_rootlist(node);
        node->left = node->right = node;
        merge_with_child_list(parent, node);
        parent->degree++;
        node->parent = parent;
        node->mark = false;
    }

    void merge_with_rootlist(Node *node)
    { // Merging at the end of the rootlist.
        if (rootlist == NULL)
        {
            rootlist = node;
        }
        else
        {
            node->left = rootlist->left;
            node->right = rootlist;
            node->left->right = node;
            rootlist->left = node;
            node->parent = NULL;

            // node->right = rootlist->right;
            // node->left = rootlist;
            // rootlist->right->left = node;
            // rootlist->right = node;
        }
    }

    void merge_with_child_list(Node *parent, Node *node)
    {
        if (parent->child == NULL)
        {
            parent->child = node;
            node->parent = parent;
        }
        else
        {
            node->right = parent->child->right;
            node->left = parent->child;
            node->parent = parent;
            // Child pointer of the node will be already updated so we need to change the parent.
            parent->child->right->left = node;
            parent->child->right = node;
        }
        // parent->degree++;
    }

    void remove_from_rootlist(Node *node)
    {
        // If there are children of this node then they will also be moved with node.
        if (node == rootlist)
            rootlist = node->right;
        node->left->right = node->right;
        node->right->left = node->left;
    }

    void remove_from_childlist(Node *parent, Node *node)
    {
        if (parent->child == parent->child->right) // When we are deleting the only child the parent has.
        {
            parent->child = NULL;
        }
        else if (parent->child == node)
        {
            parent->child = parent->child->right;
            node->right->parent = parent;
        }
        node->left->right = node->right;
        node->right->left = node->left;

        // Degree of parent will be changed here
        // parent->degree--;
        // parent->mark = true;
    }

    queue<Node *> traker;
    void Print_details(Node *root)
    {
        if (root==NULL || root->degree == 0)
        {
            outputFile << endl;
            return;
        }
        outputFile << " -> ";
        Node *iterate = root->child;
        for (int i = 0; i < root->degree; i++)
        {
            // outputFile<<"Degree go through"<<endl;
            if (iterate->degree > 0)
            {
                traker.push(iterate);
            }
            outputFile << "(" << iterate->key << "," << iterate->value << ")";
            if (i != root->degree - 1)
            {
                outputFile << ",";
            }
            iterate = iterate->right;
        }
        outputFile << endl;
    }
    void print()
    {
        int k = 0;
        Node *temp = rootlist;
        if(temp==NULL)
        {
            outputFile<<"The heap is empty"<<endl;
            return;
        }
        do
        {
            outputFile << "Tree " << ++k << ":";
            traker.push(temp);
            while (!traker.empty())
            {
                // outputFile<<"Print while"<<endl;
                Node *temp2 = traker.front();
                traker.pop();
                outputFile << "(" << temp2->key << "," << temp2->value << ")";
                Print_details(temp2);
            }
            temp = temp->right;
        } while (temp != rootlist);
    }

    // void printlist(Node * node)
    // {
    //     Node *temp=node;
    //     do{
    //         cout<<"("<<temp->key<<","<<temp->value<<")";
    //         temp=temp->right;
    //         if(temp!=node)
    //         {
    //             cout<<",";
    //         }
    //     }while(temp!=node);
    //     cout<<endl;
    // }

    // void printdetails(Node *root)
    // {
    //     if(root->degree==0)
    //     {
    //         return;
    //     }
        
    //     Node * child=root->child;

    //     do
    //     {
    //         cout<<"("<<root->key<<","<<root->value<<") ->";
    //         printlist(child);
    //         printdetails(child);
    //         child=child->right;
    //     }while(child!=root->child);
    // }

    // void print()
    // {
    //     Node * temp=rootlist;
    //     int count=0;
    //     if(rootlist==NULL)
    //     {
    //         cout<<"EMPTY HEAP"<<endl;
    //         return;
    //     }

    //     do
    //     {
    //         count++;
    //         cout<<"Tree "<<count <<" :";
    //         cout<<"("<<temp->key<<","<<temp->value<<")";
    //         if(temp->child!=NULL)
    //         {
    //             cout<<"->";
    //             printdetails(temp);
    //         }
    //         cout<<endl;
    //         temp=temp->right;
    //     } while (temp!=rootlist);
    //     //cout<<endl;        
    // }
};

class Priority_Queue
{
public:
    Fibonacci_Heap make_heap()
    {
        return Fibonacci_Heap();
    }

    bool is_empty(Fibonacci_Heap heap)
    {
        return heap.is_empty();
    }

    void insert(Fibonacci_Heap heap, int key, int value)
    {
        heap.insert(key, value);
    }

    Node *extract_max(Fibonacci_Heap heap)
    {
        return heap.extract_max();
    }

    void increase_key(Fibonacci_Heap heap, int value, int new_key)
    {
        heap.increase_key(value, new_key);
    }

    void Delete(Fibonacci_Heap heap, int value)
    {
        heap.Delete(value);
    }

    Fibonacci_Heap meld(Fibonacci_Heap heap1, Fibonacci_Heap heap2)
    {
        Fibonacci_Heap newheap;
        newheap.nodecount = heap1.nodecount + heap2.nodecount;
        if (heap1.maximum->key > heap2.maximum->key)
        {
            newheap.maximum = heap1.maximum;
        }
        else
        {
            newheap.maximum = heap2.maximum;
        }

        newheap.rootlist = heap1.rootlist;

        Node *newfront = newheap.rootlist;
        Node *newrear = newheap.rootlist->left;

        Node *oldheapfront = heap2.rootlist;
        Node *oldheapback = heap2.rootlist->left;

        newfront->left = oldheapback;
        oldheapback->right = newfront;

        oldheapfront->left = newrear;
        newrear->right = oldheapback;

        newheap.umap.insert(heap1.umap.begin(), heap1.umap.end());
        newheap.umap.insert(heap2.umap.begin(), heap2.umap.end());

        heap1.maximum = heap1.rootlist = NULL;
        heap2.maximum = heap2.rootlist = NULL;
        heap1.nodecount = heap2.nodecount = 0;
        heap1.umap.clear();
        heap2.umap.clear();

        return newheap;
    }

    Node *find_max(Fibonacci_Heap heap)
    {
        return heap.find_max();
    }

    void print(Fibonacci_Heap heap)
    {
        heap.print();
    }

    bool areFilesEqual(const std::string &filePath1, const std::string &filePath2)
    {
        std::ifstream file1(filePath1, std::ios::binary | std::ios::ate);
        std::ifstream file2(filePath2, std::ios::binary | std::ios::ate);

        if (!file1.is_open() || !file2.is_open())
        {
            std::cerr << "Error opening files." << std::endl;
            return false;
        }

        file1.seekg(0, std::ios::beg);
        file2.seekg(0, std::ios::beg);

        char ch1, ch2;

        while (file1.get(ch1) && file2.get(ch2))
        {
            if (ch1 != ch2)
            {
                file1.close();
                file2.close();
                return false; // Files have different content
            }
        }

        file1.close();
        file2.close();
        return true; // Files are identical
    }

    void Test()
    {

        Fibonacci_Heap f = make_heap();
        f.insert(2, 1);
        f.insert(4, 3);
        f.insert(19, 5);
        f.insert(3, 4);
        f.insert(22, 7);
        f.insert(20, 6);
        f.insert(5, 2);
        f.insert(6, 10);
        f.insert(23, 8);
        f.insert(12, 9);
        f.extract_max();
        f.print();
        // outputFile << "First print" << endl;
        //  f.Delete(10);
        f.increase_key(10, 50);
        // outputFile << "Key increased" << endl;
        f.print();
        f.extract_max();
        f.print();
        f.Delete(9);
        f.print();
        for (int i = 0; i < 10; i++)
        {
            f.insert(i + 40, i + 100);
        }
        f.print();

        f.extract_max();
        f.print();

        Fibonacci_Heap f2 = make_heap();
        outputFile<<endl<<"Heap 2   :"<<endl;
        for(int i=0;i<10;i++)
        {
            f2.insert(i+70,i+120);
        }
        f2.print();
        f2.extract_max();
        f2.print();

        Fibonacci_Heap f3=meld(f,f2);
        outputFile<<"New heap"<<endl;
        f3.print();
        f3.extract_max();
        f3.print();

        if (areFilesEqual("integer.txt", "output.txt"))
        {
            std::cout << "passed" << std::endl;
        }
        else
        {
            std::cout << "not passed" << std::endl;
        }
    }
};

int main()
{

    Priority_Queue pq;
    pq.Test();
}