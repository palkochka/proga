#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <cmath>
#include <cstdlib>
#include <clocale>
#include <climits> 
#include <utility> 

using namespace std;

// Пути к файлам (при необходимости поменяйте)
const string INPUT_PATH = "C:\\cursovaya\\test.txt";     // откуда читаем матрицу
const string OUTPUT_PATH = "C:\\cursovaya\\result.txt";  // куда записываем матрицы

// ------------------- ПРОВЕРКА ЧИСЕЛ -------------------

// Проверяет, что строка помещается в long long (учитывает и отрицательные числа).
// Вызывать только для строк, прошедших IsCorrectNumber.
bool IsInt64(const string& word) {
	try {
		stoll(word);          // бросает out_of_range при переполнении
		return true;
	}
	catch (...) {             // out_of_range или invalid_argument
		return false;
	}
}

// Проверяет, что строка - корректное целое число:
// допустим один минус в начале, нет ведущих нулей ("007"), нет "-0", только цифры.
bool IsCorrectNumber(const string& s) {
	if (s.empty()) return false;

	size_t i = (s[0] == '-') ? 1 : 0;                 // позиция первой цифры
	if (i == s.size()) return false;                  // строка состоит только из "-"

	if (s[i] == '0' && (s.size() > i + 1 || i == 1))  // "007" и "-0" запрещены, "0" допустим
		return false;

	for (size_t j = i; j < s.size(); ++j)
		if (s[j] < '0' || s[j] > '9') return false;   // любой посторонний символ (в т.ч. второй минус)

	return true;
}

// ------------------- СЛУЖЕБНЫЕ ФУНКЦИИ -------------------

// Выводит текст ошибки по её коду
void ERROR(int err) {
	cout << "Ошибка чтения данных: ";
	if (err == 1) cout << "Некорректные входные данные";
	if (err == 2) cout << "Нарушена размерность матрицы";
	if (err == 3) cout << "Переполнение целочисленного типа";
	if (err == 4) cout << "Не удалось открыть файл";
	if (err == 5) cout << "Файл пустой";
}

// Ожидание нажатия Enter (первый get забирает остаток предыдущего ввода)
void Enter() {
	cout << "\n\nНажмите Enter для продолжения";
	cin.get(); cin.get();
}

// Очистка экрана с учётом платформы
void clearScreen() {
#ifdef _WIN32
	system("cls");
#else
	system("clear");
#endif
}

// Освобождение памяти матрицы N x N; после очистки указатель обнуляется, а N = 0,
// поэтому повторный вызов безопасен
void CleanMatrix(long long**& Matrix, int& N) {
	for (int i = 0; i < N; ++i) delete[] Matrix[i];
	delete[] Matrix;
	Matrix = nullptr;
	N = 0;
}

// Создаёт матрицу N x N, заполненную нулями
long long** MakeMatrix(int N) {
	long long** NewMatrix = new long long* [N];
	for (int i = 0; i < N; ++i)
		NewMatrix[i] = new long long[N]();   // () - зануление
	return NewMatrix;
}

// --------------- РЕЖИМ 1: просмотр матриц ---------------

// Печатает матрицу; k - номер матрицы (0 = A, 1 = B, 2 = C)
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

// Показывает все три матрицы
void GetInfo(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	clearScreen();

	print(A, a, 0);
	print(B, b, 1);
	print(C, c, 2);

	Enter();
}

// --------------- РЕЖИМ 2: ввод матрицы ---------------

