//include
#include <iostream>
#include <unordered_map>
#include <fstream>
#include <string>
#include <queue>
#include <vector>
#include <cstdint>
#include "./HuffmanTree/HuffmanTree.cpp" //including the custom include file

std::vector<bool> coded; //vector of final compressed code
std::vector<uint8_t> writedata; //vector to write data into a binary file

void encode(std::string text, std::unordered_map<char, std::string>& huffmanCode){
    // Call function to build the tree
    buildHuffmanTree(text, huffmanCode);

    // Creating the final code
    for (char ch : text) {
        for (auto c : huffmanCode[ch]) {
            coded.push_back(c == '1');
        }
    }

    // Writing the huffmancode somewhere
    std::ofstream HuffmanFile("./File/huffmanfile.txt");
    std::string HuffmanFileText = "";
    for (auto pair : huffmanCode){
        HuffmanFileText += pair.second;
        HuffmanFileText += " ";
        HuffmanFileText += pair.first;
        HuffmanFileText += "\n";
    }
    HuffmanFile<< HuffmanFileText;
    HuffmanFile.close();
}

int main(int argc, char *argv[]){
    //Opening a file and converting the text into a string
    std::string filetext;
    std::string fileline;
    std::ifstream Myreadfile("./File/inputfile.txt");
    std::ofstream Mywritefile("./File/outputfile.txt", std::ios::out | std::ios::binary);

    while(std::getline(Myreadfile,fileline)){
        filetext.append(fileline);
    }
    
    // Calling the encoding function
    std::unordered_map<char, std::string> huffmanCode;
    encode(filetext, huffmanCode);
    
    // Converting bool to uint_8
    for (int i =0; i< coded.size()/8; ++i) {
    std::uint8_t val;
        for (int j = 0; j < 8; ++j) {
            if (coded[i*8+j]){
            val |= (1 << j);
            }
        }
    writedata.push_back(val);
    }

    // Writing uint_8 to a binary file
    const std::vector<uint8_t>  buffer(writedata);
    Mywritefile.write(reinterpret_cast<const char*>(buffer.data()), buffer.size());
    
    // Closing the files
    Myreadfile.close();
    Mywritefile.close();
}