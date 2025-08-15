#include <iostream>
#include <vector>
#include <string>

int main(){
    std::vector<uint8_t> test;
    test.push_back(1);
    test.push_back(0);
    std::string teststr;

    for(int i : test){
        teststr += (char *)test.at(i);
    }

    std::cout<<teststr<<"\n";
}