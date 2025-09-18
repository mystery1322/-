#include <iostream>
#include <random>
#include <ctime>
using namespace std;


int user_matrix(int**& matrix,int rows, int cols) {
    matrix = new int* [rows];
    for (int i = 0; i < rows; i++) {
        matrix[i] = new int[cols];
    }
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << "Введите элемент [" << i << "][" << j << "]: ";
            cin >> matrix[i][j];
        }
    }
    return(0);
}

int rand_matrix(int**& matrix,int rows, int cols) {
    srand(time(0));
    matrix = new int* [rows];
    for (int i = 0; i < rows; i++)
        matrix[i] = new int[cols];
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = rand();
        }
    }
    return(0);
}

int show_matrix(int** matrix, int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            cout << matrix[i][j] << " ";
        }
        cout << endl;
    }
    return(0);
}

bool symmetry(int** matrix,int rows, int cols, int& C) {
    bool symm = true;
    int j2 = 1;
    if (rows != cols) {
        symm = false;
    }
    else {
        for (int i = 0; i < rows; i++) {
            for (int j = j2; j < cols; j++) {
                C += 1;
                if (matrix[i][j] != matrix[j][i])
                {
                    symm = false;
                    break;
                }
            }
            if (symm == false) {
                break;
            }
            j2 += 1;
        }
    }
    return(symm);
}

int main()
{
    int** matrix = nullptr;
    int C = 0;
    int rows;
    int cols;
    setlocale(0, "");
    cout
        << "\t1 - Создать матрицу вручную\n"
        << "\t2 - Создать матрицу со случайными числами\n"
        << "\t3 - Вывести матрицу\n"
        << "\t4 - Проверка матрцицы на симметричность\n"
        << "\t5 - Удалить матрицу\n"
        << "\t0 - Выход\n";

    while (true)
    {
        char menu;
        cout << "\nВыберите действие: ";
        cin >> menu;
        switch (menu) {
        case '1':
        {
            if (matrix) {
                cout << "Матрица уже создана\n";;
            }
            else {
                cout << "rows = ", cin >> rows;
                cout << "cols = ", cin >> cols;
                user_matrix(matrix,rows, cols);
                cout << "Выполнено\n";
                break;
            }
            break;
        }
        case '2':
        {
            if (matrix) {
                cout << "Матрица уже создана\n";;
            }
            else {
                cout << "rows = ", cin >> rows;
                cout << "cols = ", cin >> cols;
                rand_matrix(matrix,rows, cols);
                cout << "Выполнено\n";
            }
            break;
        }
        case '3':
        {
            if (matrix) {
                show_matrix(matrix, rows, cols);
            }
            else {
                cout << "Матрица еще не создана\n";
            }
            break;
        }
        case '4':
        {
            if (matrix) {
                unsigned int start_time = clock();
                if (symmetry(matrix,rows, cols, C) == 1) {
                    cout << "Матрица симметрична относительно главной диагонали\n";
                }
                else {
                    cout << "Матрица НЕ симметрична относительно главной диагонали\n";
                }
                unsigned int end_time = clock();
                unsigned int search_time = end_time - start_time;
                cout << "Время работы " << search_time << " ms\n";
                cout << "C = " << C << endl;
                C = 0;
            }
            else {
                cout << "Матрица еще не создана\n";
            }
            break;
        }
        case '5':
        {
            if (matrix) {
                for (int i = 0; i < rows; ++i)
                    delete[] matrix[i];
                delete[] matrix;
                matrix = 0;
                cout << "Матрица удалена\n";
            }
            else {
                cout << "Матрица еще не создана\n";
            }
            break;
        }
        case '0':
        {
            return(0);
        }
        default:
            cout << "Некорректный ввод\n";
            break;
        }
    }
}
