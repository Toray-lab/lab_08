#include <iostream>
#include <string>
#include<algorithm>
#include <cstring>
using namespace std;

char* CopyString(const char* str);
char* ConcatinateStrings(const char* a, const char* b);

struct Matrix {
    // двумерный массив с данными.
    int** data_ = nullptr;
    // количество столбцов
    size_t n_ = 0u;
    // количество строк
    size_t m_ = 0u;
};
void printMatrix(Matrix* m);
void Construct(Matrix& out, size_t n, size_t m);
void Destruct(Matrix& in);
Matrix Copy(const Matrix& matrix);
Matrix Add(const Matrix& a, const Matrix& b);
Matrix Sub(const Matrix& a, const Matrix& b);
Matrix Mult(const Matrix& a, const Matrix& b);
void Transposition(Matrix& matrix);
bool operator==(const Matrix& a, const Matrix& b);



int main() {
    char* arr1 = new char[5]{'f','f','a','f','\0'};
    char* arr2 = new char[3]{'3','g','\0'};
    char* copyr = CopyString(arr1);
    for (int i = 0; i < strlen(copyr); i++) cout << copyr[i];
    cout << endl;
    char* conStr = ConcatinateStrings(arr1, arr2);
    for (int i = 0; i < strlen(conStr); i++) cout << conStr[i];
    cout << endl << endl;
    Matrix mat;
    Construct(mat, 3, 3);
    printMatrix(&mat);
    Destruct(mat);
    printMatrix(&mat);
    cout << endl << "Matrix copy:" << endl;
    Matrix mat2;
    Construct(mat2, 4, 4);
    mat = Copy(mat2);
    printMatrix(&mat);

    Matrix mat3;
    mat3.m_ = 2;
    mat3.n_ = 3;
    mat3.data_ = new int*[2];
    for (int i = 0; i < 2; i++) mat3.data_[i] = new int[2];
    for (int i = 0; i < 2; i++) for (int j = 0; j < 3; j++) mat3.data_[i][j] = 1;
    cout << "mat3: " << endl;
    printMatrix(&mat3);

    Matrix mat4;
    mat4.m_ = 3;
    mat4.n_ = 3;
    mat4.data_ = new int*[3];
    for (int i = 0; i < 3; i++) mat4.data_[i] = new int[3];
    for (int i = 0; i < 3; i++) for (int j = 0; j < 3; j++) mat4.data_[i][j] = 3;
    cout << "mat4: " << endl;
    printMatrix(&mat4);

    Matrix mat5;
    mat5 = Add(mat3, mat4);
    printMatrix(&mat5);
    mat5 = Sub(mat4, mat3);
    printMatrix(&mat5);
    mat5 = Mult(mat3, mat4);
    printMatrix(&mat5);
    cout << endl << "Transposition: " << endl;
    Transposition(mat3);
    printMatrix(&mat3);
}

char* CopyString(const char* str) {
    int ch =0;
    for (int i = 0; str[i] != '\0'; i++) ch++;
    char* copyr = new char[ch+1];
    copy(str, str+ch+1, copyr);
    return copyr;
}

char* ConcatinateStrings(const char* a, const char* b) {
    int ch1,ch2 =0;
    for (int i = 0; a[i] != '\0'; i++) ch1++;
    for (int i = 0; b[i] != '\0'; i++) ch2++;
    char* conStr = new char[ch1+ch2+1];
    copy(a, a+ch1, conStr);
    copy(b, b+ch2+1, conStr+ch1);
    return conStr;
}

void printMatrix(Matrix* mat) {
    if (mat->data_ == nullptr) {
        cout << "null matrix" << endl;
        return;
    }
    for (int i = 0; i < mat->m_; i++) {
        for (int j = 0; j < mat->n_; j++) {
            cout << mat->data_[i][j] << " ";
        }
        cout << endl;
    }
    cout << endl;
}

void Construct(Matrix& out, size_t n, size_t m) {
    out.m_ = m;
    out.n_ = n;
    out.data_ = new int*[m];
    for (int i = 0; i < m; i++) out.data_[i] = new int[n];
    for (int i = 0; i < m; i++) for (int j = 0; j < n; j++) out.data_[i][j] = 0;
}

void Destruct(Matrix& in) {
    if (in.data_ == nullptr) return;

    for (int i = 0; i < in.m_; i++) {
        delete[] in.data_[i];
    }
    delete[] in.data_;
    in.data_ = nullptr;
    in.n_ = 0;
    in.m_ = 0;
}

Matrix Copy(const Matrix& matrix) {
    if (matrix.data_ == nullptr) return matrix;
    Matrix copy;
    Construct(copy, matrix.n_, matrix.m_);
    for (int i = 0; i < matrix.m_; i++) std::copy(matrix.data_[i], matrix.data_[i]+matrix.n_, copy.data_[i]);
    return copy;
}

Matrix Add(const Matrix& a, const Matrix& b) {
    Matrix matAdd;
    if (a.m_ != b.m_ or a.n_ != b.n_) {
        Destruct(matAdd);
        return matAdd;
    }
    Construct(matAdd, a.n_, a.m_);
    for (int i = 0; i < a.m_; i++) for (int j =0; j< a.n_; j++) matAdd.data_[i][j] = a.data_[i][j] + b.data_[i][j];
    return matAdd;
}

Matrix Sub(const Matrix& a, const Matrix& b) {
    Matrix matSub;
    if (a.m_ != b.m_ or a.n_ != b.n_) {
        Destruct(matSub);
        return matSub;
    }
    Construct(matSub, a.n_, a.m_);
    for (int i = 0; i < a.m_; i++) for (int j =0; j< a.n_; j++) matSub.data_[i][j] = a.data_[i][j] - b.data_[i][j];
    return matSub;
}

Matrix Mult(const Matrix& a, const Matrix& b) {
    Matrix matMult;
    if (a.n_ != b.m_) {
        Destruct(matMult);
        return matMult;
    }
    Construct(matMult, b.n_, a.m_);
    for (size_t i = 0; i < a.m_; i++) {
        for (size_t j = 0; j < b.n_; j++) {
            int sum = 0;
            for (size_t k = 0; k < a.n_; k++) {
                sum += a.data_[i][k] * b.data_[k][j];
            }
            matMult.data_[i][j] = sum;
        }
    }
    return matMult;
}

void Transposition(Matrix& matrix) {
    if (matrix.data_ == nullptr or matrix.m_ == 0 or matrix.n_ == 0)
        return;
    int** temp = new int*[matrix.n_];
    for (size_t i = 0; i < matrix.n_; i++) {
        temp[i] = new int[matrix.m_];
        for (size_t j = 0; j < matrix.m_; j++) {
            temp[i][j] = matrix.data_[j][i];
        }
    }
    for (size_t i = 0; i < matrix.m_; i++) {
        delete[] matrix.data_[i];
    }
    delete[] matrix.data_;
    matrix.data_ = temp;
    swap(matrix.m_, matrix.n_);
}

bool operator==(const Matrix& a, const Matrix& b) {
    if (a.m_ != b.m_ or a.n_ != b.n_)
        return false;
    for (size_t i = 0; i < a.m_; i++) {
        for (size_t j = 0; j < a.n_; j++) {
            if (a.data_[i][j] != b.data_[i][j])
                return false;
        }
    }
    return true;
}