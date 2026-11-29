====================================================
       STUDENT MANAGEMENT SYSTEM
====================================================

PROJECT DESCRIPTION
-------------------
A comprehensive menu-driven C++ application for managing student records using 
a linked list data structure with advanced features including filtering, sorting, 
CSV persistence, and random data generation.

FEATURES
--------
1. Add Student - Add new student with ID, name, age, GPA, email, and department
2. Delete Student - Remove student by ID
3. Search by ID - Find specific student by unique ID
4. Search by Name - Find students by partial name match (case-insensitive)
5. Update Student - Modify name, age, GPA, email, or department
6. Display All - View all students in the system
7. Advanced Sort - Sort by Name, GPA, Age, or ID (ascending/descending)
8. Filter Students - Filter by GPA range, age range, or individual min/max values
9. Generate Random Students - Create test data with random valid students
10. Exit - Save and close the application

CORE FUNCTIONALITY
------------------
- **Data Persistence**: Automatic save/load from students.csv
- **Flexible Search**: Search by exact ID or partial name (case-insensitive)
- **Advanced Filtering**: Filter by GPA (min/max/range) or Age (min/max/range)
- **Multiple Sort Options**: Sort by Name, GPA, Age, or ID with direction control
- **Optional Fields**: Email and department are optional
- **Random Data Generation**: Quickly populate system with test data

HOW TO USE
----------
1. Run the program (data auto-loads from students.csv if available)
2. Select an option (1-10) from the menu
3. Follow the prompts for your chosen action
4. Enter valid data when prompted:
   - Student ID: Numeric only, max 20 digits, must be unique
   - Name: Letters, spaces, and hyphens only (max 100 chars)
   - Age: 1-99
   - GPA: 0.0-4.0
   - Email (optional): Valid email format with @ and . (max 100 chars)
   - Department (optional): Any text (max 100 chars)
5. Data saves automatically after add/delete/update operations
6. Select option 10 to exit and save

INPUT VALIDATION RULES
----------------------
✓ Student ID: Numeric, unique (checked only during add), max 20 digits, cannot be empty
✓ Name: Letters/spaces/hyphens only, no leading/trailing spaces or hyphens,
        no consecutive spaces, max 100 characters
✓ Age: Integer between 1-30
✓ GPA: Decimal between 0.0-4.0
✓ Email: Must contain @ and . in valid positions, alphanumeric + @.-_
         Max 100 characters, optional (can be empty)
✓ Department: Letters/spaces/hyphens only (same rules as Name), optional

PROJECT STRUCTURE
-----------------
main.cpp              - Program entry point and main loop
StudentManager.h      - Linked list manager (add, delete, search, sort, filter, CSV I/O)
student.h             - Student class with data members and display methods
MenuFunctions.h       - Menu operations and user interface helpers
InputHandler.h        - Input collection with integrated validation
InputValidator.h      - Input validation rules (header-only implementation)
RandomStudentGenerator.h - Random student data generation utility
students.csv          - Persistent storage file (auto-created)
README.txt            - This documentation file
Student_Management_System_Documentation.html - Detailed HTML documentation

KEY IMPLEMENTATION DETAILS
--------------------------
- **Data Structure**: Singly Linked List with static head pointer
- **Student Addition**: Stack-style (front insertion) - O(1) time complexity
  * Duplicate ID check happens in addNewStudent() function in MenuFunctions.h
  * Uses StudentManager::searchById() to verify uniqueness before adding
- **Sorting**: Generic bubble sort with node relinking - O(n²) worst case
  * Supports 4 sort fields: Name (alphabetical), GPA, Age, ID
  * Configurable ascending/descending order (sortByGPA properly respects parameter)
  * Permanent list rearrangement
- **Search Operations**:
  * By ID: Linear search - O(n) time, exact match, returns Student pointer
  * By Name: Linear search - O(n) time, partial match, case-insensitive
- **Filtering**: Linear scan with predicate matching - O(n) time
  * GPA filters: minimum, maximum, or range
  * Age filters: minimum, maximum, or range
- **Memory Management**: 
  * Dynamic allocation with proper destructor cleanup
  * Static head pointer shared across instances
  * All instances share the same linked list
- **Input Validation**: 
  * Multi-layer validation (format, range, type)
  * ID uniqueness checked only when adding new students
  * Separate validator and handler classes (header-only implementation)
  * Forward declaration pattern to avoid circular dependencies
  * Empty string checks prevent crashes (e.g., isValidName validates before accessing characters)
- **File Persistence**: CSV format (id,name,age,gpa,email,department)
  * Loaded automatically at program startup
  * Saved after add/delete/update operations (without trailing spaces)
  * Saved on program exit (option 10)
  * Invalid/corrupted lines are skipped with error messages
  * Missing fields default to empty strings or zero
