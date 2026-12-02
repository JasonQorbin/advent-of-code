//
// Created by jason on 2026/12/02.
//
#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <vector>
#include <string>

int main (int argc, char** argv) {
    using namespace std;

    // The program must get an input file as an argument.
    if (argc < 2 ) {
        cerr << "Usage: " << argv[0] << " input_file_path" << std::endl;
        return 1;
    }

    ifstream inputFile (argv[1]);

    if (!inputFile.is_open()) {
        cerr << "Failed to open the file (" << argv[1] << ")" << std::endl;
        return 1;
    }

    map<int,int> frequencyMap;
    string line;
    while (getline(inputFile, line)) {
        int number = stoi(line);
        if (frequencyMap.contains(number)) {
            frequencyMap[number] = frequencyMap[number] + 1;
        } else {
            frequencyMap[number] = 1;
        }
    }

    inputFile.close();

    vector<pair<int,int>> idVector;


    for (const auto& [id, frequency] : frequencyMap) {
        idVector.push_back(make_pair(id, frequency));
    }

    std::sort(idVector.begin(), idVector.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    } );

    cout << "The 3 most common ids are:" << endl;
    int product = 1;
    for (int i = 0 ; i < 3; ++i) {
        pair<int,int> item = idVector[i];
        cout << "ID: " << item.first << " | " << "Freq: " << item.second << endl;
        product *= item.first;
    }

    cout << "and the product of the ids is " << product << endl;

    //Part 2 of the puzzle:

    product = 1;
    cout << "The 3 least common ids are:" << endl;
    int vectorLength = idVector.size();
    for (int i = 1; i <= 3; i++) {
        pair<int, int> item = idVector[vectorLength - i];
        cout << "ID: " << item.first << " | " << "Freq: " << item.second << endl;
        product *= item.first;
    }

    cout << "and the product of the ids is " << product << endl;
}