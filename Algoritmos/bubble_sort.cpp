#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <omp.h>

using namespace std;
using namespace std::chrono;

// Bubble Sort Secuencial
void bubbleSortSequential(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Bubble Sort Paralelo con OpenMP
void bubbleSortParallel(vector<int>& arr) {
    int n = arr.size();
    for (int i = 0; i < n; i++) {
        // Fase impar
        #pragma omp parallel for
        for (int j = 1; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
        
        // Fase par
        #pragma omp parallel for
        for (int j = 0; j < n - 1; j += 2) {
            if (arr[j] > arr[j + 1]) {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

// Función para generar datos aleatorios
vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 10000);
    
    for (int i = 0; i < size; i++) {
        arr[i] = dis(gen);
    }
    return arr;
}

// Función para verificar si está ordenado
bool isSorted(const vector<int>& arr) {
    for (size_t i = 1; i < arr.size(); i++) {
        if (arr[i - 1] > arr[i]) return false;
    }
    return true;
}

int main() {
    vector<int> sizes = {1000, 2000, 5000, 10000};
    
    cout << "=== BUBBLE SORT - ANÁLISIS DE RENDIMIENTO ===" << endl << endl;
    cout << "Número de hilos disponibles: " << omp_get_max_threads() << endl << endl;
    
    for (int size : sizes) {
        cout << "Tamaño del arreglo: " << size << endl;
        cout << string(50, '-') << endl;
        
        // Generar datos
        vector<int> original = generateRandomArray(size);
        
        // Versión Secuencial
        vector<int> arrSeq = original;
        auto startSeq = high_resolution_clock::now();
        bubbleSortSequential(arrSeq);
        auto endSeq = high_resolution_clock::now();
        duration<double> timeSeq = endSeq - startSeq;
        
        cout << "Secuencial - Tiempo: " << timeSeq.count() << " segundos" << endl;
        cout << "Verificación: " << (isSorted(arrSeq) ? "OK" : "ERROR") << endl;
        
        // Versión Paralela
        vector<int> arrPar = original;
        auto startPar = high_resolution_clock::now();
        bubbleSortParallel(arrPar);
        auto endPar = high_resolution_clock::now();
        duration<double> timePar = endPar - startPar;
        
        cout << "Paralelo - Tiempo: " << timePar.count() << " segundos" << endl;
        cout << "Verificación: " << (isSorted(arrPar) ? "OK" : "ERROR") << endl;
        
        // Calcular Speedup
        double speedup = timeSeq.count() / timePar.count();
        cout << "SPEEDUP: " << speedup << "x" << endl;
        cout << "Eficiencia: " << (speedup / omp_get_max_threads()) * 100 << "%" << endl;
        cout << endl;
    }
    
    return 0;
}
