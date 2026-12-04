#include "DatasetContainer.h"
#include <fstream>

using namespace std;

void DatasetContainer::growCapacity() {
    int newCapacity = (capacity < 1) ? 1 : capacity * 2;
    string* newLines = new string[newCapacity];

    for (int i = 0; i < lineCount; i++) {
        newLines[i] = lines[i];
    }

    delete[] lines;
    lines = newLines;
    capacity = newCapacity;
}

DatasetContainer::DatasetContainer(int initialCapacity) {
    capacity = (initialCapacity < 1) ? 1 : initialCapacity;
    lineCount = 0;
    lines = new string[capacity];
}

DatasetContainer::DatasetContainer(const DatasetContainer &other) {
    capacity = other.capacity;
    lineCount = other.lineCount;
    lines = new string[capacity];

    for (int i = 0; i < lineCount; i++) {
        lines[i] = other.lines[i];
    }
}

DatasetContainer& DatasetContainer::operator=(const DatasetContainer &other) {
    if (this != &other) {
        delete[] lines;
        capacity = other.capacity;
        lineCount = other.lineCount;
        lines = new string[capacity];

        for (int i = 0; i < lineCount; i++) {
            lines[i] = other.lines[i];
        }
    }
    return *this;
}

bool DatasetContainer::loadFromFile(const std::string &fileName) {
    ifstream inFile(fileName.c_str());
    if (!inFile.is_open()) {
        return false;
    }

    string line;
    while (getline(inFile, line)) {
        if (lineCount == capacity) {
            growCapacity();
        }
        lines[lineCount] = line;
        lineCount++;
    }
    inFile.close();
    return true;
}

int DatasetContainer::getLineCount() const {
    return lineCount;
}

string DatasetContainer::getLineByNumber(int lineNumber) const {
    int index = lineNumber - 1;
    if (index < 0 || index >= lineCount) {
        return "";
    }
    return lines[index];
}

std::string *DatasetContainer::searchLines(const std::string &query, int &matchCount) const {
    matchCount = 0;
    if (query.length() == 0 || query.empty()) {
        return nullptr;
    }

    for (int i = 0; i < lineCount; i++) {
        if (lines[i].find(query) != string::npos) {
            matchCount++;
        }
    }

    if (matchCount == 0) {
        return nullptr;
    }

    string *result = new string[matchCount];
    int idx = 0;
    for (int i = 0; i < lineCount; i++) {
        if (lines[i].find(query) != string::npos) {
            result[idx] = lines[i];
            idx++;
        }
    }
    return result;
}




