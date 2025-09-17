#include <iostream>
#include <string>
#include "color.hpp"

using namespace std;

#define RED 1
#define BLACK 0

class Node
{
public:
    int key;
    string str;

    int color;
    Node *left, *right, *parent;

    Node(int k, string str, Node *parent)
    {
        this->key = k;
        this->str = str;
        this->parent = parent;
        this->color = RED;
        this->left = parent;
        this->right = parent;
    }

    bool isleftchild() const
    {
        return parent->left == this;
    }

    bool isrightchild() const
    {
        return parent->right == this;
    }

    Node *grandparent()
    {
        return parent->parent;
    }

    Node *sibblings()
    {
        if (isleftchild())
        {
            return parent->right;
        }
        else
        {
            return parent->left;
        }
    }
};

typedef Node *NodePointer;

class RBTree
{
    Node *root;
    Node *TNULL;

    Node *uncle(Node *node)
    {
        if (node->parent == TNULL || node->parent->parent == TNULL)
        {
            return TNULL;
        }
        else if (node->parent->isleftchild())
        {
            return node->parent->parent->right;
        }
        else
        {
            return node->parent->parent->left;
        }
    }

    void LeftRotate(NodePointer x)
    {
        NodePointer y = x->right;
        x->right = y->left;
        if (y->left != TNULL)
        {
            y->left->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == TNULL)
        {
            this->root = y;
        }
        else if (x->isleftchild())
        {
            x->parent->left = y;
        }
        else
        {
            x->parent->right = y;
        }
        y->left = x;
        x->parent = y;
    }

    void RightRotate(NodePointer x)
    {
        NodePointer y = x->left;
        x->left = y->right;
        if (y->right != TNULL)
        {
            y->right->parent = x;
        }
        y->parent = x->parent;
        if (x->parent == TNULL)
        {
            this->root = y;
        }
        else if (x->isrightchild())
        {
            x->parent->right = y;
        }
        else
        {
            x->parent->left = y;
        }
        y->right = x;
        x->parent = y;
    }

    void RBT_Insert_Fixup(Node *nodetofix)
    {
        while (nodetofix->parent->color == RED)
        {
            if (nodetofix->parent->isleftchild())
            {
                Node *unclenode = uncle(nodetofix);
                if (unclenode->color == RED)
                {
                    nodetofix->parent->color = BLACK;
                    unclenode->color = BLACK;
                    nodetofix->grandparent()->color = RED;
                    nodetofix = nodetofix->grandparent();
                }
                else
                {
                    if (nodetofix == nodetofix->parent->right)
                    {
                        nodetofix = nodetofix->parent;
                        LeftRotate(nodetofix);
                    }

                    nodetofix->parent->color = BLACK;
                    nodetofix->grandparent()->color = RED;
                    RightRotate(nodetofix->grandparent());
                }
            }
            else
            {
                Node *unclenode = uncle(nodetofix);
                // cout<<(unclenode==TNULL);
                if (unclenode->color == RED)
                {
                    nodetofix->parent->color == RED;
                    unclenode->color = BLACK;
                    nodetofix->grandparent()->color = RED;
                    nodetofix = nodetofix->grandparent();
                }
                else
                {
                    if (nodetofix->isleftchild())
                    {
                        nodetofix = nodetofix->parent;
                        RightRotate(nodetofix);
                    }

                    nodetofix->parent->color = BLACK;
                    nodetofix->grandparent()->color = RED;
                    LeftRotate(nodetofix->grandparent());
                }
            }
        }
        root->color = BLACK;
    }

    void RBT_Transplant(Node *u, Node *v)
    {
        if (u->parent == TNULL)
        {
            root = v;
        }
        else if (u->isleftchild())
        {
            u->parent->left = v;
        }
        else
        {
            u->parent->right = v;
        }
        v->parent = u->parent;
    }

    Node *Tree_Minimum(Node *node)
    {
        while (node->left != TNULL)
        {
            node = node->left;
        }
        return node;
    }

    Node *Tree_Maximum(Node *node)
    {
        while (node->right != TNULL)
        {
            node = node->right;
        }
        return node;
    }

