#include<iostream>
#include<string>
#include<cstdlib>
using namespace std;

#define SIZE 10

class Node {
public:
    int rollno;
    string name;
    Node* next;

    Node(int r, string n) {
        rollno = r;
        name = n;
        next = NULL;
    }
};

class HashTable {
private:
    Node* table[SIZE];

    int hashFunction(int rollno) {
        return rollno % SIZE;
    }

public:
    HashTable() {
        for(int i = 0; i < SIZE; i++) {
            table[i] = NULL;
        }
    }

    void insert(int rollno, string name) {
        int index = hashFunction(rollno);

        Node* temp = table[index];

        while(temp != NULL) {
            if(temp->rollno == rollno) {
                cout << "Roll No " << rollno
                     << " Already Exist. Not Added." << endl;
                return;
            }

            temp = temp->next;
        }

        if(table[index] != NULL) {
            cout << "Collision At Slot " << index
                 << " adding to the chain." << endl;
        }

        Node* newNode = new Node(rollno, name);

        newNode->next = table[index];
        table[index] = newNode;

        cout << name << " Added at slot " << index << "." << endl;
    }

    void search(int rollno) {
        int index = hashFunction(rollno);

        Node* temp = table[index];

        while(temp != NULL) {
            if(temp->rollno == rollno) {
                cout << "Found: " << temp->name << endl;
                return;
            }

            temp = temp->next;
        }

        cout << "Student Not Found." << endl;
    }

    void display() {
        for(int i = 0; i < SIZE; i++) {
            cout << i << ": ";

            Node* temp = table[i];

            while(temp != NULL) {
                cout << "[" << temp->rollno << ","
                     << temp->name << "]->";

                temp = temp->next;
            }

            cout << "NULL" << endl;
        }
    }

    ~HashTable() {
        for(int i = 0; i < SIZE; i++) {
            while(table[i] != NULL) {
                Node* temp = table[i];
                table[i] = temp->next;
                delete temp;
            }
        }
    }
};

int readNumber(string message) {
    int number;

    while(true) {
        cout << message;

        if(cin >> number && number > 0) {
            return number;
        }

        if(cin.eof()) {
            exit(0);
        }

        cout << "Please enter a positive number." << endl;

        cin.clear();
        cin.ignore(1000, '\n');
    }
}

int main() {
    HashTable h;

    int count = readNumber("How Many Students? ");

    for(int i = 0; i < count; i++) {
        int rollno = readNumber("\nEnter Roll Number: ");

        string name;

        cout << "Enter Name: ";
        getline(cin >> ws, name);

        h.insert(rollno, name);
    }

    cout << "\nHash Table Display:\n";

    h.display();

    int rollNumber = readNumber("\nEnter Roll Number To Search: ");

    h.search(rollNumber);

    return 0;
}

