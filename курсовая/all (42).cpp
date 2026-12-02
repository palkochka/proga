#include <iostream>
#include <string>
#include <fstream>

using namespace std;

// Очистка экрана с учётом платформы

void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

// Освобождение памяти

void CleanMatrix(long long** Matrix, int N) {
	for (int i = 0; i < N; ++i)
		delete[] Matrix[i];
	delete[] Matrix;
}

// --------------- РЕЖИМ 1 ---------------

void print(long long**& Matrix, int N, int k) {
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

void GetInfo(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	clearScreen();

	print(A, a, 0);
	print(B, b, 1);
	print(C, c, 2);

	cout << "\nНажмите Enter для продолжения";
	cin.get(); cin.get();
}

// --------------- РЕЖИМ 2 ---------------

long long** MakeMatrix(int& N) {
	long long** NewMatrix = new long long* [N];
	for (int i = 0; i < N; ++i)
		NewMatrix[i] = new long long[N]();
	return NewMatrix;
}

bool NumIsCorrect(string& str) {
	bool flag1 = true, flag2 = true;
	for (const char& c : str) {
		if (c == '-') {
			if (flag1)
				flag1 = false;
			return false;
		}
		else if ((c > '0') && (c <= '9')) {
			if (flag2)
				flag2 = false;
		}
		else if (c == '0') {
			if (flag2)
				return false;
		}
		else
			return false;
		flag1 = false;
	}
	return true;
}

void GetMatrix(long long**& Matrix, int &N) {
	CleanMatrix(Matrix, N);

	while (true) {
		clearScreen();

		cout << "Выберите режим ввода матрицы\n";
		cout << "(1)  -  консольный ввод\n";
		cout << "(2)  -  файловый ввод\n";

		string str;
		cin >> str;

		if (str == "1") {
			clearScreen();
			cout << "Введите размерность: ";
			cin >> N; 

			cout << "\nВведите содержимое\n";
			Matrix = MakeMatrix(N);
			bool flag = true;
			for (int i = 0; i < N; ++i) {
				for (int j = 0; j < N; ++j) {
					string num;
					cin >> num;

					if (NumIsCorrect(num))
						Matrix[i][j] = stoll(num);
				}
			}
			if (flag)
				break;
			clearScreen();
		}
		if (str == "2") {
			ifstream fin;
			fin.open("");
			fin.close();
			break;
		}
	}
}

void test2(long long**& A, int &a, long long**& B, int &b, long long**& C, int &c) {
	while (true) {
		clearScreen();

		cout << "Выберите матрицу, которую хотите изменить\n\n";
		cout << "(A) - Матрица A\n";
		cout << "(B) - Матрица B\n";
		cout << "(C) - Матрица C\n\n";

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

void test3(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	return;
}

// --------------- РЕЖИМ 4 ---------------

/*
long long detBareiss(long long** Matrix, int N) {

	SUPER_LONG** arr == new SUPER_LONG * [N];
	for (int i = 0; i < N; ++i) {
		arr[i] = new SUPER_LONG[N];
		for (int j = 0; j < N; ++j)
			arr[i][j] = M[i][j];
	}

	SUPER_LONG prev = 1;
	int sign = 1;

	for (int k = 0; k < N - 1; ++k) {
		if (a[k][k] == 0) {                 // ищем ненулевой элемент в столбце
			int s = -1;
			for (int i = k + 1; i < N; ++i)
				if (a[i][k] != 0) { s = i; break; }
			if (s == -1) return 0;          // столбец нулевой, определитель 0
			swap(a[k], a[s]);
			sign = -sign;
		}
		for (int i = k + 1; i < N; ++i)
			for (int j = k + 1; j < N; ++j)
				a[i][j] = (a[i][j] * a[k][k] - a[i][k] * a[k][j]) / prev;
		prev = a[k][k];
	}

	return static_cast<long long>(sign * a[N - 1][N - 1]);
}
*/

long long det(long long** Matrix, int N) {
	if (N == 0) {
		cout << "ОШИБКА, матрица пустая";
		return -1;
	}
	if (N == 1)
		return 1;

	return det(Matrix, N);
}

void test4(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	while (true) {
		clearScreen();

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

// --------------- РЕЖИМ 5 ---------------

void test5(long long**& A, int& a, long long**&  B, int& b, long long**& C, int& c) {
	if ((a == 0) || (b == 0) || (c == 0)) {
		cout << "Ошибка, не все матрицы заполнены";

		cout << "\n\nНажмите Enter для продолжения";
		cin.get(); cin.get();
		return;
	}

	int N = a;
	if (N > b) N = b;
	if (N > c) N = c;

	cout << "\nРезультат: ";
	for (int i = 0; i < c; ++i) {
		bool flag = true;
		
		for (int j = 0; j < N; ++j)
			if (C[i][j] <= (A[i][j] + B[i][j])) {flag = false; break;}
		
		if (flag)
			cout << i << " ";
	}
	cout << "\n\nНажмите Enter для продолжения";
	cin.get(); cin.get();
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
		cout << "(4)  -  Найти определитель матрицы !!!Определитель должен помещаться в long long!!!\n";
		cout << "(5)  -  Вывести номера всех строк матрицы С, в которых все элементы превышают \nсумму соответствующих элементов матриц А и В\n";
		cout << "(0)  -  Остановить работу программы\n\n";

		string str;
		cin >> str;

		if (str == "1")
			GetInfo(A, a, B, b, C, c);

		if (str == "2")
			test2(A, a, B, b, C, c);

		if (str == "3")
			test3(A, a, B, b, C, c);

		if (str == "4")
			test4(A, a, B, b, C, c);

		if (str == "5")
			test4(A, a, B, b, C, c);

		if (str == "0") break;

		clearScreen();
	}

	CleanMatrix(A, a);
	CleanMatrix(B, b);
	CleanMatrix(C, c);
	return 0;
}
