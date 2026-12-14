#include <iostream>
#include <string>
#include <clocale>
#include "cluster.h"

using namespace std;

int main() {
    setlocale(LC_ALL, "Russian");
    SimulationParams p;
    cout << "Введите T (10..1000): ";cin >> p.T;
    cout << "Введите k (1..64): ";cin >> p.k;
    cout << "Введите S (5..50): ";cin >> p.S;
    cout << "Введите q (0..1]: ";cin >> p.q;
    p.minDur = 1;
    p.maxDur = 10;
    p.seed = 42;

    string err;
    if (!TClusterSimulator::ValidateParams(p, err)) {
        cout << "Ошибка параметров: " << err << endl;
        return 1;
    }

    TClusterSimulator sim(p);
    SimulationStats st = sim.Run();

    cout << "\n=== СТАТИСТИКА ===\n";
    cout << "Появилось задач:      " << st.appeared << "\n";
    cout << "Отказов (переполн.):  " << st.rejected << "\n";
    cout << "Выполнено задач:      " << st.completed << "\n";
    cout << "Осталось в очереди:   " << st.leftInQueue << "\n";
    cout << "Средняя загрузка (%): " << st.avgLoadPct << "\n";
    cout << "Тактов простоя:       " << st.idleTicks << "\n";
    return 0;
}