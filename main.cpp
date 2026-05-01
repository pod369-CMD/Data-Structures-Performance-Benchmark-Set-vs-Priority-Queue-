#include <QCoreApplication>
#include <QVector>
#include <QElapsedTimer>
#include <QRandomGenerator>
#include <QTextStream>
#include <set>
#include <queue>
#include <algorithm>

const int DATA_SIZE = 100000;
const int TEST_SIZE = 10000;

//основные данные, тестовые числа, название теста и поток вывода
void runBenchmarks(const QVector<int>& data, const QVector<int>& testElements, const QString& dataType, QTextStream& cout)
{
    cout << dataType << " vector " << Qt::endl;
    QElapsedTimer timer;

    // 1. Заполнение std::set
    std::set<int> bst;
    timer.start();
    for (int i = 0; i < data.size(); ++i) {
        bst.insert(data[i]);
    }
    cout << "Time to fill set: " << timer.elapsed() << " ms" << Qt::endl;

    // 2. Заполнение Priority Queue
    std::priority_queue<int> pq;
    timer.start();
    for (int i = 0; i < data.size(); ++i) {
        pq.push(data[i]);
    }
    cout << "Time to fill Priority Queue: " << timer.elapsed() << " ms" << Qt::endl;

    // 3. Поиск 10 000 элементов в std::set
    timer.start();
    int foundCount = 0; // Счетчик найденных чисел
    for (int i = 0; i < testElements.size(); ++i) {
        if (bst.find(testElements[i]) != bst.end()) {
            foundCount++;
        }
    }
    cout << "Time to search " << TEST_SIZE << " elements in std::set " << timer.elapsed() << " ms" << Qt::endl;
    cout << "Elements found: " << foundCount << Qt::endl;

    // 4. Вставка и удаление (push/pop) 10 000 элементов в Priority Queue
    timer.start();
    for (int i = 0; i < testElements.size(); ++i) {
        pq.push(testElements[i]); //max сверху
        pq.pop();                 // Удаление верхнего max элемента
    }
    cout << "Time to push/pop " << TEST_SIZE << " elements in Priority Queue: " << timer.elapsed() << " ms" << Qt::endl;
}

int main(int argc, char *argv[])
{
    QCoreApplication a(argc, argv);
    QTextStream cout(stdout);

    // 1. Генерация исходных данных
    QVector<int> unsortedData(DATA_SIZE);
    for (int i = 0; i < DATA_SIZE; ++i) {
        unsortedData[i] = QRandomGenerator::global()->bounded(1, 1000000);
    }

    // Генерация 10 000 случайных элементов для тестирования поиска и вставки
    QVector<int> testElements(TEST_SIZE);
    for (int i = 0; i < TEST_SIZE; ++i) {
        testElements[i] = QRandomGenerator::global()->bounded(1, 1000000);
    }

    // Создание отсортированной копии вектора
    QVector<int> sortedData = unsortedData;
    std::sort(sortedData.begin(), sortedData.end());

    // 2. Запуск замеров для НЕОТСОРТИРОВАННОГО вектора
    runBenchmarks(unsortedData, testElements, "UNSORTED", cout);

    // 3. Запуск замеров для ОТСОРТИРОВАННОГО вектора
    runBenchmarks(sortedData, testElements, "SORTED", cout);

    return 0;
}
