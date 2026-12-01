#include <iostream>
using namespace std;

int main() {
    int numeros[100];
    int numero = 1;
    int numerosGuardados = 0;
    int soma = 0;

    cout << "======= SOMA DE NUMEROS =======\n\n";

    while (numero != 0) {
        cout << "Introduza um numero (0 para terminar): ";
        cin >> numero;

        if (numero != 0) {
            numeros[numerosGuardados] = numero;
            numerosGuardados++;
        }
    }

    for (int i = 0; i < numerosGuardados; i++) {
        soma = soma + numeros[i];
    }

    cout << "\nA soma dos numeros e: " << soma << "\n\n";

    return 0;
}