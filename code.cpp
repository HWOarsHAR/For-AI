#include <iostream>
#include <string>

using namespace std;

// Базовый класс для работы с одномерным массивом
class OneDimensionalArray {
protected:
    double* elements;
    int length;

    void allocateMemory(int size);
    void copyData(const double* source, int size);
    void deallocateMemory();
    bool hasAscendingPairs() const;
    bool hasDescendingPairs() const;

public:
    OneDimensionalArray(const double* data, int size);
    virtual ~OneDimensionalArray();
    OneDimensionalArray(const OneDimensionalArray& other);
    OneDimensionalArray& operator=(const OneDimensionalArray& other);

    int determineOrderDirection() const;
    bool isAscendingOrdered() const;
    void printArray() const;
    void printOrderInfo() const;
    int getLength() const;
    double getElement(int index) const;
};

// Класс-наследник для работы с многомерными массивами
class MultiDimensionalArray : public OneDimensionalArray {
private:
    double** matrix2D;
    double*** matrix3D;
    int rowCount;
    int columnCount;
    int dimensionI;
    int dimensionJ;
    int dimensionK;
    int dimensionType; // 2 для 2D, 3 для 3D

    void allocateMatrix2D();
    void deallocateMatrix2D();
    void copyMatrix2DData(double** source);
    void allocateMatrix3D();
    void deallocateMatrix3D();
    void copyMatrix3DData(double*** source);

    double* extractRowFrom2D(int rowIndex) const;
    double* extractLineAlongI(int fixedJ, int fixedK) const;
    double* extractLineAlongJ(int fixedI, int fixedK) const;
    double* extractLineAlongK(int fixedI, int fixedJ) const;

    int countAscendingOrderedRows() const;
    int countUnorderedLinesAlongI() const;
    int countUnorderedLinesAlongJ() const;
    int countUnorderedLinesAlongK() const;
    string findDimensionWithMinUnorderedLines(int unorderedI, int unorderedJ, int unorderedK) const;

    void printMatrix2D() const;
    void printMatrix3D() const;
    void analyze2D() const;
    void analyze3D() const;

public:
    // Конструктор для 2D матрицы
    MultiDimensionalArray(double** data, int rows, int columns);

    // Конструктор для 3D матрицы
    MultiDimensionalArray(double*** data, int dimI, int dimJ, int dimK);

    virtual ~MultiDimensionalArray();

    void analyzeAndPrint() const;
};

// Функции ввода
OneDimensionalArray* inputOneDimensionalArray();
MultiDimensionalArray* inputTwoDimensionalMatrix();
MultiDimensionalArray* inputThreeDimensionalMatrix();

// ===== Реализация методов OneDimensionalArray =====

void OneDimensionalArray::allocateMemory(int size) {
    length = size;
    elements = new double[length];
}

void OneDimensionalArray::copyData(const double* source, int size) {
    for (int i = 0; i < size; i++) {
        elements[i] = source[i];
    }
}

void OneDimensionalArray::deallocateMemory() {
    if (elements != nullptr) {
        delete[] elements;
        elements = nullptr;
    }
}

bool OneDimensionalArray::hasAscendingPairs() const {
    for (int i = 0; i < length - 1; i++) {
        if (elements[i] < elements[i + 1]) {
            return true;
        }
    }
    return false;
}

bool OneDimensionalArray::hasDescendingPairs() const {
    for (int i = 0; i < length - 1; i++) {
        if (elements[i] > elements[i + 1]) {
            return true;
        }
    }
    return false;
}

OneDimensionalArray::OneDimensionalArray(const double* data, int size) {
    if (size <= 0) {
        cout << "Ошибка: размер массива должен быть положительным. Устанавливаю размер = 1" << endl;
        size = 1;
    }
    allocateMemory(size);
    copyData(data, size);
}

OneDimensionalArray::~OneDimensionalArray() {
    deallocateMemory();
}

OneDimensionalArray::OneDimensionalArray(const OneDimensionalArray& other) {
    allocateMemory(other.length);
    copyData(other.elements, other.length);
}
OneDimensionalArray& OneDimensionalArray::operator=(const OneDimensionalArray& other) {
    if (this != &other) {
        deallocateMemory();
        allocateMemory(other.length);
        copyData(other.elements, other.length);
    }
    return *this;
}

int OneDimensionalArray::determineOrderDirection() const {
    if (length <= 1) {
        return 1;
    }

    bool hasAscending = hasAscendingPairs();
    bool hasDescending = hasDescendingPairs();

    if (hasAscending && hasDescending) {
        return 0;
    }
    else if (hasAscending) {
        return 1;
    }
    else if (hasDescending) {
        return -1;
    }
    else {
        return 1;
    }
}

