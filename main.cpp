// Heagen Bell
// Date 11/06/2025
// Lab: 11
// Description: Matrix operations using classes and operator overloading
#include <iostream> // input and output library
#include <fstream>  // file stream library
#include <string> // string library
using namespace std; // standard namespace

class Matrix {
    /* Matrix object to handle square matrices and perform operations
    */
    int** data; // 2D array to store matrix elements
    int size; // Size of the matrix

    public: Matrix(int n = 0) : size(n) {
        /* Intialize matrix object
            Args:
                n (int): size of the square matrix
        */
        data = new int*[size]; // allocate memory for rows
        for (int i = 0; i < size; i++) { // iterate through rows
            data[i] = new int[size]; // allocate memory for columns
            for (int j = 0; j < size; j++) { // iterate through columns
                data[i][j] = 0; // initialize elements to 0
            }
        }
    }   
    
    Matrix(Matrix& other) : size(other.size) {
        /* For copying matrix object
            Args:
                other (Matrix): matrix to copy from
        */
        data = new int*[size]; // allocate memory for rows
        for (int i = 0; i < size; i++) { // iterate through rows
            data[i] = new int[size]; // allocate memory for columns
            for (int j = 0; j < size; j++) { // iterate through columns
                data[i][j] = other.data[i][j]; // copy elements
            }
        }
    }
    
    Matrix operator+(Matrix& other) {
        /* For adding two matrices
            Args:
                other (Matrix): matrix to add
            Returns:
                Matrix: resulting matrix after addition
        */
        Matrix result(size); // create result matrix
        for (int i = 0; i < size; i++) { // iterate through rows
            for (int j = 0; j < size; j++) { // iterate through columns
                result.data[i][j] = data[i][j] + other.data[i][j]; // add elements
            }
        }
        return result; // return resulting matrix
    }
    
    Matrix operator*(Matrix& other) {
        /* For multiplying two matrices
            Args:
                other (Matrix): matrix to multiply
            Returns:
                Matrix: resulting matrix after multiplication
        */
        Matrix result(size); // create result matrix
        for (int i = 0; i < size; i++) { // iterate through rows
            for (int j = 0; j < size; j++) { // iterate through columns
                result.data[i][j] = 0; // initialize element to 0
                for (int k = 0; k < size; k++) { // iterate through for matrix multiplication
                    result.data[i][j] += data[i][k] * other.data[k][j]; // multiply and add to prev. result
                }
            }
        }
        return result; // return resulting matrix
    }
    
    void readFromFile(ifstream& file) {
        /* For reading matrix data from file
            Args:
                file (ifstream): input file stream
        */
        for (int i = 0; i < size; i++) { // iterate through rows
            for (int j = 0; j < size; j++) { // iterate through columns
                file >> data[i][j]; // read element from file
            }
        }
    }
    
    void display() {
        /* For displaying the matrix
        */
        for (int i = 0; i < size; i++) { // iterate through rows
            for (int j = 0; j < size; j++) { // iterate through columns
                cout << data[i][j] << " "; // print element
            }
            cout << endl; // new line after each row
        }
        cout << endl; // new line after matrix
    }
    
    int mainSumOfDiagonals() {
        /* For calculating the sum of the main diagonal
            Returns:
                int: sum of the main diagonal
        */
        int sum = 0; // initialize sum to 0
        for (int i = 0; i < size; i++) { // iterate through rows
            sum += data[i][i]; // add main diagonal element
        }
        return sum; // return sum
    }
    
    int secondarySumOfDiagonals() {
        /* For calculating the sum of the secondary diagonal
            Returns:
                int: sum of the secondary diagonal
        */
        int sum = 0; // initialize secondary diagonal sum to 0
        for (int i = 0; i < size; i++) { // iterate through rows
            sum += data[i][size - 1 - i]; // add secondary diagonal element
        }
        return sum; // return sum
    }

