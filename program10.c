#include<stdio.h>
#include<stdlib.h>

struct Node {
    int key;
    struct Node *left, *right;

};

struct Node* createNode(int key)
{
     struct Node *p=(struct Node*)malloc(sizeof(struct Node));
     p->key = key;
     p->left= p->right = NULL;
     return p;
}

struct Node* insert (struct Node *root,int key)
{
    if (root == NULL)
    return createNode(key);

    if (key<root->key)
    root->left=insert(root->left,key);
    else if (key>root->key)
    root->right=insert(root->right,key);
    else
    printf("Duplicate key\n");

    return root;

}

void inorder(struct Node* root)
{
     if(root!=NULL)
     {
        inorder(root->left);
        printf("%d\n", root->key);
        inorder(root->right);
     }
}

void preorder(struct Node* root)
{
    if(root!=NULL)
    {
        printf("%d\n",root->key);
        preorder(root->left);
        preorder(root->right);
    }
}

struct Node* search(struct Node *root, int key)
{
    if(root==NULL|| root->key==key)
    return root;

    if(key<root->key)
    return search(root->left,key);

    return search(root->right,key);
}

int main()
{
    struct Node *root = NULL, *result;  
    int choice, key;

    do {
        printf("\n1.Insert 2.Inorder 3.Preorder 4.Search 5.Exit\nChoice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Key: ");
                scanf("%d", &key);
                root = insert(root, key);
                break;
            case 2:
                inorder(root);
                printf("\n");
                break;
            case 3:
                preorder(root);
                printf("\n");
                break;
            case 4:
                printf("Search key: ");
                scanf("%d", &key);
                if (search(root, key) != NULL)
                    printf("Found\n");
                else
                    printf("Not found\n");
                break;
            case 5:
                printf("Exit\n");
                break;
            default:
                printf("Invalid\n");
        }
    } while (choice != 5);

    return 0;
}
