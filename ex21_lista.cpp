#include <iostream>
#include <list>
using namespace std;


int multiplicacao(int numero) {
    list<int> lista;
     int mult = 1;

    if (numero > 0) {
        for (int i = 1; i <= numero; i++) {
            lista.push_front(i);
            //cout << lista.front() << "\n";
        }
    } else if (numero < 0) {
        for (int i = -1; i >= numero; i--) {
            lista.push_front(i);
            //cout << lista.front() << "\n";
        }
    } else if (numero == 0) {
        mult = 0;
    }

    for (int n : lista) {
        mult = mult * n;
    }

     return mult;
}

int main() {
    int num;

    cout << "======= MULTIPLICACAO =======\n\n";

    cout << "Insere um numero: ";
    cin >> num;

    cout << "Resultado: " << multiplicacao(num) << "\n";

    cout << "\n\n";
}

/*
int main() {
    int num;
    list<int> lista;
     int mult = 1;

    cout << "======= MULTIPLICACAO =======\n\n";

    cout << "Insere um numero: ";
    cin >> num;

    if (num > 0) {
        for (int i = 1; i <= num; i++) {
            lista.push_front(i);
            //cout << lista.front() << "\n";
        }
    } else if (num < 0) {
        for (int i = -1; i >= num; i--) {
            lista.push_front(i);
            //cout << lista.front() << "\n";
        }
    } else if (num == 0) {
        mult = 0;
    }

    for (int n : lista) {
        mult = mult * n;
    }

     cout << "Resultado: " << mult << "\n";

    cout << "\n\n";

}

*/