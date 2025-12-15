from config import ModbusConfig

class SecurityService:
    @staticmethod
    def encrypt_decrypt(value: int) -> int:
        return value ^ ModbusConfig.ENCRYPTION_KEY