#include <iostream>
#include <string>

#include "DatasetContainer.h"

using namespace std;

int main() {
    // Object 1: State Comparisons - Education dataset (start small at capacity 2 to force growth)
    DatasetContainer dataset(2);
    string eduFile = "state-comparisons-education.csv";

    if (dataset.loadFromFile(eduFile)) {
        cout << "Loaded dataset from file " << eduFile << "with total lines: " << dataset.getLineCount() << endl;
        cout << "Line 1 (header): " << dataset.getLineByNumber(1) << endl;
        cout << "Line 2 (first record): " << dataset.getLineByNumber(2) << endl;

        string stateQuery = "North Carolina";
        int stateMatches = 0;
        string* foundStates = dataset.searchLines(stateQuery, stateMatches);
        cout << "Matches for '" << stateQuery << "' (" << stateMatches << "):" << endl;
        for (int i = 0; i < stateMatches; i++) {
            cout << "  " << foundStates[i] << endl;
        }
        delete[] foundStates;
        foundStates = nullptr;
    } else {
        cout << "Error loading dataset from file " << eduFile << endl;
    }

    cout << "----------------------------------------" << endl;

    // Object 2: Second dataset of different size (e.g., weblog_small.txt)
    DatasetContainer logData(2);
    string logFile = "weblog_small.txt";

    if (logData.loadFromFile(logFile)) {
        cout << "Loaded '" << logFile << "' -> Total lines: " << logData.getLineCount() << endl;
        cout << "Line 1: " << logData.getLineByNumber(1) << endl;

        string logQuery = "GET";
        int logMatches = 0;
        string* foundLogs = logData.searchLines(logQuery, logMatches);
        cout << "Matches for '" << logQuery << "' (" << logMatches << "):" << endl;
        for (int i = 0; i < logMatches; i++) {
            cout << "  " << foundLogs[i] << endl;
        }
        delete[] foundLogs;
        foundLogs = nullptr;
    } else {
        cout << "Could not open '" << logFile << "'." << endl;
    }

    cout << "----------------------------------------" << endl;

    // Nonexistent file handling
    DatasetContainer missingFileDataset(2);
    bool opened = missingFileDataset.loadFromFile("missing.csv");
    cout << "=== Test 3: Missing File ===" << endl;
    cout << "loadFromFile(\"does_not_exist.csv\") returned: "
         << (opened ? "true" : "false")
         << ", line count: " << missingFileDataset.getLineCount() << endl;

    return 0;
}