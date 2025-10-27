#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <omp.h>

using namespace std;
using namespace std::chrono;

// Quick Sort Secuencial
int partitionSequential(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortSequential(vector<int>& arr, int low, int high) {
    if (low < high) {
        int pi = partitionSequential(arr, low, high);
        quickSortSequential(arr, low, pi - 1);
        quickSortSequential(arr, pi + 1, high);
    }
}

// Quick Sort Paralelo con OpenMP
int partitionParallel(vector<int>& arr, int low, int high) {
    int pivot = arr[high];
    int i = low - 1;
    
    for (int j = low; j < high; j++) {
        if (arr[j] <= pivot) {
            i++;
            swap(arr[i], arr[j]);
        }
    }
    swap(arr[i + 1], arr[high]);
    return i + 1;
}

void quickSortParallel(vector<int>& arr, int low, int high, int depth = 0) {
    if (low < high) {
        int pi = partitionParallel(arr, low, high);
        
        // Paralelizar solo hasta cierta profundidad para evitar overhead
        if (depth < 4) {
            #pragma omp parallel sections
            {
                #pragma omp section
                quickSortParallel(arr, low, pi - 1, depth + 1);
                
                #pragma omp section
                quickSortParallel(arr, pi + 1, high, depth + 1);
            }
        } else {
            // Después de cierta profundidad, usar versión secuencial
            quickSortSequential(arr, low, pi - 1);
            quickSortSequential(arr, pi + 1, high);
        }
    }
}

// Función para generar datos aleatorios
vector<int> generateRandomArray(int size) {
    vector<int> arr(size);
    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> dis(1, 100000);
    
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
    vector<int> sizes = {10000, 50000, 100000, 500000};
    
    cout << "=== QUICK SORT - ANÁLISIS DE RENDIMIENTO ===" << endl << endl;
    cout << "Número de hilos disponibles: " << omp_get_max_threads() << endl << endl;
    
    for (int size : sizes) {
        cout << "Tamaño del arreglo: " << size << endl;
        cout << string(50, '-') << endl;
        
        // Generar datos
        vector<int> original = generateRandomArray(size);
        
        // Versión Secuencial
        vector<int> arrSeq = original;
        auto startSeq = high_resolution_clock::now();
        quickSortSequential(arrSeq, 0, arrSeq.size() - 1);
        auto endSeq = high_resolution_clock::now();
        duration<double> timeSeq = endSeq - startSeq;
        
        cout << "Secuencial - Tiempo: " << timeSeq.count() << " segundos" << endl;
        cout << "Verificación: " << (isSorted(arrSeq) ? "OK" : "ERROR") << endl;
        
        // Versión Paralela
        vector<int> arrPar = original;
        auto startPar = high_resolution_clock::now();
        quickSortParallel(arrPar, 0, arrPar.size() - 1);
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
