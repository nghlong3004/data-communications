from application.modbus_service import ModbusService

class ModbusViewModel:
    def __init__(self, service: ModbusService):
        self.service = service
        self.registers = []
        self.last_crc_valid = False

    def connect(self, ip: str, port: int):
        self.service.connect(ip, port)

    def disconnect(self):
        self.service.disconnect()

    def read_data(self, slave_id, addr, qty):
        self.registers, self.last_crc_valid = self.service.read_registers(slave_id, addr, qty)
        return self.registers

    def write_data(self, slave_id, addr, value):
        return self.service.write_register(slave_id, addr, value)