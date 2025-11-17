#ifndef CONFIGURATIONMANAGER_H
#define CONFIGURATIONMANAGER_H

#include "SerialManager.h"
#include <string>

class ConfigurationManager {
private:
    SerialManager& serialManager;
    bool executeWithRetry(const std::string& command, const std::string& description, int timeout = 3000);

public:
    ConfigurationManager(SerialManager& serial);
    
    // Comandos individuais
    bool setPassword(const std::string& password = "4981");
    bool enableRestrictedMode();
    bool disableRestrictedMode();
    bool setOneWireMode();
    bool enableIdentificationSound();
    bool disableAlertSound();
    bool enableIgnitionLock();
    bool soundOnlyOnRead();
    
    // Configurações pré-definidas
    bool setupFretadaoNoPassword();
    bool setupFretadaoWithPassword();
    bool setupConfiguracaoPadraoCompleta();
};

#endif