    void RBT_Delete_Fixup(Node *nodetofix)
    {
        while ((nodetofix != root) && (nodetofix->color == BLACK))
        {
            if (nodetofix->isleftchild())
            {
                Node *w = nodetofix->sibblings();
                if (w->color == RED)
                {
                    w->color = BLACK;
                    nodetofix->parent->color = RED;
                    LeftRotate(nodetofix->parent);
                    w = nodetofix->sibblings();
                }
                if (w->left->color == BLACK && w->right->color == BLACK)
                {
                    w->color = RED;
                    nodetofix = nodetofix->parent;
                }
                else
                {
                    if (w->right->color == BLACK)
                    {
                        w->left->color = BLACK;
                        w->color = RED;
                        RightRotate(w);
                        w = nodetofix->sibblings();
                    }
                    w->color = nodetofix->parent->color;
                    nodetofix->parent->color = BLACK;
                    w->right->color = BLACK;
                    LeftRotate(nodetofix->parent);
                    nodetofix = root;
                }
            }
            else
            {
                Node *w = nodetofix->sibblings();
                if (w->color == RED)
                {
                    w->color = BLACK;
                    nodetofix->parent->color = RED;
                    RightRotate(nodetofix->parent);
                    w = nodetofix->sibblings();
                }
                if (w->right->color == BLACK && w->left->color == BLACK)
                {
                    w->color = RED;
                    nodetofix = nodetofix->parent;
                }
                else
                {
                    if (w->left->color == BLACK)
                    {
                        w->right->color = BLACK;
                        w->color = RED;
                        LeftRotate(w);
                        w = nodetofix->parent->left;
                    }
                    w->color = nodetofix->parent->color;
                    nodetofix->parent->color = BLACK;
                    w->left->color = BLACK;
                    RightRotate(nodetofix->parent);
                    nodetofix = root;
                }
            }
        }
        nodetofix->color = BLACK;
    }

    void Printtree(Node *node)
    {
        if (node == TNULL)
            return;
        if (node->color == RED)
        {
            cout << dye::red(node->key);
            cout << dye::red("_");
            cout << dye::red(node->str);
        }
        else
        {
            cout << node->key << "_" << node->str;
        }
        if (node->left == TNULL && node->right == TNULL)
            return;
        cout << "(";
        Printtree(node->left);
        cout << ",";
        Printtree(node->right);
        cout << ")";
    }

public:
    RBTree()
    {
        // Initialize NULL node;
        TNULL = new Node(0, "", NULL);
        TNULL->color = BLACK;
        TNULL->parent = TNULL->left = TNULL->right = NULL;
        this->root = TNULL;
    }

    void Insert(int key, string str)
    {
        Node *nodetoinsert = new Node(key, str, TNULL);
        nodetoinsert->left = nodetoinsert->right = TNULL;

        Node *currpar = TNULL;
        Node *currnode = root;
        // cout<<(currnode!=TNULL)<<endl;
        while (currnode != TNULL)
        {
            currpar = currnode;
            // cout<<currnode->key;
            if(currnode->key==key)
            {
                currnode->str=str;
                return;
            }
            else if (nodetoinsert->key < currnode->key)
                currnode = currnode->left;
            else
                currnode = currnode->right;
        }
        nodetoinsert->parent = currpar;
        if (currpar == TNULL)
            root = nodetoinsert;
        else if (nodetoinsert->key < currpar->key)
            currpar->left = nodetoinsert;
        else
            currpar->right = nodetoinsert;
        //cout << key << endl;
        RBT_Insert_Fixup(nodetoinsert);
    }

