#include <iostream>
#include <list>
using namespace std;

int main() {
    int mult = 1;
    int num;
    list<int> lista;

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
    }

    for (int n : lista) {
        mult = mult * n;
    }

     cout << "Resultado: " << mult << "\n";

    cout << "\n\n";

}

