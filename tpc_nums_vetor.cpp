#include <iostream>
using namespace std;

int main() {
    int numeros[100];
    int numero = 1;
    int i = 0;
    int soma = 0;

    cout << "======= SOMA DE NUMEROS =======\n\n";

    while (numero != 0) {
        cout << "Introduza um numero (0 para terminar): ";
        cin >> numero;

        if (numero != 0) {
            numeros[i] = numero;
            i++;
        }
    }

    for (int j = 0; j < i; j++) {
        soma = soma + numeros[j];
    }

    cout << "\nA soma dos numeros e: " << soma << "\n\n";

    return 0;
}