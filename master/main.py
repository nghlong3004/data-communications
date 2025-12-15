import tkinter as tk
from infrastructure.network_client import TcpNetworkClient
from application.modbus_service import ModbusService
from presentation.view_model import ModbusViewModel
from presentation.main_window import MainWindow

if __name__ == "__main__":
    network = TcpNetworkClient()
    service = ModbusService(network)
    view_model = ModbusViewModel(service)
    
    root = tk.Tk()
    app = MainWindow(root, view_model)
    root.mainloop()