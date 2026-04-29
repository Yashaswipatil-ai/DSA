#include <stdio.h>
#include <stdlib.h>

struct tree {
    int data;
    struct tree *left;
    struct tree *right;
};

typedef struct tree TREE;

TREE* insert(TREE *root, int data);
void inorder(TREE *root);
TREE* delete_node(TREE *root, int data);

TREE* insert(TREE *root, int data)
{
    TREE *newnode, *currnode, *parent;

    newnode = (TREE*)malloc(sizeof(TREE));
    if(newnode == NULL)
        return root;

    newnode->data = data;
    newnode->left = NULL;
    newnode->right = NULL;

    if(root == NULL)
        return newnode;

    currnode = root;
    parent = NULL;

    while(currnode != NULL)
    {
        parent = currnode;
        if(data < currnode->data)
            currnode = currnode->left;
        else
            currnode = currnode->right;
    }

    if(data < parent->data)
        parent->left = newnode;
    else
        parent->right = newnode;

    return root;
}

void inorder(TREE *root)
{
    if(root != NULL)
    {
        inorder(root->left);
        printf("%d ", root->data);
        inorder(root->right);
    }
}

TREE* delete_node(TREE *root, int data)
{
    TREE *currnode, *parent, *successor, *p;

    if(root == NULL)
        return root;

    parent = NULL;
    currnode = root;

    while(currnode != NULL && data != currnode->data)
    {
        parent = currnode;
        if(data < currnode->data)
            currnode = currnode->left;
        else
            currnode = currnode->right;
    }

    if(currnode == NULL)
        return root;

    if(currnode->left == NULL)
        p = currnode->right;
    else if(currnode->right == NULL)
        p = currnode->left;
    else
    {
        successor = currnode->right;
        while(successor->left != NULL)
            successor = successor->left;

        successor->left = currnode->left;
        p = currnode->right;
    }

    if(parent == NULL)
    {
        free(currnode);
        return p;
    }

    if(currnode == parent->left)
        parent->left = p;
    else
        parent->right = p;

    free(currnode);
    return root;
}

int main()
{
    TREE *root = NULL;
    int choice, data;

    while(1)
    {
        printf("\n1.Insert\n2.Inorder\n3.Delete\n4.Exit\n");
        scanf("%d", &choice);

        switch(choice)
        {
            case 1:
                scanf("%d", &data);
                root = insert(root, data);
                break;

            case 2:
                inorder(root);
                break;

            case 3:
                scanf("%d", &data);
                root = delete_node(root, data);
                break;

            case 4:
                exit(0);
        }
    }
}
