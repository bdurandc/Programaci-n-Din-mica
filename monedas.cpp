// 2. Monedas 

#include <iostream>
using namespace std;

const int INF = 1000000000;   // "infinito"

int main() {
    int n = 0;
    int monto = 0;

    cout << "ingrese la cantidad: ";
    cin >> n;
    if (n <= 0) {
        cout << "debe haber al menos una moneda" << endl;
        return 1;
    }

    int *monedas = new int[n];
    cout << "ingrese las " << n << " monedas ";
    for (int i = 0; i < n; i++) {
        cin >> monedas[i];
        if (monedas[i] <= 0) {
            cout << "las monedas no pueden tener un valor negativo" <<endl;
            delete[] monedas;
            return 1;
        }
    }

    cout << "ingrese el monto: ";
    cin >> monto;
    if (monto < 0) {
        cout << "el monto no puede ser negativo" << endl;
        delete[] monedas;
        return 1;
    }

    int *dp = new int[monto + 1];
    int *ultima = new int[monto + 1];

    // Caso base y valores iniciales
    dp[0] = 0;
    ultima[0] = 0;
    for (int i = 1; i <= monto; i++) {
        dp[i] = INF;
        ultima[i] = 0;
    }

    // Llena la tabla de izquierda a derecha (de menor a mayor)
    for (int i = 1; i <= monto; i++) {
        for (int j = 0; j < n; j++) {
            int c = monedas[j];
            // Solo se puede usar la moneda c si no es mayor que el monto i
            if (c <= i) {
                // Si dp[i - c] es INF el candidato supera a dp[i] y no se elige nunca
                int candidato = dp[i - c] + 1;
                if (candidato < dp[i]) {
                    dp[i] = candidato;
                    ultima[i] = c;   // recordar que moneda dio el mejor resultado
                }
            }
        }
    }

    if (dp[monto] == INF) {
        cout << "no es posible formar el monto " << monto << " con esas monedas" <<endl;
    } else {
        cout << "Cantidad minima de monedas: " << dp[monto] << "\n";

        // ir quitando la moneda guardada en 'ultima'
        cout << "combinacion: ";
        if (monto == 0) {
            cout << "ninguna";
        }
        int i = monto;
        while (i > 0) {
            cout << ultima[i];
            i = i - ultima[i];
            if (i > 0) {
                cout << " + ";
            }
        }
        cout << endl;
    }

    // Mostrar la tabla dp, INF indica monto imposible de formar
    cout << "Tabla dp:" <<endl << "[";
    for (int i = 0; i <= monto; i++) {
        if (dp[i] == INF) {
            cout << "INF";
        } else {
            cout << dp[i];
        }
        if (i < monto) {
            cout << ", ";
        }
    }
    cout << "]" << endl;
    
    // Limpiamos la memoria 
    delete[] monedas;
    delete[] dp;
    delete[] ultima;
    return 0;
}