    bool RBT_Delete(int keytodelete)
    {
        Node *nodetodelete = TNULL;
        Node *temp = root;
        while (temp != TNULL)
        {
            if (temp->key == keytodelete)
                nodetodelete = temp;
            if (keytodelete < temp->key)
                temp = temp->left;
            else
                temp = temp->right;
        }

        if (nodetodelete == TNULL)
        {
            // Key is not found.
            return false;
        }

        Node *x, *y;
        y = nodetodelete;
        int y_original_color = y->color;
        if (nodetodelete->left == TNULL)
        {
            // If left child is null
            // This also covers the condition where both child is null.
            x = nodetodelete->right;
            RBT_Transplant(nodetodelete, nodetodelete->right);
        }
        else if (nodetodelete->right == TNULL)
        {
            // If the right child is null.
            x = nodetodelete->left;
            RBT_Transplant(nodetodelete, nodetodelete->left);
        }
        else
        {
            /*   Using the minimum value of right subtree   */
            // When both child is present.
            // y = Tree_Minimum(nodetodelete->right);
            // y_original_color = y->color;
            // x = y->right;
            // if (y->parent == nodetodelete)
            // {
            //     x->parent = y;
            // }
            // else
            // {
            //     RBT_Transplant(y, y->right);
            //     y->right = nodetodelete->right;
            //     y->right->parent = y;
            // }
            // RBT_Transplant(nodetodelete, y);
            // y->left = nodetodelete->left;
            // y->left->parent = y;
            // y->color = nodetodelete->color;

            /*  Using maximum of left subtree*/
            y = Tree_Maximum(nodetodelete->left);
            y_original_color = y->color;
            x = y->left;
            if (y->parent == nodetodelete)
            {
                x->parent = y;
            }
            else
            {
                RBT_Transplant(y, y->left);
                y->left = nodetodelete->left;
                y->left->parent = y;
            }
            RBT_Transplant(nodetodelete, y);
            y->right = nodetodelete->right;
            y->right->parent = y;
            y->color = nodetodelete->color;

            // Using the maximum of left subtree but didn't use Transplant.
            // y = Tree_Maximum(nodetodelete->left);
            // y_original_color = y->color;
            // x = y->left;

            // nodetodelete->key = y->key;
            // nodetodelete->str = y->str;
            // if (y->parent == nodetodelete)
            // {
            //     nodetodelete->left = x;
            //     x->parent = nodetodelete;
            // }
            // else
            // {
            //     x->parent = y->parent;
            //     y->parent->right = x;
            //}
        }

        if (y_original_color == BLACK)
            RBT_Delete_Fixup(x);
        return true;
    }

    bool Search(int keytosearch)
    {
        Node *node=root;
        while(node!=TNULL)
        {
            if(node->key==keytosearch)
            {
                return true;
            }
            if(keytosearch<node->key)
            {
                node=node->left;
            }
            else
            {
                node=node->right;
            }
        }
        return false;
    }

    void Print()
    {
        //cout << "(";
        Printtree(root);
        //cout << ")";
        cout << endl;
    }

    void Deletetree(Node *node)
    {
        if(node==TNULL)
        {
            return;
        }
        Deletetree(node->left);
        Deletetree(node->right);
        delete node;
    }

    void clear()
    {
        Deletetree(root);
        root=TNULL;
    }

    void InorderTraverse(Node *node)
    {
        if(node==TNULL)
            return;
        InorderTraverse(node->left);
        if(node->color==RED)
        {
            cout<<dye::red(node->key)<<dye::red("_")<<dye::red(node->str)<<endl;;
        }
        else
        {
            cout<<node->key<<"_"<<node->str<<endl;
        }
        InorderTraverse(node->right);
    }

    void Interation()
    {
        InorderTraverse(root);
    }
};

// int main()
// {
//     RBTree rbt;
//     rbt.Insert(10, "Thors");
//     rbt.Print();
//     rbt.Insert(34, "Canute");
//     rbt.Print();
//     rbt.Insert(43, "Olaf");
//     // cout<<"Inserted"<<endl;
//     rbt.Print();
//     rbt.Insert(15, "Einer");
//     rbt.Print();
//     rbt.Insert(40, "Olmar");
//     rbt.Print();
//     rbt.Insert(53, "Floki");
//     rbt.Print();
//     rbt.Insert(90, "Thorfinn");
//     rbt.Print();
//     rbt.Insert(12, "Snake");
//     rbt.Print();
//     rbt.Insert(78, "Askeladd");
//     rbt.Print();
//     cout << "Delete" << endl;
//     rbt.RBT_Delete(40);
//     rbt.Print();
//     cout << "Delete" << endl;
//     rbt.RBT_Delete(78);
//     cout << "Delete" << endl;
//     rbt.RBT_Delete(12);
//     rbt.Print();
// }