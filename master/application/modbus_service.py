import struct
from typing import List, Tuple
from config import ModbusConfig
from core.security import SecurityService
from core.crc import CRCService
from infrastructure.network_client import INetworkClient

class ModbusService:
    def __init__(self, network_client: INetworkClient):
        self.network = network_client

    def connect(self, ip: str, port: int):
        self.network.connect(ip, port)

    def disconnect(self):
        self.network.disconnect()

    def is_connected(self) -> bool:
        return self.network.is_connected()

    def read_registers(self, slave_id: int, start_addr: int, quantity: int) -> Tuple[List[int], bool]:
        request = struct.pack('>HHHBBHH', 0x0001, 0x0000, 0x0006, 
                              slave_id, ModbusConfig.READ_HOLDING_REGISTERS, start_addr, quantity)
        
        self.network.send(request)
        response = self.network.receive(256)
        
        return self._parse_read_response(response)

    def write_register(self, slave_id: int, address: int, value: int) -> bool:
        encrypted_value = SecurityService.encrypt_decrypt(value)
        
        request = struct.pack('>HHHBBHH', 
                              0x0001, 0x0000, 0x0006, 
                              slave_id, ModbusConfig.WRITE_SINGLE_REGISTER, address, encrypted_value)
        
        self.network.send(request)
        response = self.network.receive(256)
        
        return self._validate_write_response(response)

    def _parse_read_response(self, response: bytes) -> Tuple[List[int], bool]:
        if len(response) < 9:
            return [], False

        byte_count = response[8]
        data_start = 9
        data_end = 9 + byte_count
        
        registers = []
        for i in range(0, byte_count, 2):
            high_byte = response[data_start + i]
            low_byte = response[data_start + i + 1]
            raw_value = (high_byte << 8) | low_byte
            real_value = SecurityService.encrypt_decrypt(raw_value)
            registers.append(real_value)

        is_crc_valid = False
        if len(response) >= data_end + 2:
            crc_received = (response[data_end + 1] << 8) | response[data_end]
            pdu_data = response[6:data_end]
            crc_calculated = CRCService.calculate(pdu_data)
            is_crc_valid = (crc_received == crc_calculated)

        return registers, is_crc_valid

    def _validate_write_response(self, response: bytes) -> bool:
        if len(response) >= 12:
            return response[7] == ModbusConfig.WRITE_SINGLE_REGISTER
        return False