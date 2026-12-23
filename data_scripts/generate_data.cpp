// Synthetic driver data: data/drivers_<n>.csv (id,distance_km,available)
// Run from the project root (the data folder must exist).
#include <fstream>
#include <iostream>
#include <random>
#include <string>
#include <utility>
using namespace std;

int main() {
    mt19937 rng(42);                       // fixed seed: same data every time
    for (int n : {10000, 25000, 50000, 100000}) {
        int* ids = new int[n];
        for (int i = 0; i < n; i++) ids[i] = i + 1;
        for (int i = n - 1; i > 0; i--)    // shuffle so the BST does not degenerate
            swap(ids[i], ids[rng() % (i + 1)]);

        string path = "data/drivers_" + to_string(n) + ".csv";
        ofstream out(path);
        if (!out) {
            cerr << "Cannot write " << path << ". Create the data folder first.\n";
            delete[] ids;
            return 1;
        }
        out << "id,distance_km,available\n";
        for (int i = 0; i < n; i++) {
            double km = 0.5 + (rng() % 49500) / 1000.0;
            int available = rng() % 100 < 80;
            out << ids[i] << ',' << km << ',' << available << '\n';
        }
        delete[] ids;
        cout << "wrote " << path << '\n';
    }
}
