#include "InterfaceUtils.h"
#include <iostream>
#include <windows.h>
using namespace std;

void showMenu() {
    cout << "\n" << string(50, '=') << endl;
    cout << "        TERMINAL RFID - CONFIGURADOR" << endl;
    cout << string(50, '=') << endl;
    
    cout << "\nConfiguracoes Predefinidas:" << endl;
    cout << "  [1] Fretadao (SEM senha)" << endl;
    cout << "  [2] Fretadao (COM senha)" << endl;
    cout << "  [D] Padrao Completo" << endl;
    
    cout << "\nComandos Individuais:" << endl;
    cout << "  [5] Definir senha (4981)" << endl;
    cout << "  [6] Ativar modo restrito" << endl;
    cout << "  [7] Desativar modo restrito" << endl;
    cout << "  [8] Modo 1-Wire" << endl;
    cout << "  [9] Ativar som identificacao" << endl;
    cout << "  [0] Desativar som alerta" << endl;
    cout << "  [A] Bloqueio por ignicao" << endl;
    cout << "  [C] Som apenas na leitura" << endl;
    
    cout << "\nUtilidades:" << endl;
    cout << "  [M] Mostrar menu" << endl;
    cout << "  [L] Limpar tela" << endl;
    cout << "  [Q] Sair" << endl;
    
    cout << "\n" << string(50, '=') << endl;
    cout << "Escolha: ";
}

void clearScreen() {
    system("cls");
}