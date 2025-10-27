#include <iostream>
#include <vector>
#include <chrono>
#include <random>
#include <omp.h>

using namespace std;
using namespace std::chrono;

// Función merge para combinar dos subarreglos
void merge(vector<int>& arr, int left, int mid, int right) {
    int n1 = mid - left + 1;
    int n2 = right - mid;
    
    vector<int> L(n1);
    vector<int> R(n2);
    
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];
    
    int i = 0, j = 0, k = left;
    
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        k++;
    }
    
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }
    
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }
}

// Merge Sort Secuencial
void mergeSortSequential(vector<int>& arr, int left, int right) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        mergeSortSequential(arr, left, mid);
        mergeSortSequential(arr, mid + 1, right);
        
        merge(arr, left, mid, right);
    }
}

// Merge Sort Paralelo con OpenMP
void mergeSortParallel(vector<int>& arr, int left, int right, int depth = 0) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        
        // Paralelizar solo hasta cierta profundidad
        if (depth < 4) {
            #pragma omp parallel sections
            {
                #pragma omp section
                mergeSortParallel(arr, left, mid, depth + 1);
                
                #pragma omp section
                mergeSortParallel(arr, mid + 1, right, depth + 1);
            }
        } else {
            // Después de cierta profundidad, usar versión secuencial
            mergeSortSequential(arr, left, mid);
            mergeSortSequential(arr, mid + 1, right);
        }
        
        merge(arr, left, mid, right);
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
    
    cout << "=== MERGE SORT - ANÁLISIS DE RENDIMIENTO ===" << endl << endl;
    cout << "Número de hilos disponibles: " << omp_get_max_threads() << endl << endl;
    
    for (int size : sizes) {
        cout << "Tamaño del arreglo: " << size << endl;
        cout << string(50, '-') << endl;
        
        // Generar datos
        vector<int> original = generateRandomArray(size);
        
        // Versión Secuencial
        vector<int> arrSeq = original;
        auto startSeq = high_resolution_clock::now();
        mergeSortSequential(arrSeq, 0, arrSeq.size() - 1);
        auto endSeq = high_resolution_clock::now();
        duration<double> timeSeq = endSeq - startSeq;
        
        cout << "Secuencial - Tiempo: " << timeSeq.count() << " segundos" << endl;
        cout << "Verificación: " << (isSorted(arrSeq) ? "OK" : "ERROR") << endl;
        
        // Versión Paralela
        vector<int> arrPar = original;
        auto startPar = high_resolution_clock::now();
        mergeSortParallel(arrPar, 0, arrPar.size() - 1);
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
