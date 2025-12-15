#ifndef MODBUS_TCP_H
#define MODBUS_TCP_H

#include <WiFi.h>
#include "modbus_crc.h" 

#define MODBUS_PORT 502   
#define MODBUS_SLAVE_ID 1 


#define ENCRYPTION_KEY 0x1234 

#define REG_TEMPERATURE 0   
#define REG_HUMIDITY 1      
#define REG_RELAY_STATUS 2  
#define REG_RELAY_CONTROL 3 
#define NUM_HOLDING_REGS 10 

uint16_t holdingRegisters[NUM_HOLDING_REGS] = {0};

bool modbusRelayControl = false;

WiFiServer modbusServer(MODBUS_PORT);
WiFiClient modbusClient;

void updateModbusRegisters()
{
  
    uint16_t raw_temp = (uint16_t)(temp * 10);
    uint16_t raw_hum = (uint16_t)(hum * 10);
    uint16_t raw_relay_status = digitalRead(RELAY_PIN);

 
    holdingRegisters[REG_TEMPERATURE] = raw_temp ^ ENCRYPTION_KEY;
    holdingRegisters[REG_HUMIDITY] = raw_hum ^ ENCRYPTION_KEY;
    holdingRegisters[REG_RELAY_STATUS] = raw_relay_status ^ ENCRYPTION_KEY;
    
}


void processModbusRequest(uint8_t *request, int len)
{
    if (len < 12) return; 

    uint16_t transactionId = (request[0] << 8) | request[1];
    uint16_t protocolId = (request[2] << 8) | request[3];
    uint16_t length = (request[4] << 8) | request[5];
    uint8_t unitId = request[6];
    uint8_t functionCode = request[7];
    uint16_t startAddress = (request[8] << 8) | request[9];
    uint16_t quantity = (request[10] << 8) | request[11];

    uint8_t response[256];
    int responseLen = 0;

    if (functionCode == 0x03)
    {
        if (startAddress + quantity > NUM_HOLDING_REGS)
        {
            response[0] = request[0]; response[1] = request[1]; 
            response[2] = 0; response[3] = 0; 
            response[4] = 0; response[5] = 3; 
            response[6] = unitId;
            response[7] = functionCode | 0x80; 
            response[8] = 0x02;                
            responseLen = 9;
        }
        else
        {
            updateModbusRegisters(); 

            int dataLen = quantity * 2;
            response[0] = request[0]; response[1] = request[1];
            response[2] = 0; response[3] = 0;
            response[4] = 0; response[5] = 3 + dataLen;
            response[6] = unitId;
            response[7] = functionCode;
            response[8] = dataLen;

            for (int i = 0; i < quantity; i++)
            {
                response[9 + i * 2] = holdingRegisters[startAddress + i] >> 8;    
                response[10 + i * 2] = holdingRegisters[startAddress + i] & 0xFF; 
            }
            responseLen = 9 + dataLen;

            uint16_t crc = calculateCRC16(&response[6], responseLen - 6);
            response[responseLen] = crc & 0xFF;     
            response[responseLen + 1] = (crc >> 8); 
            responseLen += 2;                       
        }

        modbusClient.write(response, responseLen);
    }
    else if (functionCode == 0x06)
    {
        uint16_t encrypted_value = (request[10] << 8) | request[11];

        if (startAddress == REG_RELAY_CONTROL)
        {
            holdingRegisters[REG_RELAY_CONTROL] = encrypted_value;
            
            uint16_t real_command = encrypted_value ^ ENCRYPTION_KEY;
            
            modbusRelayControl = (real_command == 1);

            modbusClient.write(request, len);

            Serial.print("[MODBUS] Encrypted Cmd: 0x"); Serial.print(encrypted_value, HEX);
            Serial.print(" -> Decrypted: "); Serial.println(real_command);
            Serial.print(" -> Relay: "); Serial.println(modbusRelayControl ? "ON" : "OFF");
        }
        else
        {
            response[0] = request[0]; response[1] = request[1];
            response[2] = 0; response[3] = 0;
            response[4] = 0; response[5] = 3;
            response[6] = unitId;
            response[7] = functionCode | 0x80;
            response[8] = 0x02; 
            modbusClient.write(response, 9);
        }
    }
}

void setupModbusTCP()
{
    modbusServer.begin();
    Serial.println("[MODBUS] Started with Encryption (Key: 0x1234)");
}

void handleModbusTCP()
{
    if (modbusServer.hasClient())
    {
        if (!modbusClient || !modbusClient.connected())
        {
            modbusClient = modbusServer.available();
            Serial.println("[MODBUS] Client connected");
        }
    }

    if (modbusClient && modbusClient.connected())
    {
        if (modbusClient.available())
        {
            uint8_t buffer[256];
            int len = modbusClient.read(buffer, sizeof(buffer));
            if (len > 0)
            {
                processModbusRequest(buffer, len);
            }
        }
    }
}

#endif