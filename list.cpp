#include <iostream>
using namespace std;

// Node to store sparse matrix element
struct Node {
    int row, col, value;
    Node* next;
};

// Sparse Matrix using Linked List
class SparseMatrix {
private:
    int rows, cols;
    Node* head;

public:
    // Constructor
    SparseMatrix(int r, int c) {
        rows = r;
        cols = c;
        head = nullptr;
    }

    // Insert new element
    void insert(int r, int c, int val) {
        if (val == 0) return; // skip zeroes

        Node* newNode = new Node{r, c, val, nullptr};

        if (!head || r < head->row || (r == head->row && c < head->col)) {
            newNode->next = head;
            head = newNode;
            return;
        }

        Node* current = head;
        while (current->next && 
               (current->next->row < r || 
               (current->next->row == r && current->next->col < c))) {
            current = current->next;
        }

        // If same row & col already exists, add to its value
        if (current->next && current->next->row == r && current->next->col == c) {
            current->next->value += val;
            delete newNode; // free unused node
        } else {
            newNode->next = current->next;
            current->next = newNode;
        }
    }

    // Display matrix in full 2D form
    void display() {
        Node* current = head;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (current && current->row == i && current->col == j) {
                    cout << current->value << " ";
                    current = current->next;
                } else {
                    cout << "0 ";
                }
            }
            cout << endl;
        }
    }

    // Add two sparse matrices
    SparseMatrix add(SparseMatrix& other) {
        if (rows != other.rows || cols != other.cols) {
            throw invalid_argument("Matrix dimensions must match for addition.");
        }

        SparseMatrix result(rows, cols);
        Node* a = head;
        Node* b = other.head;

        while (a && b) {
            if (a->row < b->row || (a->row == b->row && a->col < b->col)) {
                result.insert(a->row, a->col, a->value);
                a = a->next;
            } else if (b->row < a->row || (b->row == a->row && b->col < a->col)) {
                result.insert(b->row, b->col, b->value);
                b = b->next;
            } else {
                // same row & col
                int sum = a->value + b->value;
                if (sum != 0)
                    result.insert(a->row, a->col, sum);
                a = a->next;
                b = b->next;
            }
        }

        while (a) {
            result.insert(a->row, a->col, a->value);
            a = a->next;
        }

        while (b) {
            result.insert(b->row, b->col, b->value);
            b = b->next;
        }

        return result;
    }
};

// Main function to test
int main() {
    int r, c, n;

    cout << "Enter rows and columns for the matrices: ";
    cin >> r >> c;

    cout << "Enter number of non-zero elements in Matrix A: ";
    cin >> n;
    SparseMatrix A(r, c);
    cout << "Enter row col value for Matrix A:\n";
    for (int i = 0; i < n; i++) {
        int row, col, val;
        cin >> row >> col >> val;
        A.insert(row, col, val);
    }

    cout << "Enter number of non-zero elements in Matrix B: ";
    cin >> n;
    SparseMatrix B(r, c);
    cout << "Enter row col value for Matrix B:\n";
    for (int i = 0; i < n; i++) {
        int row, col, val;
        cin >> row >> col >> val;
        B.insert(row, col, val);
    }

    cout << "\nMatrix A:\n";
    A.display();

    cout << "\nMatrix B:\n";
    B.display();

    try {
        SparseMatrix C = A.add(B);
        cout << "\nResult of A + B:\n";
        C.display();
    } catch (exception& e) {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}
