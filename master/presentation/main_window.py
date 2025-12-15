import tkinter as tk
from tkinter import ttk, messagebox, filedialog
import threading
import time
from presentation.view_model import ModbusViewModel

class MainWindow:
    def __init__(self, root, view_model: ModbusViewModel):
        self.root = root
        self.vm = view_model
        self.polling = False
        self.auto_scroll = True
        self.polling_job = None
        
        self.setup_ui()

    def setup_ui(self):
        self.root.title("🔐 Modbus Client - Clean Architecture")
        self.root.geometry("900x700")
        self.root.configure(bg="#1e1e1e")
        self._int_vcmd = (self.root.register(self._validate_int), '%P')
        self.create_connection_frame()
        self.create_read_frame()
        self.create_write_frame()
        self.create_data_view()
        self.create_log_view()
        self.create_status_bar()
        self.update_controls_state()

    def create_connection_frame(self):
        frame = tk.LabelFrame(self.root, text="⚙️ Cấu hình kết nối", bg="#2d2d2d", fg="white")
        frame.pack(fill="x", padx=10, pady=5)
        
        self.ip_entry = self._add_entry(frame, "IP ESP32:", "192.168.1.5", 0, 0, width=18, numeric=False)
        self.port_entry = self._add_entry(frame, "Port:", "502", 0, 2, width=8, numeric=True)
        
        self.btn_connect = tk.Button(frame, text="🔌 Connect", command=self.toggle_connection, bg="#4CAF50", fg="white")
        self.btn_connect.grid(row=0, column=4, padx=10)
        
        self.lbl_status = tk.Label(frame, text="● Chưa kết nối", bg="#2d2d2d", fg="red")
        self.lbl_status.grid(row=0, column=5, padx=10)

    def create_read_frame(self):
        frame = tk.LabelFrame(self.root, text="📖 Cấu hình đọc", bg="#2d2d2d", fg="white")
        frame.pack(fill="x", padx=10, pady=5)
        
        self.slave_entry = self._add_entry(frame, "Slave ID:", "1", 0, 0, width=6, numeric=True)
        self.addr_entry = self._add_entry(frame, "Start Addr:", "0", 0, 2, width=8, numeric=True)
        self.qty_entry = self._add_entry(frame, "Quantity:", "4", 0, 4, width=8, numeric=True)
        self.scan_entry = self._add_entry(frame, "Scan (ms):", "1000", 0, 6, width=8, numeric=True)
        
        self.btn_read_once = tk.Button(frame, text="📖 Read Once", command=self.read_once, bg="#2196F3", fg="white")
        self.btn_read_once.grid(row=1, column=0, columnspan=2, pady=5)
        self.btn_poll = tk.Button(frame, text="▶ Start Poll", command=self.toggle_poll, bg="#FF9800", fg="white")
        self.btn_poll.grid(row=1, column=2, columnspan=2, pady=5)

    def create_write_frame(self):
        frame = tk.LabelFrame(self.root, text="✏️ Ghi Register (FC 0x06)", bg="#2d2d2d", fg="white")
        frame.pack(fill="x", padx=10, pady=5)
        
        self.w_addr_entry = self._add_entry(frame, "Địa chỉ:", "3", 0, 0, width=8, numeric=True)
        self.w_val_entry = self._add_entry(frame, "Giá trị:", "1", 0, 2, width=10, numeric=True)
        
        tk.Button(frame, text="📝 Ghi", command=self.write_single, bg="#9C27B0", fg="white").grid(row=0, column=4, padx=10)
        self.lbl_write_status = tk.Label(frame, text="---", bg="#2d2d2d", fg="cyan")
        self.lbl_write_status.grid(row=0, column=5)

    def create_data_view(self):
        container = tk.Frame(self.root, bg="#1e1e1e")
        container.pack(fill="both", expand=True, padx=10, pady=5)
        self.tree = ttk.Treeview(container, columns=("Addr", "Val", "Meaning"), show="headings", height=8)
        self.tree.heading("Addr", text="Địa chỉ")
        self.tree.heading("Val", text="Giá trị thực")
        self.tree.heading("Meaning", text="Ý nghĩa")
        vsb = ttk.Scrollbar(container, orient="vertical", command=self.tree.yview)
        self.tree.configure(yscrollcommand=vsb.set)
        self.tree.pack(side="left", fill="both", expand=True)
        vsb.pack(side="right", fill="y")

    def create_log_view(self):
        frame = tk.LabelFrame(self.root, text="📜 Log", bg="#2d2d2d", fg="white")
        frame.pack(fill="both", expand=True, padx=10, pady=5)
        topbar = tk.Frame(frame, bg="#2d2d2d")
        topbar.pack(fill="x", padx=5, pady=5)
        self.auto_scroll_var = tk.BooleanVar(value=True)
        self.chk_auto = tk.Checkbutton(topbar, text="Tự cuộn", variable=self.auto_scroll_var, command=self._toggle_auto_scroll, bg="#2d2d2d", fg="white", selectcolor="#2d2d2d", activebackground="#2d2d2d")
        self.chk_auto.pack(side="left")
        btn_clear = tk.Button(topbar, text="🧹 Clear", command=self.clear_log, bg="#616161", fg="white")
        btn_clear.pack(side="right", padx=5)
        btn_save = tk.Button(topbar, text="💾 Save", command=self.save_log, bg="#455A64", fg="white")
        btn_save.pack(side="right")
        text_container = tk.Frame(frame, bg="#2d2d2d")
        text_container.pack(fill="both", expand=True)
        self.log_text = tk.Text(text_container, height=8, bg="#1a1a1a", fg="#00ff00")
        log_vsb = ttk.Scrollbar(text_container, orient="vertical", command=self.log_text.yview)
        self.log_text.configure(yscrollcommand=log_vsb.set)
        self.log_text.pack(side="left", fill="both", expand=True)
        log_vsb.pack(side="right", fill="y")

    def create_status_bar(self):
        frame = tk.Frame(self.root, bg="#2d2d2d")
        frame.pack(fill="x", padx=0, pady=(0, 0))
        self.lbl_footer = tk.Label(frame, text="Sẵn sàng", bg="#2d2d2d", fg="#cccccc", anchor="w")
        self.lbl_footer.pack(fill="x", padx=10)

    def _add_entry(self, parent, label, default, r, c, width=20, numeric=False):
        tk.Label(parent, text=label, bg="#2d2d2d", fg="white").grid(row=r, column=c, padx=5)
        if numeric:
            entry = tk.Entry(parent, width=width, validate='key', validatecommand=self._int_vcmd)
        else:
            entry = tk.Entry(parent, width=width)
        entry.insert(0, default)
        entry.grid(row=r, column=c+1, padx=5)
        return entry

    def log(self, msg):
        self.log_text.insert(tk.END, f"{time.strftime('%H:%M:%S')} - {msg}\n")
        if self.auto_scroll: self.log_text.see(tk.END)
        self.lbl_footer.config(text=msg)

    def clear_log(self):
        self.log_text.delete('1.0', tk.END)

    def save_log(self):
        content = self.log_text.get('1.0', tk.END)
        if not content.strip():
            messagebox.showinfo("Save Log", "Không có nội dung để lưu")
            return
        path = filedialog.asksaveasfilename(defaultextension=".txt", filetypes=[("Text Files", "*.txt"), ("All Files", "*.*")], title="Lưu log")
        if path:
            try:
                with open(path, 'w', encoding='utf-8') as f:
                    f.write(content)
                self.log(f"Đã lưu log: {path}")
            except Exception as e:
                messagebox.showerror("Save Log", str(e))

    def _toggle_auto_scroll(self):
        self.auto_scroll = bool(self.auto_scroll_var.get())

    def toggle_connection(self):
        try:
            if not self.vm.service.is_connected():
                self.vm.connect(self.ip_entry.get(), int(self.port_entry.get()))
                self.btn_connect.config(text="🔌 Disconnect", bg="#f44336")
                self.lbl_status.config(text="● Đã kết nối", fg="#4CAF50")
                self.log(f"Connected to {self.ip_entry.get()}")
                self.update_controls_state()
            else:
                self.vm.disconnect()
                self.polling = False
                if self.polling_job:
                    try:
                        self.root.after_cancel(self.polling_job)
                    except Exception:
                        pass
                    self.polling_job = None
                self.btn_connect.config(text="🔌 Connect", bg="#4CAF50")
                self.lbl_status.config(text="● Chưa kết nối", fg="red")
                self.log("Disconnected")
                self.update_controls_state()
        except Exception as e:
            self.log(f"Error: {e}")
            messagebox.showerror("Connection Error", str(e))

    def read_once(self):
        if not self.vm.service.is_connected():
            return
        try:
            sid = int(self.slave_entry.get())
            addr = int(self.addr_entry.get())
            qty = int(self.qty_entry.get())
            
            data = self.vm.read_data(sid, addr, qty)
            self.update_table(data)
            
            crc_msg = "✅ CRC Valid" if self.vm.last_crc_valid else "❌ CRC Invalid"
            self.log(f"Read {qty} regs. {crc_msg}")
            self.update_controls_state()
        except Exception as e:
            self.log(f"Read Error: {e}")

    def write_single(self):
        if not self.vm.service.is_connected():
            return
        try:
            sid = int(self.slave_entry.get())
            addr = int(self.w_addr_entry.get())
            val = int(self.w_val_entry.get())
            
            success = self.vm.write_data(sid, addr, val)
            if success:
                self.lbl_write_status.config(text=f"✅ Reg[{addr}]={val}", fg="#4CAF50")
                self.log(f"Write Success: Reg[{addr}] = {val}")
            else:
                self.lbl_write_status.config(text="❌ Failed", fg="red")
                self.log("Write Failed")
            self.update_controls_state()
        except Exception as e:
            self.log(f"Write Error: {e}")

    def update_table(self, data):
        self.tree.delete(*self.tree.get_children())
        for i, val in enumerate(data):
            meaning = f"Reg {i}"
            if i == 0: meaning = f"Temp: {val/10:.1f}°C"
            elif i == 1: meaning = f"Hum: {val/10:.1f}%"
            elif i == 2: meaning = f"Relay: {'ON' if val else 'OFF'}"
            self.tree.insert("", "end", values=(i, val, meaning))

    def toggle_poll(self):
        if not self.polling:
            if not self.vm.service.is_connected():
                return
            self.polling = True
            self.btn_poll.config(text="⏹ Stop", bg="#f44336")
            self.schedule_poll()
        else:
            self.polling = False
            if self.polling_job:
                try:
                    self.root.after_cancel(self.polling_job)
                except Exception:
                    pass
                self.polling_job = None
            self.btn_poll.config(text="▶ Start Poll", bg="#FF9800")

    def schedule_poll(self):
        if not self.polling or not self.vm.service.is_connected():
            return
        try:
            self.read_once()
        finally:
            try:
                interval = max(100, int(self.scan_entry.get()))
            except Exception:
                interval = 1000
            self.polling_job = self.root.after(interval, self.schedule_poll)

    def update_controls_state(self):
        connected = self.vm.service.is_connected()
        state = tk.NORMAL if connected else tk.DISABLED
        self.btn_read_once.config(state=state)
        self.btn_poll.config(state=state)
        self.w_addr_entry.config(state=state)
        self.w_val_entry.config(state=state)
        if not connected:
            self.lbl_write_status.config(text="---", fg="cyan")

    def _validate_int(self, value):
        if value == "":
            return True
        try:
            int(value)
            return True
        except ValueError:
            return False