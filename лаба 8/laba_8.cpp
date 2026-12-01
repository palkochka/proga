#include <iostream>
#include <string>

using namespace std;

// Матрица N x M хранится в ОДНОМ динамическом массиве (по строкам).
// Элемент (i, j) -> линейный индекс i * M + j, где M - число столбцов.

// Считывание размерности (обе величины должны быть положительными)
void ReadSize(int& N, int& M) {
	string tmp;
	while (true) {
		cin >> N >> M;
		if (cin.good() && N > 0 && M > 0)
			return;
		cin.clear();
		getline(cin, tmp);
		cout << "Размерности должны быть положительными целыми числами. Повторите ввод: ";
	}
}

// Построчный ввод матрицы
long long* ReadMatrix(int N, int M) {
	long long* Matrix = new long long[N * M];
	cout << "Введите содержимое матрицы " << N << "x" << M << " (по строкам):\n";
	for (int i = 0; i < N; ++i) {
		cout << "Строка " << i + 1 << ": ";
		for (int j = 0; j < M; ++j)
			cin >> Matrix[i * M + j];
	}
	return Matrix;
}

// Вывод матрицы: ширина столбца подбирается по самому длинному элементу
void PrintMatrix(const long long* Matrix, int N, int M) {
	size_t width = 1;
	for (int i = 0; i < N * M; ++i) {
		size_t len = to_string(Matrix[i]).length();
		if (len > width)
			width = len;
	}
	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < M; ++j) {
			cout.width(width);
			cout << Matrix[i * M + j] << "   ";
		}
		cout << endl;
	}
}

// Перемножение матриц: Matrix1 (N x M) * Matrix2 (M x K) = Result (N x K)
long long* MultMatrix(const long long* Matrix1, const long long* Matrix2, int N, int M, int K) {
	long long* Result = new long long[N * K]();

	for (int i = 0; i < N; ++i)
		for (int j = 0; j < K; ++j)
			for (int r = 0; r < M; ++r)
				Result[i * K + j] += Matrix1[i * M + r] * Matrix2[r * K + j];

	return Result;
}

// Быстрое возведение квадратной матрицы N x N в степень k.
// Всегда возвращает НОВЫЙ массив, который нужно удалить через delete[].
long long* FastPow(const long long* matrix, int k, int N) {
	if (k == 0) {
		long long* Identity = new long long[N * N]();
		for (int i = 0; i < N; ++i)
			Identity[i * N + i] = 1;
		return Identity;
	}
	if (k == 1) {
		long long* Copy = new long long[N * N];
		for (int i = 0; i < N * N; ++i)
			Copy[i] = matrix[i];
		return Copy;
	}
	if (k & 1) {
		long long* Prev = FastPow(matrix, k - 1, N);
		long long* Result = MultMatrix(matrix, Prev, N, N, N);
		delete[] Prev;
		return Result;
	}
	long long* Half = FastPow(matrix, k >> 1, N);
	long long* Result = MultMatrix(Half, Half, N, N, N);
	delete[] Half;
	return Result;
}

void MultMatrix() {
	int N1, M1;
	cout << "Введите размерность первой матрицы (строки столбцы): ";
	ReadSize(N1, M1);
	long long* Matrix1 = ReadMatrix(N1, M1);
	cout << endl;

	int N2, M2;
	cout << "Введите размерность второй матрицы (строки столбцы): ";
	ReadSize(N2, M2);

	if (M1 != N2) {
		cout << "Матрицы невозможно перемножить" << endl;
		cout << "\n------------------------------------------------\n";
		delete[] Matrix1;
		return;
	}

	long long* Matrix2 = ReadMatrix(N2, M2);

	long long* Result = MultMatrix(Matrix1, Matrix2, N1, M1, M2);

	cout << "\n\nИтоговая матрица " << N1 << "x" << M2 << "\n";
	PrintMatrix(Result, N1, M2);
	cout << "\n------------------------------------------------\n";

	delete[] Matrix1;
	delete[] Matrix2;
	delete[] Result;
}

void StepMatrix() {
	int N, M;
	cout << "Введите размерность матрицы (строки столбцы): ";
	ReadSize(N, M);

	if (N != M) {
		cout << "Возвести в степень можно только квадратную матрицу" << endl;
		cout << "\n------------------------------------------------\n";
		return;
	}

	long long* matrix = ReadMatrix(N, M);

	int k;
	cout << "Введите неотрицательную степень: ";
	cin >> k;
	while (cin.fail() || k < 0) {
		string tmp;
		cin.clear();
		getline(cin, tmp);
		cout << "Степень должна быть неотрицательным целым числом. Повторите ввод: ";
		cin >> k;
	}

	long long* result = FastPow(matrix, k, N);

	cout << "\nИтоговая матрица\n";
	PrintMatrix(result, N, N);
	cout << "\n------------------------------------------------\n";

	delete[] matrix;
	delete[] result;
}

int main() {
	setlocale(LC_ALL, "Russian");
	while (true) {
		cout << "Выберите нужный режим\n\"1\" - Перемножение матриц\n\"2\" - Возведение матрицы в степень\n\"3\" - Остановка программы\n\nПротокол: ";

		string c;
		getline(cin, c);
		cout << endl;

		if (c == "1") {
			MultMatrix();
			getline(cin, c); // убираем остаток строки после cin >>
			continue;
		}
		if (c == "2") {
			StepMatrix();
			getline(cin, c);
			continue;
		}
		if (c == "3") {
			return 0;
		}
		cout << "Некорректные входные данные";
		cout << "\n------------------------------------------------\n";
	}
	return 0;
}
