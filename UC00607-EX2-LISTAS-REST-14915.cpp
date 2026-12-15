#include <iostream>
#include <list>
using namespace std;

void menuPrincipal() {

    cout << "======= MENU =======\n\n";
    cout << "1 - Novo Pedido\n";
    cout << "2 - Pedido Satisfeito\n";
    cout << "3 - Ver Lista de Pedidos\n";
    cout << "0 - Sair/Fechar Programa\n";
}

void menuPratos() {
    cout << "======= PRATOS DO DIA =======\n\n";
    cout << "1 - Prego no prato\n";
    cout << "2 - Francesinha especial\n";
    cout << "3 - Carne de porco a alentejana\n";
    cout << "4 - Cabrito assado no forno\n";
    cout << "5 - Arroz de pato\n";

}

int main() {
    int opcao;
    int pratoEscolhido;
    menuPrincipal();

    cout << "\n:";
    cin >> opcao;

    switch(opcao) {
        case 1:
            menuPratos();
            switch(pratoEscolhido) {
                case 1:
                    cout << "Prego no prato adicionado a lista de pedidos\n";
                case 1:
                    cout << "Prego no prato adicionado a lista de pedidos\n";
                case 1:
                    cout << "Prego no prato adicionado a lista de pedidos\n";
                case 1:
                    cout << "Prego no prato adicionado a lista de pedidos\n";
                case 1:
                    cout << "Prego no prato adicionado a lista de pedidos\n";
            }
        case 2:
            cout << "Pedido pronto"
        case 3:

        case 0:
            break;

    }
}