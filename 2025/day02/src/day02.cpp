#include <complex>
#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <vector>
#include <cstdlib>

struct Range {
    unsigned long start;
    unsigned long end;
};

struct Answer {
    unsigned long start;
    unsigned long end;
    unsigned long id;
};

unsigned int numberofDigits(unsigned long number) {
    double orderAsDouble = std::log10( static_cast<double>(number));
    int orderAsInt = static_cast<int>(orderAsDouble);
    return orderAsInt + 1;
}

void findInvalidIds(const unsigned long start, const unsigned long end, std::vector<Answer>& output) {
    unsigned long cursor = start;

    while (cursor < end) {
        int numberOfDigits = numberofDigits(cursor);
        bool haveEvenDigits = numberOfDigits % 2 == 0;
        int halfNumberOfDigits =  std::div(numberOfDigits, 2).quot;
        unsigned long factor = 1;
        for (int i = 0; i < halfNumberOfDigits; ++i) {
            factor *= 10;
        }
        if (!haveEvenDigits) factor *= 10;
        unsigned long remainder = cursor  % factor;
        unsigned long topDigits = (cursor - remainder) / factor;
        unsigned long nextLevel = (topDigits + 1 ) * factor;
        unsigned long possibleInvalidID = topDigits * factor + topDigits;

        if (possibleInvalidID >= start && possibleInvalidID <= end && haveEvenDigits) {
            Answer answer = {start, end, possibleInvalidID};
            output.push_back(answer);
        }
        cursor = nextLevel;
    }
}

int main(int argc, char* argv[]) {
    using namespace std;

    // The program must get an input file as an argument.
    if (argc < 2 ) {
        cerr << "Usage: " << argv[0] << " input_file_path" << std::endl;
        return 1;
    }

    ifstream inputFile(argv[1]);

    if (!inputFile.is_open()) {
        cerr << "Failed to open file " << argv[1] << endl;
        return 1;
    }

    // Read the input file contents to a vector
    string input;
    vector<Range> ranges;
    while (getline(inputFile, input, ',')) {
        unsigned int dash_pos = input.find('-');
        unsigned long start = stol(input.substr(0, dash_pos));
        unsigned long end = stol(input.substr(dash_pos+1));
        ranges.push_back({start, end});
    }

    //Read the data
    vector <Answer> invalid_ids;
    unsigned int countOfRangeIncreases = 0;
    unsigned int maxDigits = 0;
    unsigned int minDigits = numberofDigits(ranges[0].start);

    for (Range range : ranges) {
        unsigned int startDigits = numberofDigits(range.start);
        unsigned int endDigits = numberofDigits(range.end);

        maxDigits = max(maxDigits, endDigits);
        minDigits = min(minDigits, startDigits);
        if (endDigits - startDigits > 0) {
            countOfRangeIncreases++;
        }

        findInvalidIds(range.start, range.end, invalid_ids);
    }

    unsigned long sumOfInvalidIds = 0;

    for (Answer answer : invalid_ids) {
        sumOfInvalidIds += answer.id;
    }

    cout << "Number of times the range jumped one or more digits: "
              <<countOfRangeIncreases << std::endl;
    cout << "Max digits: " << maxDigits << endl;
    cout << "Min digits: " << minDigits << endl;
    for (Answer answer : invalid_ids) {
        cout << "Start: " << answer.start << " - End: " << answer.end << " - Invalid ID: " << answer.id << endl;
    }
    cout << "Sum of invalid IDs: " << sumOfInvalidIds << endl;
}