#include <iostream>
using namespace std;

class Complex {
public:
    float real, imag;

    Complex(float r = 0, float i = 0) {
        real = r;
        imag = i;
    }

    Complex operator+(Complex c) {
        return Complex(real + c.real, imag + c.imag);
    }

    Complex operator-(Complex c) {
        return Complex(real - c.real, imag - c.imag);
    }

    Complex operator*(Complex c) {
        Complex temp;
        temp.real = (real * c.real) - (imag * c.imag);
        temp.imag = (real * c.imag) + (imag * c.real);
        return temp;
    }

    Complex operator/(Complex c) {
        Complex temp;
        float den = (c.real * c.real) + (c.imag * c.imag);

        if (den == 0) {
            cout << "Error: cannot divide by zero" << endl;
            return temp;
        }

        temp.real = ((real * c.real) + (imag * c.imag)) / den;
        temp.imag = ((imag * c.real) - (real * c.imag)) / den;
        return temp;
    }

    void print() {
        cout << real << "+" << imag << "i";
    }
};

class Matrix {
public:
    int rows, cols;

    Matrix(int r = 0, int c = 0) {
        rows = r;
        cols = c;
    }
};

class ComplexMatrix : public Matrix {
public:
    Complex **arr;

    ComplexMatrix(int r, int c) : Matrix(r, c) {
        arr = new Complex*[rows];
        for (int i = 0; i < rows; i++) {
            arr[i] = new Complex[cols];
        }
    }

    void input() {
        cout << "Enter real and imaginary parts:" << endl;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cin >> arr[i][j].real >> arr[i][j].imag;
            }
        }
    }

    void display() {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                arr[i][j].print();
                cout << "  ";
            }
            cout << endl;
        }
    }

    ComplexMatrix operator+(ComplexMatrix m) {
        ComplexMatrix temp(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                temp.arr[i][j] = arr[i][j] + m.arr[i][j];
            }
        }
        return temp;
    }

    ComplexMatrix operator-(ComplexMatrix m) {
        ComplexMatrix temp(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                temp.arr[i][j] = arr[i][j] - m.arr[i][j];
            }
        }
        return temp;
    }

    ComplexMatrix operator*(ComplexMatrix m) {
        ComplexMatrix temp(rows, m.cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < m.cols; j++) {
                temp.arr[i][j] = Complex(0, 0);
                for (int k = 0; k < cols; k++) {
                    temp.arr[i][j] = temp.arr[i][j] + (arr[i][k] * m.arr[k][j]);
                }
            }
        }
        return temp;
    }

    ComplexMatrix operator/(ComplexMatrix m) {
        ComplexMatrix temp(rows, cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                temp.arr[i][j] = arr[i][j] / m.arr[i][j];
            }
        }
        return temp;
    }

    void conjugate() {
        cout << "Conjugate Matrix:" << endl;
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++) {
                cout << arr[i][j].real << "-" << arr[i][j].imag << "i  ";
            }
            cout << endl;
        }
        cout << endl;
    }
};

int main() {
    int r, c;

    cout << "Enter rows and columns: ";
    cin >> r >> c;

    ComplexMatrix A(r, c);
    ComplexMatrix B(r, c);

    cout << "Enter Matrix A:" << endl;
    A.input();

    cout << "Enter Matrix B:" << endl;
    B.input();

    cout << "Matrix A:" << endl;
    A.display();

    cout << "Matrix B:" << endl;
    B.display();

    ComplexMatrix add = A + B;
    cout << "A + B:" << endl;
    add.display();

    ComplexMatrix sub = A - B;
    cout << "A - B:" << endl;
    sub.display();

    ComplexMatrix mul = A * B;
    cout << "A * B:" << endl;
    mul.display();

    ComplexMatrix div = A / B;
    cout << "A / B:" << endl;
    div.display();

    A.conjugate();

    return 0;
}
