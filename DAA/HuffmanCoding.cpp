#include<bits/stdc++.h>
using namespace std;

struct MinHeapNode{
    char data;
    int freq; 
    MinHeapNode *left, *right; 


    MinHeapNode(char data, int freq){
        left = right = nullptr;
        this->data = data;
        this->freq = freq;
    }
};

struct compare {
    bool operator()(struct MinHeapNode* left, MinHeapNode* right){
        return (left->freq > right->freq);
    }
};


void printCodes(struct MinHeapNode* root, string code){
    if(!root)
        return;

   
    if(!root->left && !root->right)
        cout<< root->data<<" : "<<code<<"\n"<<endl;
    
    
    printCodes(root->left, code+"0");
    printCodes(root->right, code+"1");
}


void HuffmanCodes(vector<char> &data, vector<int>& freq){
    int n = data.size();

   
    priority_queue<MinHeapNode*, vector<MinHeapNode*>, compare> minHeap;

    for(int i =0;i<n;i++){
        minHeap.push(new MinHeapNode(data[i], freq[i]));
    }

   
    while(minHeap.size() != 1){
        MinHeapNode *left = minHeap.top(); minHeap.pop();
        MinHeapNode *right = minHeap.top(); minHeap.pop();

        MinHeapNode *top = new MinHeapNode('$', left->freq+right->freq);

        top->left = left;
        top->right = right;

        minHeap.push(top);
    }

 
    printCodes(minHeap.top(), "");
}


int main(){

    vector<char> data = {'a', 'b', 'c', 'd', 'e', 'f'};
    vector<int> freq = {5, 9, 12, 13, 16, 45};

    cout << "Huffman Codes:\n";
    HuffmanCodes(data, freq);

    return 0;
}