// Консольный ввод: запрашивает размерность и элементы.
// Новая матрица заменяет старую только после полного ввода.
void ReadFromConsole(long long**& Matrix, int& N) {
	int n = 0;

	// Ввод размерности (повторяем, пока не введут положительное число)
	while (true) {
		clearScreen();
		cout << "Введите размерность (от 1 до 999): ";

		string s;
		cin >> s;

		// s.size() <= 3 гарантирует, что stoi не переполнится
		if (IsCorrectNumber(s) && s.size() <= 3 && stoi(s) > 0) {
			n = stoi(s);
			break;
		}

		cout << "\n\nОшибка, размерность матрицы должна быть положительным целым числом";
		Enter();
	}

	cout << "\nВведите содержимое\n\n";
	long long** tmp = MakeMatrix(n);

	for (int i = 0; i < n; ++i) {
		for (int j = 0; j < n; ++j) {
			string num;

			// Просим ввести элемент заново, пока он не станет корректным
			while (true) {
				cin >> num;
				if (IsCorrectNumber(num) && IsInt64(num)) break;
				cout << "Некорректное число, повторите ввод: ";
			}
			tmp[i][j] = stoll(num);
		}
	}

	// Ввод успешен - заменяем старую матрицу новой
	CleanMatrix(Matrix, N);
	Matrix = tmp;
	N = n;
}

// Файловый ввод: размерность определяется автоматически по количеству чисел.
// Возвращает true при успехе. При ошибке старая матрица остаётся нетронутой.
bool ReadFromFile(long long**& Matrix, int& N) {
	ifstream fin(INPUT_PATH);
	if (!fin.is_open()) {
		ERROR(4);
		return false;
	}

	// Первый проход: считаем общее количество чисел в файле
	int size = 0;
	string word;
	while (fin >> word) ++size;

	if (size == 0) {
		ERROR(5);
		return false;
	}

	// Количество чисел должно быть полным квадратом (n * n)
	int n = static_cast<int>(round(sqrt(static_cast<double>(size))));
	if (n * n != size) {
		ERROR(2);
		return false;
	}

	// Второй проход: возвращаемся в начало (сначала clear, потом seekg)
	fin.clear();
	fin.seekg(0, ios::beg);

	long long** tmp = MakeMatrix(n);
	int row = 0;       // сколько строк матрицы уже заполнено
	int err = -1;      // -1 - ошибок нет
	string line;

	while (err == -1 && getline(fin, line)) {
		// Разбиваем строку на слова (пробелы, табы и '\r' считаются разделителями)
		istringstream iss(line);
		string arr[101] = {};
		int k = 0;
		while (iss >> word) {
			if (k >= 101) { err = 2; break; }
			arr[k++] = word;
		}
		if (err != -1) break;

		if (k == 0) continue;   // пропускаем пустые строки

		// Сначала проверяем сами числа
		for (int j = 0; j < k; ++j) {
			if (!IsCorrectNumber(arr[j])) { err = 1; break; }
			if (!IsInt64(arr[j])) { err = 3; break; }
		}
		if (err != -1) break;

		// Затем проверяем размерность: в строке ровно n чисел и строк не больше n
		if (k != n || row >= n) {
			err = 2;
			break;
		}

		for (int j = 0; j < n; ++j)
			tmp[row][j] = stoll(arr[j]);
		++row;
	}

	if (err == -1 && row != n) err = 2;   // строк оказалось меньше, чем нужно

	fin.close();

	if (err != -1) {
		ERROR(err);
		CleanMatrix(tmp, n);   // выбрасываем недозаполненную матрицу
		return false;
	}

	// Успех - заменяем старую матрицу новой
	CleanMatrix(Matrix, N);
	Matrix = tmp;
	N = n;
	return true;
}

// Меню выбора способа ввода для одной матрицы
void GetMatrix(long long**& Matrix, int& N) {
	while (true) {
		clearScreen();

		cout << "Выберите режим ввода матрицы\n";
		cout << "(1)  -  консольный ввод\n";
		cout << "(2)  -  файловый ввод\n";

		string str;
		cin >> str;

		if (str == "1") {
			ReadFromConsole(Matrix, N);
			break;
		}
		if (str == "2") {
			if (ReadFromFile(Matrix, N))
				cout << "Матрица успешно считана из файла";

			Enter();   // при ошибке просто возвращаемся в главное меню
			break;
		}
	}
}

