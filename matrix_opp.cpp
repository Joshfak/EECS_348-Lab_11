/*
------------------------------------------------------------
Student name: Joshua Fakunmoju
Student ID: 3159549
Program Name: EECS 348 Lab_11 - Matrix Operations
Description: 
    Object-oriented program that:
    1. Reads two NxN matrices from a file.
    2. Displays both matrices.
    3. Adds and multiplies them (operator overloading).
    4. Finds diagonal sums.
    5. Swaps rows and columns (with defaults).
    6. Updates elements (with defaults).
    7. Writes all results to an output file.
------------------------------------------------------------
*/

#include <iostream>
#include <fstream>
#include <iomanip>
#include <vector>
#include <stdexcept>
using namespace std;

// ===================== Matrix Class Definition =====================
class Matrix {
private:
    int size;                      
    vector<vector<int>> data;      

public:
    Matrix() : size(0) {}
    Matrix(int n) : size(n), data(n, vector<int>(n, 0)) {}

    int getSize() const { return size; }

    // -------- Display Matrix to Both Console and File --------
    void display(const string &title, ostream &out) const {
        out << "\n" << title << " (" << size << "x" << size << "):\n";
        for (int i = 0; i < size; ++i) {
            for (int j = 0; j < size; ++j)
                out << setw(5) << data[i][j];
            out << "\n";
        }
    }

    // -------- Operator Overloading for Addition --------
    Matrix operator+(const Matrix &other) const {
        if (size != other.size) throw runtime_error("Matrix sizes do not match for addition.");
        Matrix result(size);
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    // -------- Operator Overloading for Multiplication --------
    Matrix operator*(const Matrix &other) const {
        if (size != other.size) throw runtime_error("Matrix sizes do not match for multiplication.");
        Matrix result(size);
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                for (int k = 0; k < size; ++k)
                    result.data[i][j] += data[i][k] * other.data[k][j];
        return result;
    }

    // -------- Sum of Diagonals --------
    void sumDiagonals(ostream &out) const {
        int mainSum = 0, secondarySum = 0;
        for (int i = 0; i < size; ++i) {
            mainSum += data[i][i];
            secondarySum += data[i][size - i - 1];
        }
        out << "\nMain Diagonal Sum = " << mainSum;
        out << "\nSecondary Diagonal Sum = " << secondarySum << "\n";
    }

    // -------- Swap Rows --------
    void swapRows(int r1 = 0, int r2 = 1, ostream &out = cout) const {
        if (r1 < 0 || r1 >= size || r2 < 0 || r2 >= size) {
            out << "\nInvalid row indices!\n";
            return;
        }
        Matrix temp = *this; 
        swap(temp.data[r1], temp.data[r2]);
        temp.display("Matrix After Swapping Rows", out);
    }

    // -------- Swap Columns --------
    void swapColumns(int c1 = 0, int c2 = 1, ostream &out = cout) const {
        if (c1 < 0 || c1 >= size || c2 < 0 || c2 >= size) {
            out << "\nInvalid column indices!\n";
            return;
        }
        Matrix temp = *this;
        for (int i = 0; i < size; ++i)
            swap(temp.data[i][c1], temp.data[i][c2]);
        temp.display("Matrix After Swapping Columns", out);
    }

    // -------- Update Element --------
    void updateElement(int row = 0, int col = 0, int newVal = 100, ostream &out = cout) const {
        if (row < 0 || row >= size || col < 0 || col >= size) {
            out << "\nInvalid indices for update!\n";
            return;
        }
        Matrix temp = *this;
        temp.data[row][col] = newVal;
        temp.display("Matrix After Updating Element", out);
    }

    // -------- Read Matrix Data from Stream --------
    void readFromStream(ifstream &file) {
        for (int i = 0; i < size; ++i)
            for (int j = 0; j < size; ++j)
                file >> data[i][j];
    }
};

// ===================== MAIN PROGRAM =====================
int main() {
    string filename;
    cout << "Enter input file name: ";
    cin >> filename;

    ifstream file(filename);
    ofstream outfile("results.txt");
    if (!file.is_open()) {
        cerr << "Error opening input file!\n";
        return 1;
    }
    if (!outfile.is_open()) {
        cerr << "Error creating output file!\n";
        return 1;
    }

    try {
        int N;
        file >> N;
        Matrix A(N), B(N);

        A.readFromStream(file);
        B.readFromStream(file);

        // Display both matrices
        A.display("Matrix A", cout);
        A.display("Matrix A", outfile);
        B.display("Matrix B", cout);
        B.display("Matrix B", outfile);

        // Add matrices
        Matrix C = A + B;
        C.display("A + B (Addition)", cout);
        C.display("A + B (Addition)", outfile);

        // Multiply matrices
        Matrix D = A * B;
        D.display("A * B (Multiplication)", cout);
        D.display("A * B (Multiplication)", outfile);

        // Diagonal sums
        A.sumDiagonals(cout);
        A.sumDiagonals(outfile);

        // Swap rows
        A.swapRows(0, 1, cout);
        A.swapRows(0, 1, outfile);

        // Swap columns
        B.swapColumns(0, 1, cout);
        B.swapColumns(0, 1, outfile);

        // Update element
        A.updateElement(2, 2, 999, cout);
        A.updateElement(2, 2, 999, outfile);

        cout << "\nAll results have been written to results.txt\n";

    } catch (exception &e) {
        cerr << "Error: " << e.what() << endl;
        outfile << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
