#ifndef SERIALMANAGER_H
#define SERIALMANAGER_H

#include <windows.h>
#include <string>

class SerialManager {
private:
    HANDLE hSerial;
    bool isConnected;
    std::string currentPort;

public:
    SerialManager();
    ~SerialManager();
    
    bool connect(const std::string& portName, DWORD baudRate = CBR_9600);
    void disconnect();
    bool sendCommandAndWait(const std::string& command, int waitTime = 3000);
    void readAvailableData();
    void clearSerialBuffer();
    bool waitForResponse(int timeout = 3000);
    std::string readAllAvailableData(int timeout = 500);
    
    bool isPortConnected() const { return isConnected; }
    std::string getCurrentPort() const { return currentPort; }
    
    void safeDelay(int ms) const;

private:
    std::string getSerialError(DWORD errorCode) const;
};

#endif