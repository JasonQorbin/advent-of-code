//
// Created by jason on 2026/12/02.
//

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>

int getDistance(const std::string&);

int main(int argc, char** argv) {
    using namespace std;

    // The program must get an input file as an argument.
    if (argc < 2 ) {
        cerr << "Usage: " << argv[0] << " input_file_path" << std::endl;
        return 1;
    }

    ifstream inputFile(argv[1]);

    if (!inputFile.is_open()) {
        cerr << "Couldn't open the file " << argv[1] << endl;
    }

    //Test file has the program and the expected distance.
    vector<pair<string, int>> programs;
    string line;
    while (getline(inputFile, line)) {
        istringstream input(line);
        pair<string, int> program;

        if (input >> program.first) {
            if (input >> program.second) {
                programs.push_back(program);
            } else {
                //If there is no expected distance then we are processing real input. Mark that with a sentinel value.
                program.second = -1;
                programs.push_back(program);
            }

        }

    }

    inputFile.close();

    for (pair<string, int> program : programs) {
        int distance = getDistance(program.first);
        cout << "Program: " << program.first << " | expected distance: " << program.second << " | Computed distance: "
        << distance <<endl;
    }

}


//Calculates the distance the robot will travel with the given program.
int getDistance(const std::string& program) {
    //First convert the program to numbers to make comparing positions easy
    int convertedProgram[program.size()];
    for (size_t i = 0; i < program.size(); i++) {
        const char currentInstruction = program.at(i);
        int convertedInstruction = -1;
        switch (currentInstruction) {
            case 'r':
                convertedInstruction = 0;
                break;
            case 'o':
                convertedInstruction = 1;
                break;
            case 'y':
                convertedInstruction = 2;
                break;
            case 'g':
                convertedInstruction = 3;
                break;
            case 'b':
                convertedInstruction = 4;
                break;
            case 'v':
                convertedInstruction = 5;
                break;
            default:
                std::cerr << "Impossible instruction encountered '" << currentInstruction << "' at position " << i << std::endl;
        }
        convertedProgram[i] = convertedInstruction;
    }

    int totalDistance = 0;
    int currentPosition = 0;

    for (const int instruction : convertedProgram) {
        if (instruction == currentPosition) {
            totalDistance += 6;
        } else if (instruction < currentPosition) {
            //Then we wrap around
            totalDistance += (5 - currentPosition) + instruction + 1;
        } else {
            totalDistance += instruction - currentPosition;
        }
        currentPosition = instruction;
    }
    return totalDistance;
}