bool OneDimensionalArray::isAscendingOrdered() const {
    return determineOrderDirection() == 1;
}

void OneDimensionalArray::printArray() const {
    cout << "[";
    for (int i = 0; i < length; i++) {
        cout << elements[i];
        if (i < length - 1) cout << ", ";
    }
    cout << "]";
}

void OneDimensionalArray::printOrderInfo() const {
    cout << "Массив: ";
    printArray();
    cout << endl;

    int order = determineOrderDirection();
    cout << "Упорядоченность: ";

    if (order == 1) {
        cout << "по возрастанию" << endl;
    }
    else if (order == -1) {
        cout << "по убыванию" << endl;
    }
    else {
        cout << "не упорядочен" << endl;
    }
}

int OneDimensionalArray::getLength() const {
    return length;
}

double OneDimensionalArray::getElement(int index) const {
    if (index >= 0 && index < length) {
        return elements[index];
    }
    return 0;
}

// ===== Реализация методов MultiDimensionalArray =====

void MultiDimensionalArray::allocateMatrix2D() {
    matrix2D = new double* [rowCount];
    for (int i = 0; i < rowCount; i++) {
        matrix2D[i] = new double[columnCount];
    }
}

void MultiDimensionalArray::deallocateMatrix2D() {
    if (matrix2D != nullptr) {
        for (int i = 0; i < rowCount; i++) {
            delete[] matrix2D[i];
        }
        delete[] matrix2D;
        matrix2D = nullptr;
    }
}

void MultiDimensionalArray::copyMatrix2DData(double** source) {
    for (int i = 0; i < rowCount; i++) {
        for (int j = 0; j < columnCount; j++) {
            matrix2D[i][j] = source[i][j];
        }
    }
}

void MultiDimensionalArray::allocateMatrix3D() {
    matrix3D = new double** [dimensionI];
    for (int i = 0; i < dimensionI; i++) {
        matrix3D[i] = new double* [dimensionJ];
        for (int j = 0; j < dimensionJ; j++) {
            matrix3D[i][j] = new double[dimensionK];
        }
    }
}

void MultiDimensionalArray::deallocateMatrix3D() {
    if (matrix3D != nullptr) {
        for (int i = 0; i < dimensionI; i++) {
            for (int j = 0; j < dimensionJ; j++) {
                delete[] matrix3D[i][j];
            }
            delete[] matrix3D[i];
        }
        delete[] matrix3D;
        matrix3D = nullptr;
    }
}

void MultiDimensionalArray::copyMatrix3DData(double*** source) {
    for (int i = 0; i < dimensionI; i++) {
        for (int j = 0; j < dimensionJ; j++) {
            for (int k = 0; k < dimensionK; k++) {
                matrix3D[i][j][k] = source[i][j][k];
            }
        }
    }
}

double* MultiDimensionalArray::extractRowFrom2D(int rowIndex) const {
    double* row = new double[columnCount];
    for (int j = 0; j < columnCount; j++) {
        row[j] = matrix2D[rowIndex][j];
    }
    return row;
}

double* MultiDimensionalArray::extractLineAlongI(int fixedJ, int fixedK) const {
    double* line = new double[dimensionI];
    for (int i = 0; i < dimensionI; i++) {
        line[i] = matrix3D[i][fixedJ][fixedK];
    }
    return line;
}

double* MultiDimensionalArray::extractLineAlongJ(int fixedI, int fixedK) const {
    double* line = new double[dimensionJ];
    for (int j = 0; j < dimensionJ; j++) {
        line[j] = matrix3D[fixedI][j][fixedK];
    }
    return line;
}
double* MultiDimensionalArray::extractLineAlongK(int fixedI, int fixedJ) const {
    double* line = new double[dimensionK];
    for (int k = 0; k < dimensionK; k++) {
        line[k] = matrix3D[fixedI][fixedJ][k];
    }
    return line;
}

int MultiDimensionalArray::countAscendingOrderedRows() const {
    int count = 0;

    for (int i = 0; i < rowCount; i++) {
        double* currentRow = extractRowFrom2D(i);
        OneDimensionalArray rowArray(currentRow, columnCount);

        if (rowArray.isAscendingOrdered()) {
            count++;
        }

        delete[] currentRow;
    }

    return count;
}

int MultiDimensionalArray::countUnorderedLinesAlongI() const {
    int unorderedCount = 0;

    for (int j = 0; j < dimensionJ; j++) {
        for (int k = 0; k < dimensionK; k++) {
            double* line = extractLineAlongI(j, k);
            OneDimensionalArray lineArray(line, dimensionI);

            if (lineArray.determineOrderDirection() == 0) {
                unorderedCount++;
            }

            delete[] line;
        }
    }

    return unorderedCount;
}

