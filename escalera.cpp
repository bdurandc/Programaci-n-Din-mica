// 1. Escalera
#include <iostream>
using namespace std;

int main() {
    int n = 0;
    cout << "Ingrese el numero de escalones n: ";
    cin >> n;

    // Con int el resultado cabe hasta n = 45, despues se desborda.
    if (n < 0 || n > 45) {
        cout << "Entrada invalida: n debe ser un entero entre 0 y 45" <<endl;
        return 1;
    }

    // Tamano de la tabla, n + 1 posiciones (de 0 a n).
    // Se necesitan al menos 2 posiciones para poder escribir los casos base.
    int tam = n + 1;
    if (tam < 2) {
        tam = 2;
    }
    int *dp = new int[tam];

    // casos base
    dp[0] = 1;
    dp[1] = 1;

    // llena la tabla de izquierda a derecha usando recurrencia
    for (int i = 2; i <= n; i++) {
        dp[i] = dp[i - 1] + dp[i - 2];
    }

    cout << "formas posibles: " << dp[n] << endl;

    // Mostrar la tabla DP
    cout << "Tabla DP: [" <<endl; 
    for (int i = 0; i <= n; i++) {
        cout << dp[i];
        if (i < n) {
            cout << ", ";
        }
    }
    cout << "]\n";
    
    //eliminamos de memoria porque usamos new 
    delete[] dp;
    return 0;
}
