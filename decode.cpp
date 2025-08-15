// Include
#include <iostream>
#include <unordered_map>
#include <vector>
#include <cstdint>
#include <fstream>
#include <string>
#include "./HuffmanTree/HuffmanTree.cpp"

// Creating variables to store final output and huffmanCode dictionary
std::string finaltext;
std::unordered_map<char, std::string> huffmanCode;

//Reverse engineer unordered_map from text file
void reconstructumap(){
    std::ifstream HuffmanFile("./File/huffmanfile.txt");
    std::string fileline;
    while(std::getline(HuffmanFile,fileline)){
        std::string ch;
        for(char i : fileline){
            while(i!=' '){
                ch += i;
                continue;
            }
            while(i=' '){
                continue;
            }
            huffmanCode[i] = ch;
        }
    }    
}

//Decode
void decode(std::vector<uint8_t>& vec){

    // Method 1 of decoding; decoding from tree

    // Node* curr = root;
    // for (char bit : str) {
    //         if (bit == '0') {
    //             curr = curr->left;
    //         }
    //         else {
    //             curr = curr->right;
    //         }

    //         // Reached a leaf node
    //         if (!curr->left && !curr->right) {
    //             finaltext += curr->ch;
    //             curr = root;
    //         }
    //     }
    
    // Method 2 of decoded; decoding from unordered_map
    std::string temp;
    for(int i = 0; i<vec.size(); i++){
        temp += vec.at(i);
        if(huffmanCode[temp]){
            finaltext+= huffmanCode[temp];
            temp = "";
        }
    }
}

//Main
int main(int argc, char *argv[]){
    //Opening the files
    std::string fileline;
    std::string filetext;
    std::ifstream Myreadfile("./File/outputfile.txt", std::ios::in | std::ios::binary);
    std::ofstream Mywritefile("./File/Reconstructed.txt");

    // Finding the size of file for reading it
    Myreadfile.seekg(0, std::ios::end);
    size_t size = Myreadfile.tellg();
    Myreadfile.seekg(0);

    // Reading the contents of the binary file into a vector of uint_8
    std::vector<uint8_t> buffer{};
    buffer.resize(size);
    Myreadfile.read(reinterpret_cast<char*>(buffer.data()), size);

    // Issue : Unable to read from the binary file and convert it into a string.
    // Due to this, the program doesn't work. 

    // Calling the reconstruct u_map function
    reconstructumap();

    // Closing the files
    Myreadfile.close();
    Mywritefile.close();
}