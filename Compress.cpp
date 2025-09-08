#include <iostream>
#include <fstream>
#include <string>
#include <queue>
#include <unordered_map>

using namespace std;

// Node structure for the Huffman tree
struct Node
{
    char data;
    int freq;
    Node *left, *right;

    Node(char data, int freq)
    {
        this->data = data;
        this->freq = freq;
        left = right = nullptr;
    }
};

// Comparison structure for the priority queue
struct compare
{
    bool operator()(Node *l, Node *r)
    {
        return (l->freq > r->freq);
    }
};

// Function to print Huffman codes
void printCodes(struct Node *root, string str, unordered_map<char, string> &huffmanCode)
{
    if (!root)
        return;

    if (root->data != '$')
        huffmanCode[root->data] = str;

    printCodes(root->left, str + "0", huffmanCode);
    printCodes(root->right, str + "1", huffmanCode);
}

// Function to build the Huffman tree and generate codes
void HuffmanCodes(string text, unordered_map<char, int> &freq, unordered_map<char, string> &huffmanCode)
{
    priority_queue<Node *, vector<Node *>, compare> minHeap;

    for (auto pair : freq)
        minHeap.push(new Node(pair.first, pair.second));

    while (minHeap.size() != 1)
    {
        Node *left = minHeap.top();
        minHeap.pop();

        Node *right = minHeap.top();
        minHeap.pop();

        Node *top = new Node('$', left->freq + right->freq);
        top->left = left;
        top->right = right;
        minHeap.push(top);
    }

    printCodes(minHeap.top(), "", huffmanCode);
}

// Function to write the compressed file
void writeCompressedFile(string fileName, unordered_map<char, string> &huffmanCode, string text)
{
    ofstream outFile(fileName, ios::binary);

    // Write the Huffman tree structure to the file
    outFile << huffmanCode.size() << endl;
    for (auto pair : huffmanCode)
    {
        outFile << pair.first << " " << pair.second << endl;
    }

    // Write the encoded data to the file
    string encodedString = "";
    for (char c : text)
    {
        encodedString += huffmanCode[c];
    }

    // Pad the encoded string to make its length a multiple of 8
    int padding = 8 - (encodedString.length() % 8);
    if (padding != 8)
    {
        for (int i = 0; i < padding; i++)
            encodedString += '0';
    }

    outFile << padding << endl;

    // Convert the encoded string to bytes and write to the file
    for (int i = 0; i < encodedString.length(); i += 8)
    {
        string byteString = encodedString.substr(i, 8);
        char byte = (char)stoi(byteString, nullptr, 2);
        outFile.write(&byte, 1);
    }

    outFile.close();
}

int main()
{
    string inFileName, outFileName;
    cout << "Enter the input file name: ";
    cin >> inFileName;
    cout << "Enter the output file name: ";
    cin >> outFileName;

    ifstream inFile(inFileName);
    if (!inFile)
    {
        cerr << "Error: Unable to open input file." << endl;
        return 1;
    }

    string text((istreambuf_iterator<char>(inFile)), (istreambuf_iterator<char>()));
    inFile.close();

    unordered_map<char, int> freq;
    for (char c : text)
        freq[c]++;

    unordered_map<char, string> huffmanCode;
    HuffmanCodes(text, freq, huffmanCode);

    writeCompressedFile(outFileName, huffmanCode, text);

    cout << "File compressed successfully." << endl;

    return 0;
}