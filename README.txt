====================================================
       STUDENT MANAGEMENT SYSTEM
====================================================

PROJECT DESCRIPTION
-------------------
A menu-driven C++ application for managing student records using a linked list data structure.
Supports adding, deleting, searching, updating, and sorting students.

FEATURES
--------
1. Add Student - Add new student to the system (stack-based - O(1) insertion)
2. Delete Student - Remove student by ID
3. Search by ID - Find specific student by ID
4. Search by Name - Find student by exact name match
5. Update Student - Modify name, age, or GPA
6. Display All - View all students in the system
7. Advanced Sort - Sort by Name, GPA, Age, or ID (ascending/descending)
8. Exit - Save and close the application
9. CSV Persistence - Automatic save/load from students.csv file

HOW TO USE
----------
1. Run the program
2. Select an option (1-8) from the menu
3. Follow the prompts
4. Enter valid data:
   - Student ID: Positive integer (must be unique)
   - Name: Letters, spaces, and hyphens only
   - Age: 1-99
   - GPA: 0.0-4.0
5. Students can have up to 5 grades added individually
6. Select option 8 to exit

PROJECT STRUCTURE
----------------- with CSV persistence
StudentManager.h      - Linked list manager (add, delete, search, sort, display, CSV I/O)
student.h             - Student class with data and display methods
MenuFunctions.h       - Menu operations and user interface helpers
InputHandler.h        - Input collection with validation
InputValidator.h      - Input validation rules
students.csv          - Persistent storage file (auto-created)
Apex.cbp              - Code::Blocks project file
README.txt            - Code::Blocks project file
README.txt           - This file

KEY IMPLEMENTATION DETAILS
--------------------------
- Data Structure: Singly Linked List
- Student Addition: Stack-style (front insertion) - O(1) time
- Sorting: Generic bubble sort with node relinking - O(n²) worst case
  * Supports 4 sort fields: Name, GPA, Age, ID
  * Configurable ascending/descending order
- Search: Linear search - O(n) time
- Memory Management: Dynamic allocation with RAII destructor cleanup
- Input Validation: Advanced validation for names, GP
- File Persistence: CSV format (id,name,age,gpa)
  * Loaded automatically at startup
  * Saved after add/delete/update operations
  * Saved on program exit
  * Invalid lines are skipped silently

NOTES
-----
- Students are added to the BEGINNING of the list (newest first - LIFO)
- Sorting rearranges the linked list permanently
- All input is validated before processing (format, range, type)
- IDs must be unique; duplicate IDs are rejected
- Names must contain only letters, spaces, and hyphens (no numbers/symbols)
- GPA clamped to [0.0, 4.0] range
- Age validated to [1, 99] range
- Data persists between sessions via students.csv file
- If CSV file is missing or corrupted, program starts with empty list

TROUBLESHOOTING
---------------
Q: 
TRO"Input must be numeric" error?
A: Enter digits only (no decimals for ID/age). Use decimal format only for GPA.

Q: "Name can only contain letters, spaces, and hyphens" error?
A: Remove numbers, special characters (@#$), or leading/trailing spaces.

Q: "GPA must be between 0.0 and 4.0" error?

Q: Students not loading from file?
A: Ensure students.csv exists in the same directory as the executable.
   Check CSV format: id,name,age,gpa (one student per line, no headers).

Q: Data not saving?
A: Verify write permissions in the program directory. Data is saved automatically
   after modifications and on exit (option 8).
Q: "Age must be between 1 and 99" error?
A: Age should be a positive integer between 1 and 99.

Q: "ID already exists" error?
A: Choose a different ID; each student must have a unique identifier.

Q: Student not found?
A: Verify the ID/name matches exactly (searches are case-sensitive for names).
Q: Student not found?
A: Verify the ID/name matches exactly (case-sensitive for names)

====================================================
