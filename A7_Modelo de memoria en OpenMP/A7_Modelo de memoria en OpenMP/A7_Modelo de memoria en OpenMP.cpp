// A7_Modelo de memoria en OpenMP.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

/*
Integrantes:
- Parra Lopez Maria Fernanda
- Navarro González Samantha
- Ruiz Mejorada Diego
Actividad 7: Modelo de Memoria en OpenMP
*/

#include <iostream>
#include <omp.h>
#include <cstdlib>
#include <ctime>

using namespace std;

class OperacionesMatriciales {
public:
    int** crearMatriz(int filas, int cols) {
        int** matriz = new int* [filas];
        for (int i = 0; i < filas; i++) {
            matriz[i] = new int[cols];
        }
        return matriz;
    }

   
    void liberarMatriz(int** matriz, int filas) {
        for (int i = 0; i < filas; i++) {
            delete[] matriz[i];
        }
        delete[] matriz;
    }

    
    void llenarAscendente(int** matriz, int filas, int cols) {
        int val = 1;
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                matriz[i][j] = val++;
            }
        }
    }

    
    void llenarDescendente(int** matriz, int filas, int cols) {
        int val = filas * cols;
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                matriz[i][j] = val--;
            }
        }
    }

    
    void llenarMatrizAleatoriaOpenMP(int** matriz, int filas, int cols, int minVal, int maxVal) {
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                matriz[i][j] = minVal + rand() % (maxVal - minVal + 1);
            }
        }
    }

    
    void imprimirMatriz(int** matriz, int filas, int cols) {
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                cout << matriz[i][j] << "\t";
            }
            cout << endl;
        }
    }

    
    int** sumarMatricesOpenMP(int** A, int** B, int filas, int cols) {
        int** R = crearMatriz(filas, cols);
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                R[i][j] = A[i][j] + B[i][j];
            }
        }
        return R;
    }

    
    int** restarMatricesOpenMP(int** A, int** B, int filas, int cols) {
        int** R = crearMatriz(filas, cols);
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                R[i][j] = A[i][j] - B[i][j];
            }
        }
        return R;
    }

    
    int** multiplicarMatricesOpenMP(int** A, int** B, int filas, int cols, int n) {
        int** R = crearMatriz(filas, n);
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < n; j++) {
                int suma = 0;
                for (int k = 0; k < cols; k++) {
                    suma += A[i][k] * B[k][j];
                }
                R[i][j] = suma;
            }
        }
        return R;
    }

    
    int** transponerMatrizOpenMP(int** A, int filas, int cols) {
        int** R = crearMatriz(cols, filas);
#pragma omp parallel for collapse(2)
        for (int i = 0; i < filas; i++) {
            for (int j = 0; j < cols; j++) {
                R[j][i] = A[i][j];
            }
        }
        return R;
    }
};

int main() {
    cout << "=== Actividad 7: Modelo de Memoria en OpenMP ===" << endl;
    cout << "Integrantes: Apellido1 Nombre1, Apellido2 Nombre2, Apellido3 Nombre3" << endl;

    srand(time(NULL));
    OperacionesMatriciales op;
    int opcion;
    int filas = 10, cols = 10;

    int** A = op.crearMatriz(filas, cols);
    int** B = op.crearMatriz(filas, cols);

    do {
        cout << "\n--- MENU ---\n";
        cout << "1. Llenar matrices (Ascendente/Descendente o Aleatorias)\n";
        cout << "2. Sumar matrices\n";
        cout << "3. Restar matrices\n";
        cout << "4. Multiplicar matrices\n";
        cout << "5. Transponer matriz A\n";
        cout << "6. Salir\n";
        cout << "Selecciona una opcion: ";
        cin >> opcion;

        double inicio, fin;
        int** R;

        switch (opcion) {
        case 1:
            cout << "\nLlenando A ascendente y B descendente (10x10):\n";
            op.llenarAscendente(A, filas, cols);
            op.llenarDescendente(B, filas, cols);
            op.imprimirMatriz(A, filas, cols);
            cout << "\n";
            op.imprimirMatriz(B, filas, cols);
            break;

        case 2:
            inicio = omp_get_wtime();
            R = op.sumarMatricesOpenMP(A, B, filas, cols);
            fin = omp_get_wtime();
            cout << "\nResultado Suma:\n";
            op.imprimirMatriz(R, filas, cols);
            cout << "Tiempo: " << (fin - inicio) << " segundos\n";
            op.liberarMatriz(R, filas);
            break;

        case 3:
            inicio = omp_get_wtime();
            R = op.restarMatricesOpenMP(A, B, filas, cols);
            fin = omp_get_wtime();
            cout << "\nResultado Resta:\n";
            op.imprimirMatriz(R, filas, cols);
            cout << "Tiempo: " << (fin - inicio) << " segundos\n";
            op.liberarMatriz(R, filas);
            break;

        case 4:
            inicio = omp_get_wtime();
            R = op.multiplicarMatricesOpenMP(A, B, filas, cols, cols);
            fin = omp_get_wtime();
            cout << "\nResultado Multiplicacion:\n";
            op.imprimirMatriz(R, filas, cols);
            cout << "Tiempo: " << (fin - inicio) << " segundos\n";
            op.liberarMatriz(R, filas);
            break;

        case 5:
            inicio = omp_get_wtime();
            R = op.transponerMatrizOpenMP(A, filas, cols);
            fin = omp_get_wtime();
            cout << "\nTranspuesta de A:\n";
            op.imprimirMatriz(R, cols, filas);
            cout << "Tiempo: " << (fin - inicio) << " segundos\n";
            op.liberarMatriz(R, cols);
            break;

        case 6:
            cout << "Saliendo del programa...\n";
            break;

        default:
            cout << "Opcion invalida\n";
        }
    } while (opcion != 6);

    op.liberarMatriz(A, filas);
    op.liberarMatriz(B, filas);

    cout << "Integrantes: Apellido1 Nombre1, Apellido2 Nombre2, Apellido3 Nombre3" << endl;
    return 0;
}


// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
