#include <iostream>
#include <fstream>
#include <vector>
#include <iomanip>
#include <string>
#include <stdexcept>

class Matrix {
private:
    std::vector<std::vector<int>> data;
    size_t size;

public:
    // Default constructor
    Matrix() : size(0) {}
    
    // Constructor with size
    Matrix(size_t n) : size(n) {
        data.resize(n, std::vector<int>(n, 0));
    }
    
    // Constructor with data
    Matrix(size_t n, const std::vector<std::vector<int>>& input_data) : size(n), data(input_data) {}
    
    // Get matrix size
    size_t getSize() const {
        return size;
    }
    
    // Access element (const version)
    int operator()(size_t row, size_t col) const {
        if (row >= size || col >= size) {
            throw std::out_of_range("Matrix indices out of range");
        }
        return data[row][col];
    }
    
    // Access element (non-const version)
    int& operator()(size_t row, size_t col) {
        if (row >= size || col >= size) {
            throw std::out_of_range("Matrix indices out of range");
        }
        return data[row][col];
    }
    
    // Matrix addition operator overloading
    Matrix operator+(const Matrix& other) const {
        if (size != other.size) {
            throw std::invalid_argument("Matrix sizes must match for addition");
        }
        
        Matrix result(size);
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                result(i, j) = data[i][j] + other(i, j);
            }
        }
        return result;
    }
    
    // Matrix multiplication operator overloading
    Matrix operator*(const Matrix& other) const {
        if (size != other.size) {
            throw std::invalid_argument("Matrix sizes must match for multiplication");
        }
        
        Matrix result(size);
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                result(i, j) = 0;
                for (size_t k = 0; k < size; ++k) {
                    result(i, j) += data[i][k] * other(k, j);
                }
            }
        }
        return result;
    }
    
    // Display matrix with proper formatting
    void display(const std::string& label = "") const {
        if (!label.empty()) {
            std::cout << label << ":\n";
        }
        
        // Find maximum width for proper alignment
        int max_width = 0;
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                int num_width = std::to_string(data[i][j]).length();
                if (num_width > max_width) {
                    max_width = num_width;
                }
            }
        }
        
        // Display matrix
        for (size_t i = 0; i < size; ++i) {
            for (size_t j = 0; j < size; ++j) {
                std::cout << std::setw(max_width + 2) << data[i][j];
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }
    
    // Get sum of main diagonal elements
    int getMainDiagonalSum() const {
        int sum = 0;
        for (size_t i = 0; i < size; ++i) {
            sum += data[i][i];
        }
        return sum;
    }
    
    // Get sum of secondary diagonal elements
    int getSecondaryDiagonalSum() const {
        int sum = 0;
        for (size_t i = 0; i < size; ++i) {
            sum += data[i][size - 1 - i];
        }
        return sum;
    }
    
    // Swap rows (returns a new matrix with rows swapped)
    Matrix swapRows(size_t row1, size_t row2) const {
        if (row1 >= size || row2 >= size) {
            throw std::out_of_range("Row indices out of range");
        }
        
        Matrix result = *this; // Create a copy
        if (row1 != row2) {
            std::swap(result.data[row1], result.data[row2]);
        }
        return result;
    }
    
    // Swap columns (returns a new matrix with columns swapped)
    Matrix swapColumns(size_t col1, size_t col2) const {
        if (col1 >= size || col2 >= size) {
            throw std::out_of_range("Column indices out of range");
        }
        
        Matrix result = *this; // Create a copy
        if (col1 != col2) {
            for (size_t i = 0; i < size; ++i) {
                std::swap(result(i, col1), result(i, col2));
            }
        }
        return result;
    }
    
    // Update element at specified position (returns a new matrix)
    Matrix updateElement(size_t row, size_t col, int value) const {
        if (row >= size || col >= size) {
            throw std::out_of_range("Indices out of range");
        }
        
        Matrix result = *this; // Create a copy
        result(row, col) = value;
        return result;
    }
};

// Function to read matrix from file
void readMatricesFromFile(const std::string& filename, Matrix& matrix1, Matrix& matrix2) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        throw std::runtime_error("Cannot open file: " + filename);
    }
    
    size_t n;
    file >> n;
    
    matrix1 = Matrix(n);
    matrix2 = Matrix(n);
    
    // Read first matrix
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            file >> matrix1(i, j);
        }
    }
    
    // Read second matrix
    for (size_t i = 0; i < n; ++i) {
        for (size_t j = 0; j < n; ++j) {
            file >> matrix2(i, j);
        }
    }
    
    file.close();
}

int main() {
    try {
        // Practice 1: Read matrices from file and display
        Matrix matrix1, matrix2;
        readMatricesFromFile("input.txt", matrix1, matrix2);
        
        std::cout << "=== Practice 1: Matrix Reading and Display ===\n";
        matrix1.display("Matrix 1");
        matrix2.display("Matrix 2");
        
        // Practice 2: Matrix addition using operator overloading
        std::cout << "=== Practice 2: Matrix Addition ===\n";
        Matrix sum = matrix1 + matrix2;
        sum.display("Matrix1 + Matrix2");
        
        // Practice 3: Matrix multiplication using operator overloading
        std::cout << "=== Practice 3: Matrix Multiplication ===\n";
        Matrix product = matrix1 * matrix2;
        product.display("Matrix1 * Matrix2");
        
        // Practice 4: Diagonal sums
        std::cout << "=== Practice 4: Diagonal Sums ===\n";
        std::cout << "Matrix 1 - Main Diagonal Sum: " << matrix1.getMainDiagonalSum() << "\n";
        std::cout << "Matrix 1 - Secondary Diagonal Sum: " << matrix1.getSecondaryDiagonalSum() << "\n";
        std::cout << "Matrix 2 - Main Diagonal Sum: " << matrix2.getMainDiagonalSum() << "\n";
        std::cout << "Matrix 2 - Secondary Diagonal Sum: " << matrix2.getSecondaryDiagonalSum() << "\n\n";
        
        // Practice 5: Swap rows (default: 0 and 1)
        std::cout << "=== Practice 5: Row Swapping ===\n";
        Matrix swappedRowsDefault = matrix1.swapRows(0, 1);
        swappedRowsDefault.display("Matrix1 with rows 0 and 1 swapped");
        
        // Swap custom rows (1 and 3)
        Matrix swappedRowsCustom = matrix1.swapRows(1, 3);
        swappedRowsCustom.display("Matrix1 with rows 1 and 3 swapped");
        
        // Practice 6: Swap columns (default: 0 and 1)
        std::cout << "=== Practice 6: Column Swapping ===\n";
        Matrix swappedColsDefault = matrix1.swapColumns(0, 1);
        swappedColsDefault.display("Matrix1 with columns 0 and 1 swapped");
        
        // Swap custom columns (2 and 3)
        Matrix swappedColsCustom = matrix1.swapColumns(2, 3);
        swappedColsCustom.display("Matrix1 with columns 2 and 3 swapped");
        
        // Practice 7: Update element (default: (0,0) to 100)
        std::cout << "=== Practice 7: Element Update ===\n";
        Matrix updatedDefault = matrix1.updateElement(0, 0, 100);
        updatedDefault.display("Matrix1 with element (0,0) updated to 100");
        
        // Update custom element (2,2 to 999)
        Matrix updatedCustom = matrix1.updateElement(2, 2, 999);
        updatedCustom.display("Matrix1 with element (2,2) updated to 999");
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}