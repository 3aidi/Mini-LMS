====================================================
       STUDENT MANAGEMENT SYSTEM
====================================================

PROJECT DESCRIPTION
-------------------
A menu-driven C++ application for managing student records using a linked list data structure.
Supports adding, deleting, searching, updating, and sorting students.

FEATURES
--------
1. Add Student - Add new student to the system (stack-based - O(1))
2. Delete Student - Remove student by ID
3. Search by ID - Find specific student
4. Search by Name - Find student by name
5. Update Student - Modify name, age, or GPA
6. Display All - View all students in the system
7. Sort by Name - Alphabetical sorting (A-Z)
8. Sort by GPA - Sort by highest GPA first
9. Exit - Close the application

HOW TO COMPILE
--------------
Windows (MinGW):
  g++ -o Apex main.cpp

Or use Code::Blocks:
  - Open Apex.cbp
  - Click Build → Compile & Run

HOW TO USE
----------
1. Run the program
2. Select an option (1-9) from the menu
3. Follow the prompts
4. Enter valid data:
   - Student ID: Positive integer (no duplicates)
   - Name: Any non-empty string
   - Age: 1-99
   - GPA: 0.0-4.0
5. Select option 9 to exit

PROJECT STRUCTURE
-----------------
main.cpp              - Main program loop
StudentManager.h      - Linked list manager (add, delete, search, sort, display)
Student.h            - Student class with data and display methods
MenuFunctions.h      - Menu operations and user interface helpers
InputHandler.h       - Input collection with validation
InputValidator.h     - Input validation rules
Apex.cbp             - Code::Blocks project file
README.txt           - This file

KEY IMPLEMENTATION DETAILS
--------------------------
- Data Structure: Singly Linked List
- Student Addition: Stack-style (front insertion) - O(1) time
- Sorting: Bubble sort with node relinking (no data swap)
- Search: Linear search - O(n) time
- Memory Management: Dynamic allocation with destructor cleanup

NOTES
-----
- Students are added to the BEGINNING of the list (newest first)
- Sorting is non-destructive (original order not permanently changed)
- All input is validated before processing
- IDs must be unique (no duplicates allowed)
- Program uses stack-based LIFO ordering for efficient insertion

REQUIREMENTS
------------
- C++ 11 or later
- MinGW or GCC compiler (Windows)
- Code::Blocks (optional, for IDE)

TROUBLESHOOTING
---------------
Q: Compiler not found?
A: Install MinGW or use Code::Blocks with built-in compiler

Q: Input validation errors?
A: Check your input matches the required format:
   - IDs and ages: numbers only
   - Names: non-empty text
   - GPA: decimal between 0.0 and 4.0

Q: Student not found?
A: Verify the ID/name matches exactly (case-sensitive for names)

====================================================