int MultiDimensionalArray::countUnorderedLinesAlongJ() const {
    int unorderedCount = 0;

    for (int i = 0; i < dimensionI; i++) {
        for (int k = 0; k < dimensionK; k++) {
            double* line = extractLineAlongJ(i, k);
            OneDimensionalArray lineArray(line, dimensionJ);

            if (lineArray.determineOrderDirection() == 0) {
                unorderedCount++;
            }

            delete[] line;
        }
    }

    return unorderedCount;
}

int MultiDimensionalArray::countUnorderedLinesAlongK() const {
    int unorderedCount = 0;

    for (int i = 0; i < dimensionI; i++) {
        for (int j = 0; j < dimensionJ; j++) {
            double* line = extractLineAlongK(i, j);
            OneDimensionalArray lineArray(line, dimensionK);

            if (lineArray.determineOrderDirection() == 0) {
                unorderedCount++;
            }

            delete[] line;
        }
    }

    return unorderedCount;
}

string MultiDimensionalArray::findDimensionWithMinUnorderedLines(int unorderedI, int unorderedJ, int unorderedK) const {
    int minUnordered = unorderedI;
    string result = "i";

    if (unorderedJ < minUnordered) {
        minUnordered = unorderedJ;
        result = "j";
    }
    if (unorderedK < minUnordered) {
        result = "k";
    }

    return result;
}

void MultiDimensionalArray::printMatrix2D() const {
    cout << "Матрица " << rowCount << "x" << columnCount << ":" << endl;
    for (int i = 0; i < rowCount; i++) {
        cout << "  ";
        for (int j = 0; j < columnCount; j++) {
            cout << matrix2D[i][j];
            if (j < columnCount - 1) cout << " ";
        }
        cout << endl;
    }
}

void MultiDimensionalArray::printMatrix3D() const {
    cout << "Трехмерная матрица " << dimensionI << "x" << dimensionJ << "x" << dimensionK << endl;
}

void MultiDimensionalArray::analyze2D() const {
    printMatrix2D();
    int ascendingRows = countAscendingOrderedRows();
    cout << "\nКоличество строк, упорядоченных по возрастанию: " << ascendingRows << endl;
}

void MultiDimensionalArray::analyze3D() const {
    printMatrix3D();

    int unorderedI = countUnorderedLinesAlongI();
    int unorderedJ = countUnorderedLinesAlongJ();
    int unorderedK = countUnorderedLinesAlongK();

    cout << "\nСтатистика по измерениям:" << endl;
    cout << "Измерение i: " << unorderedI << " неупорядоченных линий" << endl;
    cout << "Измерение j: " << unorderedJ << " неупорядоченных линий" << endl;
    cout << "Измерение k: " << unorderedK << " неупорядоченных линий" << endl;

    string bestDimension = findDimensionWithMinUnorderedLines(unorderedI, unorderedJ, unorderedK);
    cout << "\nИзмерение с наименьшим количеством неупорядоченных линий: " << bestDimension << endl;
}
MultiDimensionalArray::MultiDimensionalArray(double** data, int rows, int columns)
    : OneDimensionalArray(nullptr, 0) {

    if (rows <= 0 || columns <= 0) {
        cout << "Ошибка: размеры матрицы должны быть положительными" << endl;
        rows = columns = 1;
    }

    dimensionType = 2;
    rowCount = rows;
    columnCount = columns;
    matrix2D = nullptr;
    matrix3D = nullptr;
    dimensionI = dimensionJ = dimensionK = 0;

    allocateMatrix2D();
    copyMatrix2DData(data);
}

MultiDimensionalArray::MultiDimensionalArray(double*** data, int dimI, int dimJ, int dimK)
    : OneDimensionalArray(nullptr, 0) {

    if (dimI <= 0 || dimJ <= 0 || dimK <= 0) {
        cout << "Ошибка: размеры матрицы должны быть положительными" << endl;
        dimI = dimJ = dimK = 1;
    }

    dimensionType = 3;
    dimensionI = dimI;
    dimensionJ = dimJ;
    dimensionK = dimK;
    matrix2D = nullptr;
    matrix3D = nullptr;
    rowCount = columnCount = 0;

    allocateMatrix3D();
    copyMatrix3DData(data);
}

MultiDimensionalArray::~MultiDimensionalArray() {
    if (dimensionType == 2) {
        deallocateMatrix2D();
    }
    else if (dimensionType == 3) {
        deallocateMatrix3D();
    }
}

void MultiDimensionalArray::analyzeAndPrint() const {
    if (dimensionType == 2) {
        analyze2D();
    }
    else if (dimensionType == 3) {
        analyze3D();
    }
}

