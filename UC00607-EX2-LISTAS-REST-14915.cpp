#include <iostream>
#include <list>
#include <thread>
#include <chrono>
#include <cstdlib>
using namespace std;

void cor(int codigo) {
    cout << "\033[" << codigo << "m";
}

void menuPrincipal() {

    cor(31);
    cout << "======= KFC =======\n\n";
    cor(32);
    cout << "1 - Novo Pedido\n";
    cout << "2 - Pedido Satisfeito\n";
    cout << "3 - Ver Lista de Pedidos\n";
    cout << "0 - Sair/Fechar Programa\n";
}

void menuPratos() {
    cor(31);
    cout << "======= MENU =======\n\n";
    cor(32);
    cout << "1 - Box 8 Hot Wings\n";
    cout << "2 - O Cheddar\n";
    cout << "3 - Kentucky Fries O Cheddar\n";
    cout << "4 - Tower Burger\n";
    cout << "5 - Zinger Burger\n";
    cout << "6 - Tenders\n";
    cout << "7 - Popcorn Chicken\n";
}

int main() {
    list<string> pedidos;
    int opcao;
    int pratoEscolhido;

    while(opcao != 0) {
        system("clear");
        cout << "\n";
        menuPrincipal();

        cout << "\n:";
        cin >> opcao;

        switch(opcao) {
            case 1:
                system("clear");
                menuPratos();
                cor(0);

                cout << "\nPedido: ";
                cin >> pratoEscolhido;

                switch(pratoEscolhido) {
                    case 1:
                        cout << "Box 8 Hot Wings adicionado a lista de pedidos\n";
                        pedidos.push_back("Box 8 Hot Wings");
                        break;

                    case 2:
                        cout << "O Cheddar adicionado a lista de pedidos\n";
                        pedidos.push_back("O Cheddar");
                        break;

                    case 3:
                        cout << "Kentucky Fries O Cheddar adicionado a lista de pedidos\n";
                        pedidos.push_back("Kentucky Fries O Cheddar");
                        break;

                    case 4:
                        cout << "Tower Burger adicionado a lista de pedidos\n";
                        pedidos.push_back("Tower Burger");
                        break;

                    case 5:
                        cout << "Zinger Burger adicionado a lista de pedidos\n";
                        pedidos.push_back("Zinger Burger");
                        break;

                    case 6:
                        cout << "Tenders adicionado a lista de pedidos\n";
                        pedidos.push_back("Tenders");
                        break;

                    case 7:
                        cout << "Popcorn Chicken adicionado a lista de pedidos\n";
                        pedidos.push_back("Popcorn Chicken");
                        break;

                    default:
                        cout << "Opcao de prato invalida!\n";
                        break;
                }
                this_thread::sleep_for(chrono::seconds(1));
                break;

            case 2:
                system("clear");
                cor(36);

                if(!pedidos.empty()) {
                    cout << "Pedido pronto: ";
                    cout << pedidos.front() << endl;
                    this_thread::sleep_for(chrono::seconds(3));
                    pedidos.pop_front();
                } else {
                    cout << "Nao existem pedidos!\n";
                    this_thread::sleep_for(chrono::seconds(2));
                }
                break;

            case 3:
                system("clear");
                cor(31);
                cout << "======= PEDIDOS =======\n\n";
                cor(32);

                if(pedidos.empty()) {
                    cout << "Nao existem pedidos!\n";
                } else {
                    for(string lista : pedidos) {
                        cout << lista << endl;
                    }
                }

                this_thread::sleep_for(chrono::seconds(5));
                break;

            case 0:
                break;

            default:
                cout << "Opcao invalida!\n";
                this_thread::sleep_for(chrono::seconds(2));
                break;
        }
    }

    cor(0);
    cout << "\n";

    return 0;
}
