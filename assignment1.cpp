#include <iostream>
using namespace std;
// ------------------------QUESTION 1-----------------------
//----------------------------------------------------------

class Matrix {
public:
    int rows, cols;
    float **arr;

    // Constructor
    Matrix(int r = 0, int c = 0) {
        rows = r;
        cols = c;

        if (rows > 0 && cols > 0) {
            arr = new float*[rows];
            for (int i = 0; i < rows; i++) {
                arr[i] = new float[cols];
            }
        } else {
            arr = NULL;
        }
    }

    // Input matrix
    void input() {
        cout << "Enter elements:" << endl;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cin >> arr[i][j];
            }
        }
    }

    // Display matrix
    void display() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << arr[i][j] << " ";
            }
            cout << endl;
        }
    }

    // Addition
    Matrix operator+(Matrix m) {
        Matrix temp(rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                temp.arr[i][j] = arr[i][j] + m.arr[i][j];
            }
        }
        return temp;
    }

    // Subtraction
    Matrix operator-(Matrix m) {
        Matrix temp(rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                temp.arr[i][j] = arr[i][j] - m.arr[i][j];
            }
        }
        return temp;
    }

    // Multiplication
    Matrix operator*(Matrix m) {
        Matrix temp(rows, m.cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < m.cols; j++) {
                temp.arr[i][j] = 0;
                for (int k = 0; k < cols; k++) {
                    temp.arr[i][j] += arr[i][k] * m.arr[k][j];
                }
            }
        }
        return temp;
    }

    // Division (element-wise for assignment)
    Matrix operator/(Matrix m) {
        Matrix temp(rows, cols);

        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                if (m.arr[i][j] == 0) {
                    cout << "Error: Cannot divide by zero" << endl;
                    temp.arr[i][j] = 0;
                } else {
                    temp.arr[i][j] = arr[i][j] / m.arr[i][j];
                }
            }
        }
        return temp;
    }
};

int main() {
    int r, c;

    cout << "Enter rows and columns: ";
    cin >> r >> c;

    Matrix A(r, c);
    Matrix B(r, c);

    cout << "Enter Matrix A:" << endl;
    A.input();

    cout << "Enter Matrix B:" << endl;
    B.input();

    cout << endl << "Matrix A:" << endl;
    A.display();

    cout << endl << "Matrix B:" << endl;
    B.display();

    Matrix add = A + B;
    cout << endl << "A + B:" << endl;
    add.display();

    Matrix sub = A - B;
    cout << endl << "A - B:" << endl;
    sub.display();

    Matrix mul = A * B;
    cout << endl << "A * B:" << endl;
    mul.display();

    Matrix div = A / B;
    cout << endl << "A / B:" << endl;
    div.display();

    return 0;
}