// ===== Функции ввода =====

OneDimensionalArray* inputOneDimensionalArray() {
    int size;
    cout << "Введите размер массива: ";
    cin >> size;

    if (size <= 0) {
        cout << "Некорректный размер! Устанавливаю размер = 1" << endl;
        size = 1;
    }

    double* data = new double[size];
    cout << "Введите " << size << " элементов массива:" << endl;
    for (int i = 0; i < size; i++) {
        cout << "Элемент [" << i << "]: ";
        cin >> data[i];
    }

    OneDimensionalArray* array = new OneDimensionalArray(data, size);
    delete[] data;

    return array;
}

MultiDimensionalArray* inputTwoDimensionalMatrix() {
    int rows, columns;
    cout << "Введите количество строк: ";
    cin >> rows;
    cout << "Введите количество столбцов: ";
    cin >> columns;

    if (rows <= 0 || columns <= 0) {
        cout << "Некорректные размеры! Устанавливаю 2x2" << endl;
        rows = columns = 2;
    }

    double** data = new double* [rows];
    for (int i = 0; i < rows; i++) {
        data[i] = new double[columns];
    }

    cout << "Введите элементы матрицы " << rows << "x" << columns << ":" << endl;
    for (int i = 0; i < rows; i++) {
        cout << "Строка " << i << ":" << endl;
        for (int j = 0; j < columns; j++) {
            cout << "  [" << i << "][" << j << "]: ";
            cin >> data[i][j];
        }
    }

    MultiDimensionalArray* matrix = new MultiDimensionalArray(data, rows, columns);

    for (int i = 0; i < rows; i++) {
        delete[] data[i];
    }
    delete[] data;

    return matrix;
}

MultiDimensionalArray* inputThreeDimensionalMatrix() {
    int dimI, dimJ, dimK;
    cout << "Введите размер по измерению i: ";
    cin >> dimI;
    cout << "Введите размер по измерению j: ";
    cin >> dimJ;
    cout << "Введите размер по измерению k: ";
    cin >> dimK;

    if (dimI <= 0 || dimJ <= 0 || dimK <= 0) {
        cout << "Некорректные размеры! Устанавливаю 2x2x2" << endl;
        dimI = dimJ = dimK = 2;
    }

    // ИСПРАВЛЕНО: правильное выделение памяти для трехмерного массива
    double*** data = new double**[dimI];
    for (int i = 0; i < dimI; i++) {
        data[i] = new double* [dimJ];
        for (int j = 0; j < dimJ; j++) {
            data[i][j] = new double[dimK];
        }
    }

    cout << "Введите элементы матрицы " << dimI << "x" << dimJ << "x" << dimK << ":" << endl;
    for (int i = 0; i < dimI; i++) {
        cout << "\nСлой i=" << i << ":" << endl;
        for (int j = 0; j < dimJ; j++) {
            cout << "  Строка j=" << j << ":" << endl;
            for (int k = 0; k < dimK; k++) {
                cout << "    [" << i << "][" << j << "][" << k << "]: ";
                cin >> data[i][j][k];
            }
        }
    }

    MultiDimensionalArray* matrix = new MultiDimensionalArray(data, dimI, dimJ, dimK);

    // ИСПРАВЛЕНО: правильное освобождение памяти
    for (int i = 0; i < dimI; i++) {
        for (int j = 0; j < dimJ; j++) {
            delete[] data[i][j];
        }
        delete[] data[i];
    }
    delete[] data;

    return matrix;
}

int main() {
    setlocale(LC_ALL, "Russian");

    int choice;
    cout << "Выберите режим работы:" << endl;
    cout << "1 - Работа с одномерным массивом" << endl;
    cout << "2 - Работа с двумерной матрицей" << endl;
    cout << "3 - Работа с трехмерной матрицей" << endl;
    cout << "Ваш выбор: ";
    cin >> choice;

    if (choice == 1) {
        OneDimensionalArray* array = inputOneDimensionalArray();
        cout << "\n=== Результат анализа ===" << endl;
        array->printOrderInfo();
        delete array;
    }
    else if (choice == 2) {
        MultiDimensionalArray* matrix = inputTwoDimensionalMatrix();
        cout << "\n=== Результат анализа ===" << endl;
        matrix->analyzeAndPrint();
        delete matrix;
    }
    else if (choice == 3) {
        MultiDimensionalArray* matrix = inputThreeDimensionalMatrix();
        cout << "\n=== Результат анализа ===" << endl;
        matrix->analyzeAndPrint();
        delete matrix;
    }
    else {
        cout << "Некорректный выбор!" << endl;
    }

    return 0;
}