- **Random Generation**: Creates students with realistic random data
  * Uses RandomStudentGenerator.h utility
  * Generates unique random IDs (1000-99999 range)
  * Creates realistic names, ages, GPAs, and optional fields
  * Configurable batch generation

SEARCH & FILTER EXAMPLES
------------------------
Search by Name (Partial):
- Input: "john" → Finds "John", "Johnny", "Johnson", etc.
- Case-insensitive matching
- Displays all matching results

Filter by GPA Range:
- Min GPA: 3.0, Max GPA: 4.0 → Shows students with GPA 3.0-4.0
- Single bound filters also available (min only or max only)

Filter by Age Range:
- Min Age: 18, Max Age: 25 → Shows students aged 18-25

SORTING OPTIONS
---------------
1. Sort by Name (A-Z or Z-A)
2. Sort by GPA (Highest first or Lowest first)
3. Sort by Age (Youngest first or Oldest first)
4. Sort by ID (Ascending or Descending)

CSV FILE FORMAT
---------------
id,name,age,gpa,email,department

Example:
12345,John Doe,20,3.75,john@email.com,Computer Science
67890,Jane Smith,22,3.90,jane@email.com,Engineering

Notes:
- First line is NOT a header (pure data)
- Empty emails/departments are stored as empty fields
- Fields are comma-separated without spaces

TROUBLESHOOTING
---------------
Q: "Input must be numeric" error?
A: Enter digits only for ID and age. Use decimal format (e.g., 3.5) for GPA.

Q: "Name can only contain letters, spaces, and hyphens" error?
A: Remove numbers, special characters (@#$%^&*), or fix leading/trailing spaces.

Q: "GPA must be between 0.0 and 4.0" error?
A: Enter a valid GPA value. Examples: 3.75, 4.0, 2.5

Q: "Age must be between 1 and 99" error?
A: Enter a valid age as a whole number between 1 and 99.

Q: "This ID is reserved and cannot be used" error?
A: The ID already exists in the system. Each student must have a unique ID.
   This check only happens when adding a new student, not during ID input for search/delete.

Q: "Email must contain '@' at valid position" error?
A: Enter a valid email format (e.g., user@domain.com) or leave empty to skip.

Q: Students not loading from file?
A: Ensure students.csv exists in the same directory as the executable.
   Check that the CSV format matches the specification above.
   Verify read permissions for the file.

Q: Data not saving?
A: Verify write permissions in the program directory. 
   Data saves automatically after add/delete/update and on exit (option 10).
   Use option 10 (not Ctrl+C) to ensure data is saved properly.

Q: Search by name returns no results?
A: The search is case-insensitive and matches partial names.
   Try searching with a shorter substring (e.g., "john" instead of "johnson").

Q: Filter shows no students?
A: Verify your filter range is valid and that students exist in that range.
   Check that min value is less than max value for range filters.

Q: Random generation creates duplicate IDs?
A: This is extremely rare with the random ID generation algorithm.
   If it occurs, the duplicate will be rejected automatically.

Q: Program crashes on exit?
A: Make sure to use option 10 to exit properly, not Ctrl+C or force quit.
   This ensures proper cleanup and data saving.

TECHNICAL NOTES
---------------
- Students are added to the BEGINNING of the list (LIFO - Last In First Out)
- Sorting permanently rearranges the linked list structure
- Static head pointer ensures all operations work on the same shared list
- Memory is properly cleaned up when the program exits normally
- CSV loading skips invalid lines but reports errors to console
- All string inputs are trimmed and validated before processing
- Empty string checks prevent crashes in validation functions
- Numeric inputs are converted with error checking
- Email and department fields support empty values (optional)
- ID uniqueness is only checked during "Add New Student" operation
- searchById() returns nullptr if student not found, otherwise returns Student pointer
- All headers use include guards to prevent multiple inclusion
- Header-only implementation (no .cpp files except main.cpp)

COMPILATION
-----------
This is a header-only project (except main.cpp). No separate .cpp compilation needed.

Requirements: C++11 or later

Compile with:
g++ -std=c++11 main.cpp -o StudentManagementSystem

Or using MinGW on Windows:
g++ -fdiagnostics-color=always -g main.cpp -o main.exe

All implementation is in header files (.h) for simplicity.

====================================================
           Created for Academic Purposes
====================================================



BUILD AND RUN
-------------
Build with the included Makefile (any C++17 compiler):

    make
    ./student-management

Or compile directly:

    g++ -std=c++17 -Wall -Wextra -o student-management main.cpp

The program reads and writes students.csv in the working directory. That file is
not in the repository because it holds real student records; students.sample.csv
shows the expected columns: id,name,age,gpa,email,department.
