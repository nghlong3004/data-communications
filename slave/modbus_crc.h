#ifndef MODBUS_CRC_H
#define MODBUS_CRC_H

uint16_t calculateCRC16(uint8_t *data, uint16_t length)
{
    uint16_t crc = 0xFFFF; 

    for (uint16_t i = 0; i < length; i++)
    {
        crc ^= (uint16_t)data[i]; 

        for (uint8_t j = 0; j < 8; j++)
        { 
            if (crc & 0x0001)
            {                  
                crc >>= 1;     
                crc ^= 0xA001;
            }
            else
            {
                crc >>= 1; 
            }
        }
    }

    return crc; 
}


bool verifyCRC16(uint8_t *data, uint16_t length, uint16_t receivedCRC)
{
    uint16_t calculatedCRC = calculateCRC16(data, length);
    return (calculatedCRC == receivedCRC);
}

#endif
