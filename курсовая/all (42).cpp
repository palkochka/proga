#include <iostream>
#include <fstream>
#include <stdlib.h>

using namespace std;

void CleanMatrix(long long** Matrix, int N) {
	for (int i = 0; i < N; ++i)
		delete[] Matrix[i];
	delete[] Matrix;
}

// --------------- РЕЖИМ 1 ---------------

void print(long long** Matrix, int N, int k) {
	if (N == 0) cout << "Матрица " << char('A' + k) << " пустая";
	else {
		cout << "Содержимое матрицы " << char('A' + k) << ":\n";
		for (int i = 0; i < N; ++i) {
			for (int j = 0; j < N; ++j) {
				cout.width(4);
				cout << Matrix[i][j] << " ";
			}
			cout << endl;
		}
	}
	cout << endl;
}

void GetInfo(long long** A, int a, long long** B, int b, long long** C, int c) {
	system("cls");

	print(A, a, 0);
	print(B, b, 1);
	print(C, c, 2);

	cout << "\nНажмите Enter для продолжения";
	cin.get(); cin.get();
}

// --------------- РЕЖИМ 2 ---------------

long long** MakeMatrix(int N) {
	long long** NewMatrix = new long long* [N];
	for (int i = 0; i < N; ++i)
		NewMatrix[i] = new long long[N]();
	return NewMatrix;
}

void GetMatrix(long long** Matrix, int N) {
	CleanMatrix(Matrix, N);
	
	while (true) {
		system("cls");

		cout << "Выберите режим ввода матрицы\n";
		cout << "(1)  -  консольный ввод\n";
		cout << "(2)  -  файловый ввод\n";

		string str;
		cin >> str;

		if (str == "1") {
			cout << "\n------------------------------\n\n";
			cout << "Введите размерность: ";
			cin >> N;

			cout << "\nВведите содержимое\n";
			Matrix = MakeMatrix(N);
			for (int i = 0; i < N; ++i)
				for (int j = 0; j < N; ++j)
					cin >> Matrix[i][j];

			break;
		}
		if (str == "2") {
			ifstream fin;
			fin.open("");
			fin.close();
			break;
		}
	}
}

void test2() {
    while (true) {
		system("cls");
		
		cout << "Выберите матрицу, которую хотите изменить\n\n";
		cout << "(A) - Матрица A\n";
		cout << "(B) - Матрица B\n";
		cout << "(C) - Матрица C\n";
		
		string Matrix;
		cin >> Matrix;

		if (Matrix == "A") {
			GetMatrix(A, a);
			break;
		}
		if (Matrix == "B") {
			GetMatrix(B, b);
			break;
		}
		if (Matrix == "C") {
			GetMatrix(C, c);
			break;
		}
    }
}

// --------------- РЕЖИМ 3 ---------------

void test3() {
    return;
}

// --------------- РЕЖИМ 4 ---------------

long long DET(long long** Matrix, int N, int I = 0, unsigned mask = 0) {
	long long sum = 0, sign = 1;
	for (int j = 0; j < N; ++j) {
		if (mask & (1u << j)) continue;
		sum += sign * Matrix[I][j] * DET(Matrix, N, I + 1, mask | (1u << j));
		sign = -sign;
	}
	return sum;
}

long long det(long long** Matrix, int N) {
	if (N == 0) {
		cout << "ОШИБКА, матрица пустая";
		return;
	}
	if (N == 1)
		return 1;

	return DET(Matrix, N);
}

void test4() {
    while (true) {
		system("cls");

		string Matrix;
		cin >> Matrix;

		if (Matrix == "A") {
			cout << "Определитель матрицы A равен: " << det(A, a);
			break;
		}
		if (Matrix == "B") {
			cout << "Определитель матрицы В равен: " << det(B, b);
			break;
		}
		if (Matrix == "C") {
			cout << "Определитель матрицы С равен: " << det(C, c);
			break;
		}

		cout << "\n\nНажмите Enter для продолжения";
		cin.get(); cin.get();
	}
}

// ---------------------------------------------

int main() {
	setlocale(LC_ALL, "Russian");
	long long** A = new long long* [1];
	long long** B = new long long* [1];
	long long** C = new long long* [1];
	int a = 0, b = 0, c = 0;

	while (true) {
		cout << "Выберите нужный режим\n\n";
		cout << "(1)  -  Посмотреть содержимое матриц\n";
		cout << "(2)  -  Перезаписать содержимое матрицы\n";
		cout << "(3)  -  Записать содержимое матриц в файл\n";
		cout << "(4)  -  Найти определитель матрицы\n";
		cout << "(0)  -  Остановить работу программы\n\n";

		string str;
		cin >> str;

		if (str == "1")
			GetInfo(A, a, B, b, C, c);
		
		if (str == "2")
		    test2();
		
		if (str == "3")
		    test3();
		
		if (str == "4") 
		    test4();
		
		if (str == "0") break;

		system("cls");
	}

	CleanMatrix(A, a);
	CleanMatrix(B, b);
	CleanMatrix(C, c);
	return 0;
}