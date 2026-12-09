
#include <iostream>
using namespace std;

struct node {
    int id;
    string name;
    string department;
    int year;
    float gpa;

    node* next;
    node* prev;
};

node* first = NULL;
node* last = NULL;

// Check duplicate ID
bool duplicate(int id) {
    node* temp = first;

    while (temp != NULL) {
        if (temp->id == id)
            return true;

        temp = temp->next;
    }
    return false;
}

// Input student
void inputStudent(node* n) {
    cout << "Enter ID: ";
    cin >> n->id;

    cin.ignore();

    cout << "Enter Name: ";
    getline(cin, n->name);

    cout << "Enter Department: ";
    getline(cin, n->department);

    cout << "Enter Year: ";
    cin >> n->year;

    cout << "Enter GPA: ";
    cin >> n->gpa;
}

// 1. Insertion at beginning
void insertBeginning() {
    node* n = new node;
    inputStudent(n);

    if (duplicate(n->id)) {
        cout << "Duplicate ID!\n";
        delete n;
        return;
    }

    n->prev = NULL;
    n->next = first;

    if (first == NULL)
        last = n;
    else
        first->prev = n;

    first = n;

    cout << "Student added!\n";
}

// 2. Insertion at end
void insertEnd() {
    node* n = new node;
    inputStudent(n);

    if (duplicate(n->id)) {
        cout << "Duplicate ID!\n";
        delete n;
        return;
    }

    n->next = NULL;
    n->prev = last;

    if (last == NULL)
        first = n;
    else
        last->next = n;

    last = n;

    cout << "Student added!\n";
}

// 3. Insertion at position
void insertMiddle() {
    int pos;

    cout << "Enter position: ";
    cin >> pos;

    if (pos <= 1) {
        insertBeginning();
        return;
    }

    node* temp = first;

    for (int i = 1; i < pos - 1 && temp != NULL; i++)
        temp = temp->next;

    if (temp == NULL) {
        cout << "Invalid position!\n";
        return;
    }

    node* n = new node;
    inputStudent(n);

    if (duplicate(n->id)) {
        cout << "Duplicate ID!\n";
        delete n;
        return;
    }

    n->next = temp->next;
    n->prev = temp;

    if (temp->next != NULL)
        temp->next->prev = n;
    else
        last = n;

    temp->next = n;

    cout << "Student inserted!\n";
}

// 4. Display forward
void displayForward() {
    node* temp = first;

    while (temp != NULL) {
        cout << temp->id << " "
             << temp->name << " "
             << temp->department << " "
             << temp->year << " "
             << temp->gpa << endl;

        temp = temp->next;
    }
}

// 5. Display backward
void displayBackward() {
    node* temp = last;

    while (temp != NULL) {
        cout << temp->id << " "
             << temp->name << " "
             << temp->department << " "
             << temp->year << " "
             << temp->gpa << endl;

        temp = temp->prev;
    }
}

// 6. Search by ID
void searchStudent() {
    int id;

    cout << "Enter ID: ";
    cin >> id;

    node* temp = first;

    while (temp != NULL) {
        if (temp->id == id) {
            cout << "Student found!\n";
            cout << "Name: " << temp->name << endl;
            cout << "Department: " << temp->department << endl;
            cout << "Year: " << temp->year << endl;
            cout << "GPA: " << temp->gpa << endl;
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// 7. Update student
void updateStudent() {
    int id;

    cout << "Enter ID: ";
    cin >> id;

    node* temp = first;

    while (temp != NULL) {
        if (temp->id == id) {
            cin.ignore();

            cout << "Enter new name: ";
            getline(cin, temp->name);

            cout << "Enter new department: ";
            getline(cin, temp->department);

            cout << "Enter new year: ";
            cin >> temp->year;

            cout << "Enter new GPA: ";
            cin >> temp->gpa;

            cout << "Student updated!\n";
            return;
        }

        temp = temp->next;
    }

    cout << "Student not found!\n";
}

// 8. Delete student
void deleteStudent() {
    int id;

    cout << "Enter ID: ";
    cin >> id;

    node* temp = first;

    while (temp != NULL && temp->id != id)
        temp = temp->next;

    if (temp == NULL) {
        cout << "Student not found!\n";
        return;
    }

    if (temp == first)
        first = temp->next;
    else
        temp->prev->next = temp->next;

    if (temp == last)
        last = temp->prev;
    else
        temp->next->prev = temp->prev;

    delete temp;

    cout << "Student deleted!\n";
}

// 9. Count students
void countStudents() {
    int count = 0;
    node* temp = first;

    while (temp != NULL) {
        count++;
        temp = temp->next;
    }

    cout << "Total students: " << count << endl;
}

// Main function
int main() {
    int choice;

    do {
        cout << "\n===== STUDENT MANAGEMENT =====\n";
        cout << "1. Insert Beginning\n";
        cout << "2. Insert End\n";
        cout << "3. Insert Position\n";
        cout << "4. Display Forward\n";
        cout << "5. Display Backward\n";
        cout << "6. Search Student\n";
        cout << "7. Update Student\n";
        cout << "8. Delete Student\n";
        cout << "9. Count Students\n";
        cout << "0. Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            insertBeginning();
            break;

        case 2:
            insertEnd();
            break;

        case 3:
            insertMiddle();
            break;

        case 4:
            displayForward();
            break;

        case 5:
            displayBackward();
            break;

        case 6:
            searchStudent();
            break;

        case 7:
            updateStudent();
            break;

        case 8:
            deleteStudent();
            break;

        case 9:
            countStudents();
            break;

        case 0:
            cout << "Program ended!\n";
            break;

        default:
            cout << "Invalid choice!\n";
        }

    } while (choice != 0);

    // Free memory
    while (first != NULL) {
        node* temp = first;
        first = first->next;
        delete temp;
    }

    last = NULL;

    return 0;
}
