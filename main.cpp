#include <iostream>
using namespace std;

struct Student {
    int id;
    char name[50];
    int age;
    float gpa;
    Student *next;
};

bool readInt(int &x) {
    if (!(cin >> x)) {
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}

bool isValidName(const char name[]) {
    int i = 0;
    if (name[0] == '\0') return false;
    while (name[i] != '\0') {
        char c = name[i];
        if (!((c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z'))) {
            return false;
        }
        i++;
    }
    return true;
}

void addStudent(Student *&head) {
    Student *node = new Student;

    cout << "Enter ID: ";
    if (!readInt(node->id)) {
        cout << "Wrong input! ID must be a number.\n";
        delete node;
        return;
    }

    cout << "Enter name (letters only, no spaces): ";
    cin >> node->name;

    if (!isValidName(node->name)) {
        cout << "Wrong input! Name must contain letters only.\n";
        delete node;
        return;
    }

    cout << "Enter age: ";
    if (!readInt(node->age)) {
        cout << "Wrong input! Age must be a number.\n";
        delete node;
        return;
    }

    cout << "Enter GPA: ";
    if (!(cin >> node->gpa)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input! GPA must be a number.\n";
        delete node;
        return;
    }

    node->next = NULL;

    if (head == NULL) {
        head = node;
    } else {
        Student *temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = node;
    }
}

void displayStudents(Student *head) {
    if (head == NULL) {
        cout << "List is empty.\n";
        return;
    }
    Student *temp = head;
    while (temp != NULL) {
        cout << "ID: " << temp->id
             << "  Name: " << temp->name
             << "  Age: " << temp->age
             << "  GPA: " << temp->gpa << "\n";
        temp = temp->next;
    }
}

Student* searchStudent(Student *head, int id) {
    Student *temp = head;
    while (temp != NULL) {
        if (temp->id == id) {
            return temp;
        }
        temp = temp->next;
    }
    return NULL;
}

void updateStudent(Student *head, int id) {
    Student *s = searchStudent(head, id);
    if (s == NULL) {
        cout << "Student not found.\n";
        return;
    }

    cout << "Enter new name (letters only, no spaces): ";
    cin >> s->name;
    if (!isValidName(s->name)) {
        cout << "Wrong input! Name must contain letters only.\n";
        return;
    }

    cout << "Enter new age: ";
    if (!readInt(s->age)) {
        cout << "Wrong input! Age must be a number.\n";
        cin.clear();
        cin.ignore(1000, '\n');
        return;
    }

    cout << "Enter new GPA: ";
    if (!(cin >> s->gpa)) {
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Wrong input! GPA must be a number.\n";
        return;
    }
}

void deleteStudent(Student *&head, int id) {
    if (head == NULL) {
        cout << "List is empty.\n";
        return;
    }

    if (head->id == id) {
        Student *del = head;
        head = head->next;
        delete del;
        cout << "Student deleted.\n";
        return;
    }

    Student *prev = head;
    Student *curr = head->next;

    while (curr != NULL && curr->id != id) {
        prev = curr;
        curr = curr->next;
    }

    if (curr == NULL) {
        cout << "Student not found.\n";
    } else {
        prev->next = curr->next;
        delete curr;
        cout << "Student deleted.\n";
    }
}

void sortByGPA(Student *head) {
    if (head == NULL) return;

    bool swapped;
    do {
        swapped = false;
        Student *curr = head;
        while (curr->next != NULL) {
            if (curr->gpa < curr->next->gpa) {
                int tid = curr->id;
                curr->id = curr->next->id;
                curr->next->id = tid;

                char tname[50];
                for (int i = 0; i < 50; i++) {
                    tname[i] = curr->name[i];
                    curr->name[i] = curr->next->name[i];
                    curr->next->name[i] = tname[i];
                }

                int tage = curr->age;
                curr->age = curr->next->age;
                curr->next->age = tage;

                float tgpa = curr->gpa;
                curr->gpa = curr->next->gpa;
                curr->next->gpa = tgpa;

                swapped = true;
            }
            curr = curr->next;
        }
    } while (swapped);
}

void clearList(Student *&head) {
    while (head != NULL) {
        Student *temp = head;
        head = head->next;
        delete temp;
    }
}

int main() {
    Student *head = NULL;
    int choice;
    int id;

    do {
        cout << "\n1. Add student\n";
        cout << "2. Delete student\n";
        cout << "3. Search student by ID\n";
        cout << "4. Update student\n";
        cout << "5. Display all students\n";
        cout << "6. Sort by GPA (desc)\n";
        cout << "7. Exit\n";
        cout << "Enter choice: ";
        if (!readInt(choice)) {
            cout << "Wrong input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1:
            addStudent(head);
            break;
        case 2:
            cout << "Enter ID to delete: ";
            if (!readInt(id)) {
                cout << "Wrong input! ID must be a number.\n";
                break;
            }
            deleteStudent(head, id);
            break;
        case 3:
            cout << "Enter ID to search: ";
            if (!readInt(id)) {
                cout << "Wrong input! ID must be a number.\n";
                break;
            }
            {
                Student *s = searchStudent(head, id);
                if (s != NULL) {
                    cout << "ID: " << s->id
                         << "  Name: " << s->name
                         << "  Age: " << s->age
                         << "  GPA: " << s->gpa << "\n";
                } else {
                    cout << "Student not found.\n";
                }
            }
            break;
        case 4:
            cout << "Enter ID to update: ";
            if (!readInt(id)) {
                cout << "Wrong input! ID must be a number.\n";
                break;
            }
            updateStudent(head, id);
            break;
        case 5:
            displayStudents(head);
            break;
        case 6:
            sortByGPA(head);
            cout << "Sorted by GPA.\n";
            break;
        case 7:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice.\n";
        }
    } while (choice != 7);

    clearList(head);
    return 0;
}
