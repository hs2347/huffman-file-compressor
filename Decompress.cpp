#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <vector>

using namespace std;

// Function to read the Huffman tree structure from the file
void readHuffmanTree(ifstream &inFile, unordered_map<string, char> &huffmanCode)
{
    int size;
    inFile >> size;
    inFile.ignore();

    for (int i = 0; i < size; i++)
    {
        char c;
        string code;
        inFile >> c >> code;
        huffmanCode[code] = c;
    }
}

// Function to decompress the file
void decompressFile(string inFileName, string outFileName)
{
    ifstream inFile(inFileName, ios::binary);
    if (!inFile)
    {
        cerr << "Error: Unable to open input file." << endl;
        return;
    }

    unordered_map<string, char> huffmanCode;
    readHuffmanTree(inFile, huffmanCode);

    int padding;
    inFile >> padding;
    inFile.ignore();

    string encodedString = "";
    char byte;
    while (inFile.get(byte))
    {
        for (int i = 7; i >= 0; i--)
        {
            encodedString += ((byte >> i) & 1) ? '1' : '0';
        }
    }

    // Remove padding
    if (padding != 8)
    {
        encodedString = encodedString.substr(0, encodedString.length() - padding);
    }

    string decodedString = "";
    string currentCode = "";
    for (char bit : encodedString)
    {
        currentCode += bit;
        if (huffmanCode.count(currentCode))
        {
            decodedString += huffmanCode[currentCode];
            currentCode = "";
        }
    }

    ofstream outFile(outFileName);
    outFile << decodedString;
    outFile.close();

    inFile.close();
}

int main()
{
    string inFileName, outFileName;
    cout << "Enter the input file name: ";
    cin >> inFileName;
    cout << "Enter the output file name: ";
    cin >> outFileName;

    decompressFile(inFileName, outFileName);

    cout << "File decompressed successfully." << endl;

    return 0;
}