// Выбор матрицы (A, B или C), которую нужно перезаписать
void test2(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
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

// --------------- РЕЖИМ 3: запись в файл ---------------

// Записывает одну матрицу в открытый файловый поток; k - номер матрицы (0 = A, 1 = B, 2 = C)
void WriteMatrix(ofstream& fout, long long**& Matrix, int N, int k) {
	if (N == 0) {
		fout << "Матрица " << char('A' + k) << " пустая\n\n";
		return;
	}

	fout << "Содержимое матрицы " << char('A' + k) << ":\n";
	for (int i = 0; i < N; ++i) {
		for (int j = 0; j < N; ++j)
			fout << Matrix[i][j] << "   ";
		fout << endl;
	}
	fout << "\n";
}

// Записывает все три матрицы в файл
void test3(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	ofstream fout(OUTPUT_PATH);
	if (!fout.is_open()) {
		cout << "Ошибка, не удалось открыть файл для записи (проверьте, что папка существует)";
		Enter();
		return;
	}

	WriteMatrix(fout, A, a, 0);
	WriteMatrix(fout, B, b, 1);
	WriteMatrix(fout, C, c, 2);
	fout.close();

	cout << "Матрицы записаны в файл " << OUTPUT_PATH;
	Enter();
}

// --------------- РЕЖИМ 4: определитель ---------------
// Умножение с проверкой переполнения. Возвращает false, если a * b не помещается в long long.
bool MulOk(long long a, long long b, long long& r) {
	if (a == 0 || b == 0) { r = 0; return true; }
	if (a == -1) { if (b == LLONG_MIN) return false; r = -b; return true; }
	if (b == -1) { if (a == LLONG_MIN) return false; r = -a; return true; }

	if (a > 0) {
		if (b > 0) { if (a > LLONG_MAX / b) return false; }
		else { if (b < LLONG_MIN / a) return false; }
	}
	else {
		if (b > 0) { if (a < LLONG_MIN / b) return false; }
		else { if (a < LLONG_MAX / b) return false; }
	}
	r = a * b;
	return true;
}

// Вычитание с проверкой переполнения. Возвращает false, если a - b не помещается в long long.
bool SubOk(long long a, long long b, long long& r) {
	if (b > 0 && a < LLONG_MIN + b) return false;
	if (b < 0 && a > LLONG_MAX + b) return false;
	r = a - b;
	return true;
}

// Метод Барейса: определитель без дробей (все деления точные).
// Работает на копии матрицы. Возвращает false при переполнении long long,
// иначе true, а определитель записывает в result.
bool detBareiss(long long** Matrix, int N, long long& result) {
	// Копия матрицы, чтобы не портить данные пользователя
	long long** arr = new long long* [N];
	for (int i = 0; i < N; ++i) {
		arr[i] = new long long[N];
		for (int j = 0; j < N; ++j)
			arr[i][j] = Matrix[i][j];
	}

	long long prev = 1;   // предыдущий ведущий элемент
	int sign = 1;         // знак меняется при каждой перестановке строк
	bool ok = true;       // false, если случилось переполнение
	bool zero = false;    // true, если найден нулевой столбец (определитель 0)

	for (int k = 0; k < N - 1 && ok && !zero; ++k) {
		// Если на диагонали 0, ищем строку ниже с ненулевым элементом в этом столбце
		if (arr[k][k] == 0) {
			int s = -1;
			for (int i = k + 1; i < N; ++i)
				if (arr[i][k] != 0) { s = i; break; }

			if (s == -1) { zero = true; break; }   // столбец нулевой

			swap(arr[k], arr[s]);                  // меняем местами строки копии
			sign = -sign;
		}

		// Основной шаг: arr[i][j] = (arr[i][j]*arr[k][k] - arr[i][k]*arr[k][j]) / prev
		for (int i = k + 1; i < N && ok; ++i) {
			for (int j = k + 1; j < N; ++j) {
				long long p1, p2, diff;
				if (!MulOk(arr[i][j], arr[k][k], p1) ||
					!MulOk(arr[i][k], arr[k][j], p2) ||
					!SubOk(p1, p2, diff) ||
					(diff == LLONG_MIN && prev == -1)) {   // LLONG_MIN / -1 тоже переполнение
					ok = false;
					break;
				}
				arr[i][j] = diff / prev;
			}
		}
		prev = arr[k][k];
	}

	// Итог: последний диагональный элемент с учётом знака перестановок
	if (ok) {
		if (zero) result = 0;
		else if (sign == -1 && arr[N - 1][N - 1] == LLONG_MIN) ok = false;
		else result = sign * arr[N - 1][N - 1];
	}

	// Освобождаем копию
	for (int i = 0; i < N; ++i) delete[] arr[i];
	delete[] arr;

	return ok;
}

// Вычисление определителя матрицы N x N.
// Возвращает true и записывает определитель в result, либо false и печатает причину ошибки.
bool det(long long** Matrix, int N, long long& result) {
	if (N == 0) {
		cout << "ОШИБКА, матрица пустая";
		return false;
	}
	if (!detBareiss(Matrix, N, result)) {
		cout << "ОШИБКА, переполнение long long при вычислении определителя";
		return false;
	}
	return true;
}

// Выбор матрицы и вывод её определителя
void test4(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	while (true) {
		clearScreen();
		cout << "Для какой матрицы найти определитель? (A / B / C)\n\n";

		string Matrix;
		cin >> Matrix;

		long long result;
		if (Matrix == "A") {
			if (det(A, a, result)) cout << "Определитель матрицы A равен: " << result;
			break;
		}
		if (Matrix == "B") {
			if (det(B, b, result)) cout << "Определитель матрицы B равен: " << result;
			break;
		}
		if (Matrix == "C") {
			if (det(C, c, result)) cout << "Определитель матрицы C равен: " << result;
			break;
		}
	}
	Enter();   // чтобы результат не пропал при очистке экрана
}

// --------------- РЕЖИМ 5: индивидуальное задание ---------------

// Выводит номера строк матрицы C, в которых каждый элемент
// больше суммы соответствующих элементов матриц A и B
void test5(long long**& A, int& a, long long**& B, int& b, long long**& C, int& c) {
	// Все три матрицы должны быть заполнены
	if ((a == 0) || (b == 0) || (c == 0)) {
		cout << "Ошибка, не все матрицы заполнены";

		Enter();
		return;
	}

	// Если размеры разные, сравниваем только общую часть (минимальный размер)
	int N = a;
	if (N > b) N = b;
	if (N > c) N = c;

	cout << "\nРезультат (номера строк с 1): ";
	bool found = false;   // нашлась ли хоть одна подходящая строка

	for (int i = 0; i < N; ++i) {
		bool flag = true;   // true, пока все элементы строки подходят

		for (int j = 0; j < N; ++j)
			if (C[i][j] <= (A[i][j] + B[i][j])) { flag = false; break; }

		if (flag) {
			cout << i + 1 << " ";
			found = true;
		}
	}

	if (!found) cout << "таких строк нет";
	Enter();
}

// ---------------------------------------------

int main() {
	setlocale(LC_ALL, "Russian");   // русский текст в консоли

	// Начальные "пустые" матрицы (размер 0)
	long long** A = new long long* [1];
	long long** B = new long long* [1];
	long long** C = new long long* [1];
	int a = 0, b = 0, c = 0;       // размерности матриц

	// Главный цикл меню: работает, пока не выбран пункт 0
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

		if (str == "1") GetInfo(A, a, B, b, C, c);
		if (str == "2") test2(A, a, B, b, C, c);
		if (str == "3") test3(A, a, B, b, C, c);
		if (str == "4") test4(A, a, B, b, C, c);
		if (str == "5") test5(A, a, B, b, C, c);  
		if (str == "0") break;

		clearScreen();
	}

	// Освобождаем память перед выходом
	CleanMatrix(A, a);
	CleanMatrix(B, b);
	CleanMatrix(C, c);
	return 0;
}