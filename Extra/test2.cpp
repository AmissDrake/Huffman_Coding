#include <iostream>
#include <fstream>
#include <string>

int main(){
    
    std::string filetext;
    std::string fileline;
    std::ifstream Myreadfile("testfile.txt");

    std::ifstream HuffmanFile("../File/huffmanfile.txt");
    std::string Teststring;
    std::getline(HuffmanFile,Teststring);
    std::cout<<Teststring<<"\n";
    std::getline(HuffmanFile,Teststring);
    std::cout<<Teststring<<"\n";

    while(std::getline(Myreadfile,fileline)){
        filetext.append(fileline);
    }

    Myreadfile.close();
    HuffmanFile.close();

//    std::cout<< filetext;
}