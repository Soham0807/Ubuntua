#include<iostream>
#include<string>
using namespace std;

struct Node{
    char data;
    Node *left, *right;
    Node(char val){
        data = val;
        left = right = nullptr;
    }
};

bool isOperator(char c){
    return (c == '&' || c == '|' || c == '!');
}

Node* buildTree(string &prefix, int &i){
    if(i>=prefix.length()) return nullptr;

    Node* root = new Node(prefix[i]);
    i++;

    if(isOperator(root->data)){
        if(root->data == '!'){
            root->left = buildTree(prefix, i);
        } else {
            root->left = buildTree(prefix, i);
            root->right = buildTree(prefix, i);
        }
    }

    return root;
}

void inorder(Node* root) {
    if (!root) return;
    if (isOperator(root->data)) cout << "(";
    inorder(root->left);
    cout << root->data;
    inorder(root->right);
    if (isOperator(root->data)) cout << ")";
}

void preorder(Node* root) {
    if (!root) return;
    cout << root->data;
    preorder(root->left);
    preorder(root->right);
}

void postorder(Node* root) {
    if (!root) return;
    postorder(root->left);
    postorder(root->right);
    cout << root->data;
}



void swapSubtrees(Node* root) {
    if (!root) return;
    swap(root->left, root->right);
    swapSubtrees(root->left);
    swapSubtrees(root->right);
}