    void swapRows(int row1 = 0, int row2 = 1) {
        /* For swapping two rows in the matrix
            Args:
                row1 (int): first row index
                row2 (int): second row index
        */
        if (row1 >= 0 && row1 < size && row2 >= 0 && row2 < size) { // if valid indices
            for (int j = 0; j < size; j++) { // iterate through columns
                int temp = data[row1][j]; // store first row element
                data[row1][j] = data[row2][j]; // swap with second row element
                data[row2][j] = temp; // complete the swap
            }
        } else { // if invalid indices
            cout << "Error: Invalid row indices!" << endl; // print error message
        }
    }

    void swapCols(int col1 = 0, int col2 = 1) {
        /* For swapping two columns in the matrix
            Args:
                col1 (int): first column index
                col2 (int): second column index
        */
        if (col1 >= 0 && col1 < size && col2 >= 0 && col2 < size) { // if valid indices
            for (int i = 0; i < size; i++) {
                int temp = data[i][col1]; // store first column element
                data[i][col1] = data[i][col2]; // swap with second column element
                data[i][col2] = temp; // complete the swap
            }
        } else { // if invalid indices
            cout << "Error: Invalid column indices!" << endl; // print error message
        }
    }

    void updateElement(int row = 0, int col = 0, int value = 100) {
        /* For updating an element in the matrix
            Args:
                row (int): row index
                col (int): column index
                value (int): new value to set
        */
        if (row >= 0 && row < size && col >= 0 && col < size) { // if valid indices
            data[row][col] = value; // update element
        } else { // if invalid indices
            cout << "Error: Invalid indices!" << endl; // print error message
        }
    }
};

int main() {
    /* Main function to execute matrix operations
    */
    string filename; // variable to store filename
    cout << "Enter the filename: "; // prompt for filename
    cin >> filename; // read filename from user
    
    ifstream inputFile(filename); // open input file
    if (inputFile.is_open() == false) { // if file failed to open
        cout << "Error: Unable to open file " << filename << endl; // print error message
        return; // exit program
    }
    
    int n; // variable to store matrix size
    inputFile >> n; // read matrix size from file
    Matrix matrix1(n); // create first matrix
    Matrix matrix2(n); // create second matrix
    
    matrix1.readFromFile(inputFile); // read first matrix data from file
    matrix2.readFromFile(inputFile); // read second matrix data from file
    inputFile.close();  // close input file
    
    cout << "Matrix 1:" << endl; // display first matrix 
    matrix1.display(); // display first matrix
    cout << "Matrix 2:" << endl; // display second matrix
    matrix2.display(); // display second matrix
    
    cout << "Matrix 1 + Matrix 2:" << endl; // display sum of matrices
    Matrix sum = matrix1 + matrix2; // add matrices
    sum.display(); // display sum matrix
    
    cout << "Matrix 1 * Matrix 2:" << endl; // display product of matrices
    Matrix product = matrix1 * matrix2; // multiply matrices
    product.display(); // display product matrix

    int mainSum = matrix1.mainSumOfDiagonals(); // calculate sum of main diagonal
    int secondarySum = matrix1.secondarySumOfDiagonals(); // calculate sum of secondary diagonal
    cout << "Sum of main diagonal: " << mainSum << " and secondary diagonal: " << secondarySum << endl << endl; // display sums
    
    cout << "Matrix 1 after swapping rows 0 and 1:" << endl;  // display matrix after row swap
    Matrix matrix1Copy = matrix1; // copy of first matrix
    matrix1Copy.swapRows(0, 1); // swap rows 0 and 1
    matrix1Copy.display(); // display modified matrix

    cout << "Matrix 1 after swapping cols 0 and 1:" << endl; // display matrix after column swap
    Matrix matrix1Copy2 = matrix1; // copy of first matrix
    matrix1Copy2.swapCols(0, 1); // swap columns 0 and 1
    matrix1Copy2.display(); // display modified matrix

    cout << "Matrix 1 after updating element at (2, 3) to 101:" << endl; // display matrix after updating element
    Matrix matrix1Copy4 = matrix1; // copy of first matrix
    matrix1Copy4.updateElement(2, 3, 101); // update element at (2, 3) to 101
    matrix1Copy4.display(); // display modified matrix

    return 0; // exit program
}
