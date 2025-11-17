#include "SerialManager.h"
#include "ConfigurationManager.h"
#include "InterfaceUtils.h"
#include <iostream>
#include <conio.h>
using namespace std;

int main() {
    cout << "=== TERMINAL RFID ===" << endl;
    
    SerialManager serial;
    ConfigurationManager config(serial);

    string porta = "COM4";
    DWORD baudRate = CBR_9600;

    cout << "Tentando conectar na porta " << porta << "..." << endl;
    
    if (!serial.connect(porta, baudRate)) {
        cout << "\nFalha na conexao. Verifique:" << endl;
        cout << "1. Se a porta COM4 esta correta" << endl;
        cout << "2. Se o cabo esta conectado" << endl;
        cout << "3. Se o dispositivo esta ligado" << endl;
        cout << "\nPressione qualquer tecla para sair...";
        _getch();
        return 1;
    }

    cout << "\nConectado! Iniciando..." << endl;
    serial.safeDelay(1000);
    
    clearScreen();
    showMenu();

    bool running = true;
    while (running) {
        serial.readAvailableData();
        
        if (_kbhit()) {
            char tecla = _getch();

            switch(tecla) {
                case 'q': case 'Q': running = false; break;
                case '1': config.setupFretadaoNoPassword(); break;
                case '2': config.setupFretadaoWithPassword(); break;
                case 'D': case 'd': config.setupConfiguracaoPadraoCompleta(); break;
                case '5': serial.clearSerialBuffer(); config.setPassword(); break;
                case '6': serial.clearSerialBuffer(); config.enableRestrictedMode(); break;
                case '7': serial.clearSerialBuffer(); config.disableRestrictedMode(); break;
                case '8': serial.clearSerialBuffer(); config.setOneWireMode(); break;
                case '9': serial.clearSerialBuffer(); config.enableIdentificationSound(); break;
                case '0': serial.clearSerialBuffer(); config.disableAlertSound(); break;
                case 'A': case 'a': serial.clearSerialBuffer(); config.enableIgnitionLock(); break;
                case 'C': case 'c': serial.clearSerialBuffer(); config.soundOnlyOnRead(); break;
                case 'M': case 'm': showMenu(); break;
                case 'L': case 'l': clearScreen(); showMenu(); break;
                default: cout << "\nOpcao invalida!" << endl; break;
            }
            
            if (running) {
                cout << "\nEscolha: ";
            }
        }
        
        Sleep(50);
    }

    cout << "\nSaindo..." << endl;
    return 0;
}