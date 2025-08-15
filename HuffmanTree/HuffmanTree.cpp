#include <iostream>
#include <unordered_map>
#include <vector>
#include <queue>
#include <string>

//making huffman tree
struct Node {
    int freq;
    char ch;
    Node* left;
    Node* right;

    // Default Constructor
    Node(char ch, int freq): 
    ch(ch), 
    freq(freq), 
    left(nullptr), 
    right(nullptr)
    {
    }

    // Parametrized Constructor
    Node(char ch, int freq, Node* left, Node* right):
    ch(ch),
    freq(freq),
    left(left),
    right(right)
    {
    }

};

//Defining root node
Node* root;

struct compare{
    bool operator()(Node* left, Node* right){
        return left->freq>right->freq;
    }
};

// Function to traverse huffman tree and save it in a umap
void orderTree(Node* root, std::string str, std::unordered_map<char, std::string>& huffmanCode){
    if (root == nullptr){
        return;
    }

    if (!root->left && !root->right){
        huffmanCode[root->ch] = str;
    }
    
    orderTree(root->left, str+"0", huffmanCode);
    orderTree(root->right, str+"1", huffmanCode);
}

// Function to make the Huffman Tree
void buildHuffmanTree(std::string text, std::unordered_map<char, std::string>& huffmanCode){

    // Creates an unordered map to store the frequencies of each character
    std::unordered_map<char,int> freq;
    for(char ch:text){
        freq[ch]++;
    }

    // Creates a priority queue to make the tree
    std::priority_queue<Node*,std::vector<Node*>,compare> pq;
    
    //First we create a forest of nodes, and then push them into the priority queue
    for(auto pair : freq){
        pq.push(new Node(pair.first,pair.second));
    }

    while(pq.size()!=1){
        Node* left = pq.top();
        pq.pop();
        Node* right = pq.top();
        pq.pop();

        int freqsum = left ->freq + right -> freq;
        pq.push(new Node('\0',freqsum,left,right));
    }

    // Defining address of root
    Node* root = pq.top();

    //save the tree in a u-map
    orderTree(root,"", huffmanCode);
}