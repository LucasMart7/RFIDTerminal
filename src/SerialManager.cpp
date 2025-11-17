#include "SerialManager.h"
#include <iostream>
#include <sstream>
#include <algorithm>
using namespace std;

// Constantes
namespace {
    const int COMMAND_DELAY = 250;
    const int RESPONSE_TIMEOUT = 3000;
    const int MAX_RETRIES = 2;
}

SerialManager::SerialManager() : hSerial(INVALID_HANDLE_VALUE), isConnected(false) {}

SerialManager::~SerialManager() { 
    disconnect(); 
}

bool SerialManager::connect(const string& portName, DWORD baudRate) {
    string fullPortName = "\\\\.\\" + portName;
    currentPort = portName;

    cout << "Conectando na porta " << portName << "..." << endl;

    hSerial = CreateFileA(
        fullPortName.c_str(),
        GENERIC_READ | GENERIC_WRITE,
        0,
        NULL,
        OPEN_EXISTING,
        FILE_ATTRIBUTE_NORMAL,
        NULL
    );

    if (hSerial == INVALID_HANDLE_VALUE) {
        DWORD error = GetLastError();
        cerr << "Erro: " << getSerialError(error) << endl;
        return false;
    }

    DCB dcbSerialParams = {0};
    dcbSerialParams.DCBlength = sizeof(DCB);
    
    if (!GetCommState(hSerial, &dcbSerialParams)) {
        cerr << "Erro ao obter estado da porta serial" << endl;
        CloseHandle(hSerial);
        return false;
    }

    dcbSerialParams.BaudRate = baudRate;
    dcbSerialParams.ByteSize = 8;
    dcbSerialParams.StopBits = ONESTOPBIT;
    dcbSerialParams.Parity = NOPARITY;
    dcbSerialParams.fDtrControl = DTR_CONTROL_DISABLE;
    dcbSerialParams.fRtsControl = RTS_CONTROL_DISABLE;

    if (!SetCommState(hSerial, &dcbSerialParams)) {
        cerr << "Erro ao configurar parametros seriais" << endl;
        CloseHandle(hSerial);
        return false;
    }

    COMMTIMEOUTS timeouts = {0};
    timeouts.ReadIntervalTimeout = 50;
    timeouts.ReadTotalTimeoutConstant = 100;
    timeouts.ReadTotalTimeoutMultiplier = 10;
    timeouts.WriteTotalTimeoutConstant = 1000;
    timeouts.WriteTotalTimeoutMultiplier = 10;
    
    if (!SetCommTimeouts(hSerial, &timeouts)) {
        cerr << "Erro ao configurar timeouts" << endl;
        CloseHandle(hSerial);
        return false;
    }

    PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
    isConnected = true;
    cout << "Porta " << portName << " conectada! Baud: " << baudRate << endl;
    return true;
}

void SerialManager::disconnect() {
    if (hSerial != INVALID_HANDLE_VALUE) {
        CloseHandle(hSerial);
        hSerial = INVALID_HANDLE_VALUE;
        isConnected = false;
        cout << "Porta serial fechada." << endl;
    }
}

string SerialManager::readAllAvailableData(int timeout) {
    string result;
    if (!isConnected) return result;

    DWORD startTime = GetTickCount();
    char buffer[256];
    DWORD bytesRead;

    while ((GetTickCount() - startTime) < (DWORD)timeout) {
        if (ReadFile(hSerial, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
            buffer[bytesRead] = '\0';
            result += buffer;
            startTime = GetTickCount();
        }
        Sleep(10);
    }
    
    return result;
}

bool SerialManager::sendCommandAndWait(const string& command, int waitTime) {
    if (!isConnected) {
        cerr << "Erro: Porta desconectada" << endl;
        return false;
    }

    clearSerialBuffer();
    safeDelay(100);

    DWORD bytesWritten;
    BOOL success = WriteFile(
        hSerial,
        command.c_str(),
        command.length(),
        &bytesWritten,
        NULL
    );

    if (!success || bytesWritten != command.length()) {
        cerr << "Erro ao enviar comando" << endl;
        return false;
    }

    cout << "Enviado: " << command;
    
    safeDelay(COMMAND_DELAY);
    
    if (waitForResponse(waitTime)) {
        cout << " [OK]" << endl;
        safeDelay(100);
        return true;
    } else {
        cout << " [TIMEOUT]" << endl;
        return false;
    }
}

bool SerialManager::waitForResponse(int timeout) {
    DWORD startTime = GetTickCount();
    string allData;
    int retryCount = 0;
    
    while ((GetTickCount() - startTime) < (DWORD)timeout && retryCount <= MAX_RETRIES) {
        string data = readAllAvailableData(400);
        
        if (!data.empty()) {
            allData += data;
            cout << "\nRecebido: " << data;
            
            string normalizedData = allData;
            transform(normalizedData.begin(), normalizedData.end(), normalizedData.begin(), ::toupper);
            
            if (normalizedData.find("*OK") != string::npos || 
                normalizedData.find("OK") != string::npos ||
                normalizedData.find("\r\nOK") != string::npos) {
                return true;
            } else if (normalizedData.find("*ER") != string::npos || 
                      normalizedData.find("ER") != string::npos) {
                cout << " [ERRO]" << endl;
                return false;
            }
            
            startTime = GetTickCount();
        } else {
            retryCount++;
            safeDelay(200);
        }
        
        Sleep(50);
    }
    
    return false;
}

void SerialManager::readAvailableData() {
    if (!isConnected) return;

    char buffer[256];
    DWORD bytesRead;

    if (ReadFile(hSerial, buffer, sizeof(buffer) - 1, &bytesRead, NULL) && bytesRead > 0) {
        buffer[bytesRead] = '\0';
        if (strstr(buffer, "*1WIRE") != NULL || strstr(buffer, "1WIRE") != NULL) {
            cout << "Tag: " << buffer;
        }
    }
}

void SerialManager::clearSerialBuffer() {
    if (!isConnected) return;
    PurgeComm(hSerial, PURGE_RXCLEAR | PURGE_TXCLEAR);
}

void SerialManager::safeDelay(int ms) const {
    DWORD start = GetTickCount();
    while ((GetTickCount() - start) < (DWORD)ms) {
        Sleep(10);
    }
}

string SerialManager::getSerialError(DWORD errorCode) const {
    switch(errorCode) {
        case ERROR_FILE_NOT_FOUND:
            return "Porta " + currentPort + " nao encontrada";
        case ERROR_ACCESS_DENIED:
            return "Porta " + currentPort + " ja esta em uso";
        default:
            stringstream ss;
            ss << errorCode;
            return "Erro " + ss.str() + " ao acessar " + currentPort;
    }
}