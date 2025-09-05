#include <iostream>
using namespace std;

// Node structure for sparse matrix
struct Node {
    int row, col, value;
    Node* next;
    Node(int r, int c, int v) : row(r), col(c), value(v), next(nullptr) {}
};

// Sparse Matrix Linked List class
class SparseMatrix {
private:
    Node* head;
    int rows, cols;

public:
    SparseMatrix(int r, int c) {
        head = nullptr;
        rows = r;
        cols = c;
    }

    // Insert a non-zero value
    void insert(int r, int c, int v) {
        if (v == 0) return; // skip zeros

        Node* newNode = new Node(r, c, v);

        if (!head || r < head->row || (r == head->row && c < head->col)) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* curr = head;
        while (curr->next && 
              (curr->next->row < r || 
              (curr->next->row == r && curr->next->col < c))) {
            curr = curr->next;
        }

        newNode->next = curr->next;
        curr->next = newNode;
    }

    // Display full matrix
    void display() {
        Node* temp = head;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (temp && temp->row == i && temp->col == j) {
                    cout << temp->value << " ";
                    temp = temp->next;
                } else {
                    cout << "0 ";
                }
            }
            cout << endl;
        }
    }

    // Display compact representation (triplets)
    void displayCompact() {
        Node* temp = head;
        cout << "Row Col Value" << endl;
        while (temp) {
            cout << temp->row << "   " 
                 << temp->col << "   " 
                 << temp->value << endl;
            temp = temp->next;
        }
    }
};

int main() {
    int rows = 4, cols = 5;
    SparseMatrix sm(rows, cols);

    sm.insert(0, 1, 5);
    sm.insert(1, 3, 8);
    sm.insert(2, 0, 3);
    sm.insert(3, 4, 6);

    cout << "Full Matrix Representation:" << endl;
    sm.display();

    cout << "\nCompact Linked List Representation:" << endl;
    sm.displayCompact();

    return 0;
}
