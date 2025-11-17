#include "ConfigurationManager.h"
#include <iostream>
using namespace std;

ConfigurationManager::ConfigurationManager(SerialManager& serial) : serialManager(serial) {}

bool ConfigurationManager::executeWithRetry(const string& command, const string& description, int timeout) {
    cout << description << "... ";
    
    for (int attempt = 1; attempt <= 2; attempt++) {
        if (serialManager.sendCommandAndWait(command, timeout)) {
            return true;
        }
        
        if (attempt < 2) {
            cout << " Tentativa " << (attempt + 1) << "... ";
            serialManager.safeDelay(500);
        }
    }
    
    return false;
}

bool ConfigurationManager::setPassword(const string& password) {
    string command = "#CODERESTRICT," + password + "\r\n";
    return executeWithRetry(command, "Definindo senha " + password, 1500);
}

bool ConfigurationManager::enableRestrictedMode() {
    return executeWithRetry("#RESTRICT,1\r\n", "Ativando modo restrito");
}

bool ConfigurationManager::disableRestrictedMode() {
    return executeWithRetry("#RESTRICT,0\r\n", "Desativando modo restrito");
}

bool ConfigurationManager::setOneWireMode() {
    return executeWithRetry("#MODE,0\r\n", "Configurando modo 1-Wire");
}

bool ConfigurationManager::enableIdentificationSound() {
    return executeWithRetry("#SOUND,1\r\n", "Ativando som identificacao");
}

bool ConfigurationManager::disableAlertSound() {
    return executeWithRetry("#WARN,0\r\n", "Desativando som alerta");
}

bool ConfigurationManager::enableIgnitionLock() {
    return executeWithRetry("#BLOCKMODE,1\r\n", "Ativando bloqueio ignicao", 1500);
}

bool ConfigurationManager::soundOnlyOnRead() {
    return executeWithRetry("#SOUND,2\r\n", "Som apenas na leitura");
}

bool ConfigurationManager::setupFretadaoNoPassword() {
    cout << "\nConfigurando Fretadao (SEM senha)...\n" << endl;
    
    serialManager.clearSerialBuffer();
    serialManager.safeDelay(500);
    
    bool success = true;
    
    success &= executeWithRetry("#SOUND,2\r\n", "Som apenas na leitura");
    serialManager.safeDelay(300);
    
    success &= executeWithRetry("#RESTRICT,0\r\n", "Desativando modo restrito");
    serialManager.safeDelay(300);
    
    if (success) {
        cout << "\nFretadao configurado com sucesso!" << endl;
    } else {
        cout << "\nErro na configuracao" << endl;
    }
    
    return success;
}

bool ConfigurationManager::setupFretadaoWithPassword() {
    cout << "\nConfigurando Fretadao (COM senha)...\n" << endl;
    
    serialManager.clearSerialBuffer();
    serialManager.safeDelay(500);
    
    bool success = true;
    
    success &= executeWithRetry("#CODERESTRICT,4981\r\n", "Definindo senha 4981", 1500);
    serialManager.safeDelay(400);
    
    success &= executeWithRetry("#SOUND,2\r\n", "Som apenas na leitura");
    serialManager.safeDelay(300);
    
    success &= executeWithRetry("#RESTRICT,0\r\n", "Desativando modo restrito");
    serialManager.safeDelay(300);
    
    if (success) {
        cout << "\nFretadao com senha configurado!" << endl;
    } else {
        cout << "\nErro na configuracao" << endl;
    }
    
    return success;
}

bool ConfigurationManager::setupConfiguracaoPadraoCompleta() {
    cout << "\nConfiguracao padrao completa...\n" << endl;
    
    serialManager.clearSerialBuffer();
    serialManager.safeDelay(500);
    
    bool success = true;
    
    success &= executeWithRetry("#MODE,0\r\n", "Modo 1-Wire");
    serialManager.safeDelay(300);
    
    success &= executeWithRetry("#SOUND,1\r\n", "Som identificacao");
    serialManager.safeDelay(300);
    
    success &= executeWithRetry("#WARN,0\r\n", "Desativar som alerta");
    serialManager.safeDelay(300);
    
    success &= executeWithRetry("#BLOCKMODE,1\r\n", "Bloqueio ignicao", 1500);
    serialManager.safeDelay(400);
    
    if (success) {
        cout << "\nConfiguracao aplicada com sucesso!" << endl;
    } else {
        cout << "\nErro na configuracao" << endl;
    }
    
    return success;
}