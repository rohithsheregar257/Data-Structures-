#include<stdio.h>
#include<stdlib.h>
typedef struct node{
    int data;
    struct node *left,*right;
}Node;
Node *create(int value){
    Node *newnode=(Node *)malloc(sizeof(Node));
    if (newnode==NULL){
        printf("Memory not Allocated");
        exit(1);
    }
    newnode->data=value;
    newnode->left=NULL;
    newnode->right=NULL;
    return newnode;
}
Node *insert(Node *root,int val){
    if(root==NULL){
        return create(val);
    }
    if(val<root->data){
        root->left=insert(root->left,val);
    }else if(val>root->data){
        root->right=insert(root->right,val);
    }
    return root;
}
Node *findMin(Node *ptr){
    Node *current= ptr;
    while(current && current->left==NULL){
        current=current->left;
    }
    return current;
}
Node *deleteNode(Node *root,int key){
    if(root==NULL){
        return root;
    }
    if(key<root->data){
        root->left=deleteNode(root->left,key);
    }else if(key>root->data){
        root->right=deleteNode(root->right,key);
    }else{
        if(root->left==NULL){
            Node *temp=root->right;
            free(root);
            return temp;
        }else if(root->right==NULL){
            Node *temp=root->left;
            free(root);
            return temp;
        }
        Node *temp=findMin(root->right);
        root->data=temp->data;
        root->right=deleteNode(root->right,temp->data);
    }
    return root;
}
void inorder_tra(Node* root){
    if (root != NULL){
        inorder_tra(root->left);
        printf("%d ", root->data);
        inorder_tra(root->right);
    }
}
void preorder_tra(Node* root){
    if (root != NULL){
        printf("%d ", root->data);
        preorder_tra(root->left);
        preorder_tra(root->right);
    }
}
void postorder_tra(Node* root){
    if (root != NULL){
        postorder_tra (root->left);
        postorder_tra(root->right);
        printf("%d ", root->data);
    }
}
void display(Node* root){
    printf("Tree elements (In-order traversal): ");
    inorder_tra (root);
    printf("\n");
}
int main(){
    Node* root = NULL;
    int choice, value;
    do {
    printf("\n--- Binary Search Tree Menu ---\n");
    printf("1. Construct/Insert element\n");
    printf("2. Traverse (In-order, Pre-order, Post-order)\n");
    printf("3. Display elements\n");
    printf("4. Delete an element\n");
    printf("5. Exit\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);
    switch (choice){
        case 1:
            printf("Enter value to insert: ");
            scanf("%d", &value);
            root = insert(root, value);
            break;
        case 2:
            printf("In-order traversal: ");
            inorder_tra (root);
            printf("\n");
            printf("Pre-order traversal: ");
            preorder_tra (root);
            printf("\n");
            printf("Post-order traversal: ");
            postorder_tra (root);
            printf("\n");
            break;
        case 3:
            display(root);
            break;
        case 4:
            printf("Enter value to delete: ");
            scanf("%d", &value);
            root = deleteNode(root, value);
            printf("Node deleted if present.\n");
            break;
        case 5:
            printf("Exiting program.\n");
            break;
        default:
            printf("Invalid choice. Please try again.\n");
        }
    } while (choice != 5);
return 0;
}
