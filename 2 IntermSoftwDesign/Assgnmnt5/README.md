# Dataset Container

## Purpose
to build a container class that reads given .csv dataset file line by line into a private dynamic array of 
strings, starts with a fixed capacity, grows dynamically when full, reports the total line count, retrieves a specific 
1-based dataset line number (not a 0-based array index), and searches all stored lines for a search string

## UMPIRE Technical Interview Strategy: step-by-step way to:
- Understand the assignment problem
- Match the problem to a possible solution
- Plan the solution with visualization and pseudocode
- Implement the code
- Review the code with predefined tests
- Evaluate the performance of your solution 

## 1 Understand
- No std::vector:. Assignment requires a dynamic array declared in the private section of the container class
- 1-based line numbers vs. 0-based indices: When a user asks for "line 1" of a file, that corresponds to array index 0
Handling this conversion cleanly in one place avoids off-by-one confusion
- Strict I/O separation: No cin, cout, or getline (for keyboard input) inside the class. 
File reading via ifstream and getline(fileStream, line) is part of the class's file-loading responsibility, 
while any screen output (cout) or keyboard input happens in main()
- No row column-parsing required: Each row/line of the CSV is stored as a single string in one 
element of the dynamic array

## 2 Match
Container Class (DatasetLines):
1) private
    string* lines (dynamic array of file lines)
    int lineCount (number of lines currently stored)
    int capacity (current allocated size of lines)

2) single-task functions
    - constructor, distructor, including copy constructor and assignment operator
    - void growthCapacity() helper
    - bool loadFromFile(const string& fileName) - to open file with ifstrean and read each line into dynamic array
    - int getLineByNumber(int lineNum) const - to convert 1-based to index lineNumer, to validate bounds. 
   returns matching line or empty string if out of range
    - string* searchLines(const string& query, int& matchCount) const - to find lines and return dynamically allocated 
   array of matching lines
    - 

## 3 Plan
Class: DatasetLines
Purpose: Stores lines from a dataset file in a dynamically growing string array

1. DatasetLines(int initialCapacity = 4)
   - initialCapacity >= 1; set capacity = initialCapacity, lineCount = 0
   - allocate lines = new string[capacity]

2. DatasetLines(const DatasetLines& other) & operator= and ~DatasetLines()
   - deep-copy and release dynamic array `lines` safely

3. void growCapacity()
   - allocate larger string array - double capacity (min 1)
   - copy existing lineCount strings, delete[] old array, update pointer & capacity

4. bool loadFromFile(const string& fileName)
   - open fileName with ifstream; if not open, return false
   - loop using getline(inFile, currentLine):
          - if lineCount == capacity, call growCapacity()
          - store currentLine at lines[lineCount] and increment lineCount
   - close file and return true

5. int getLineCount() const
   - return lineCount

6. string getLineByNumber(int lineNumber) const
   - convert 1-based lineNumber to index = lineNumber - 1
   - if index < 0 or index >= lineCount, return ""
   - return lines[index]

7. string* searchLines(const string& query, int& matchCount) const
   - initialize matchCount = 0; if query.empty() or lineCount == 0, return nullptr
   - pass 1: count lines where lines[i].find(query) != string::npos
   - if matchCount == 0, return nullptr
   - allocate results = new string[matchCount]; copy matching lines into results
   - return results


## 5 Review - test and verification
Tests to write for:
- dynamic array growth. verify that getLineCount() accurately shows all lines in a given file
- 1-based line number indexing and out-of-bound checks - verify that line 1 returns first line of the file, 
and returns exact strings and invalid line number returns empty string without out-of-bounds memory access
- substring and zero match handling: test if searchLines() returns expected outputs for positive, 
negative tests and when there is an invalid number of lines
- missing file: test if missing file resuts in false with lineCount==0 without crashing, and copied/assigned objects
keep independent dynamic arrays so distructor will not double-free memory
- test every pre- and post- condition in the header file

## 6 Evaluate
 - requirements matching:
    Container uses a private dynamic string* array rather than std::vector, 
    reads lines via ifstream and getline, grows dynamically from a small initial capacity, 
    reports total line count, supports 1-based line lookup, returns search results to main(), 
    and separates files into .h, .cpp implementation, and main.cpp client
 - accuracy:
   because each row of my .csv is stored as a single string without column splitting, 
   semicolon-delimited rows like "Massachusetts;2021;Enrollment Rate For Public Grade K-12;90.69;21;" 
   are preserved intact, but string::find matches substrings anywhere in a line (including state names, years, or notes)


















