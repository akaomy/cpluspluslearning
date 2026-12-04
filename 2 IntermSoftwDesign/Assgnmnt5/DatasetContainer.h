#ifndef DATASETCONTAINER_H
#define DATASETCONTAINER_H

#include <string>

class DatasetContainer {
private:
    std::string* lines;
    int lineCount;
    int capacity;

    void growCapacity();

public:
    // Precondition: initialCapacity is an integer (vals < 1 default to 1)
    // Postconditions: creates empty DatasetContainer object with capacity >= 1 and lineCount == 0
    DatasetContainer(int initialCapacity = 4);

    // Precondition: other as a valid DatasetContainer object
    // Postcondition: inits a deep copy of other's dynamic array and counts
    DatasetContainer(const DatasetContainer& other);

    // Precondition: other as a valid DatasetLines object
    // Postcondition: replaces current contents with a deep copy of other and returns *this
    DatasetContainer& operator=(const DatasetContainer& other);

    // Precondition: object exists
    // Postcondition: frees up dynamically allocated lines array
    ~DatasetContainer();

    // Precondition: fileName is a path/name to a readable .csv in the expected folder
    // Postcondition: reads all lines into the dynamic array (growing capacity as needed) and
    //                returns true if opened successfully, or false if the file cannot be opened
    bool loadFromFile(const std::string& fileName);

    // Precondition: none
    // Postcondition: returns the total number of lines stored in the dynamic array
    int getLineCount() const;

    // Precondition: lineNumber is a 1-based line number from the file
    // Postcondition: returns the line at (lineNumber - 1) if valid, or an empty string otherwise
    std::string getLineByNumber(int lineNumber) const;

    // Precondition: query is the substring to search for; matchCount is passed by reference
    // Postcondition: Sets matchCount to the number of lines containing query and returns dynamically
    // allocated string array of matches (caller must delete[] it), or nullptr if no matches exist
    std::string* searchLines(const std::string& query, int& matchCount) const;
};

#endif

