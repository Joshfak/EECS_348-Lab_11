int main() {
    string filename;
    cout << "Enter input file name: ";
    cin >> filename;

    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "Error opening file!\n";
        return 1;
    }

    try {
        int N;
        file >> N;  // Read matrix size first

        Matrix A(N), B(N);
        // Read first matrix
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                file >> A.data[i][j];

        // Read second matrix
        for (int i = 0; i < N; ++i)
            for (int j = 0; j < N; ++j)
                file >> B.data[i][j];

        // Display both
        A.display("Matrix A");
        B.display("Matrix B");

        // Add matrices
        Matrix C = A + B;
        C.display("A + B (Addition)");

        // Multiply matrices
        Matrix D = A * B;
        D.display("A * B (Multiplication)");

        // Diagonal sums
        A.sumDiagonals();

        // Swap rows
        A.swapRows(0, 1);

        // Swap columns
        B.swapColumns(0, 1);

        // Update element
        A.updateElement(2, 2, 999);

    } catch (exception &e) {
        cerr << "Error: " << e.what() << endl;
        return 1;
    }

    return 0;
}
