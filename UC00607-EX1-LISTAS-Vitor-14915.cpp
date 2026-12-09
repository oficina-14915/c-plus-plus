#include <iostream>
#include <list>
using namespace std;


int listaSoma(int num1, int num2) {

    list<int> listaNum;
    int soma = 0;
    int contagem = 0;

    if (num2 > num1) {
        for (int i = num1; i <= num2; i++) {
                listaNum.push_back(i);
                //cout << listaNum.back() << "\n";
        }

        for (int n : listaNum) {
            if (contagem % 2 == 0) {
                soma = soma + n;
            }
            contagem++;
        }
    }

    else if (num1 > num2) {
        for (int i = num1; i >= num2; i--) {
                listaNum.push_back(i);
                //cout << listaNum.back() << "\n";
        }

        for (int n : listaNum) {
            if (contagem % 2 == 0) {
                soma = soma + n;
            }
            contagem++;
        }
    }

    return soma;
}

int main() {
    int numero1, numero2;
    int soma;

    cout << "Introduza o primeiro numero: ";
    cin >> numero1;
    cout << "Introduza o segundo numero: ";
    cin >> numero2;

    //listaSoma(numero1, numero2);

    cout << "\n======= SOMA DOS NUMEROS INTERMITENTES =======\n\n";
    soma = listaSoma(numero1, numero2);
    cout << "Soma: " << soma << endl;
    cout << endl;
}