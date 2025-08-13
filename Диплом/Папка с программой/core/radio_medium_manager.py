
import tkinter as tk

class RadioMediumManager:
    def __init__(self, canvas, log_callback):
        self.canvas = canvas
        self.log = log_callback
        self.tag = "RadioMedium"

        # Центр поля
        x, y, r = 350, 250, 25
        self.icon = canvas.create_oval(x - r, y - r, x + r, y + r, fill="gold", tags=(self.tag,))
        self.label = canvas.create_text(x, y, text="Radio", font=("Arial", 9, "bold"), tags=(self.tag,))

        # Обработчики
        for item in (self.icon, self.label):
            canvas.tag_bind(item, "<Button-3>", self.show_context_menu)

        self.settings = {
            "typename": "IdealRadioMedium"
        }

    def show_context_menu(self, event):
        menu = tk.Menu(self.canvas, tearoff=0)
        menu.add_command(label="Редактировать RadioMedium", command=self.open_edit_window)
        try:
            menu.tk_popup(event.x_root, event.y_root)
        finally:
            menu.grab_release()

    def open_edit_window(self):
        win = tk.Toplevel(self.canvas)
        win.title("Настройки RadioMedium")
        win.geometry("300x220")

        # Bitrate
        tk.Label(win, text="Скорость передачи (Bitrate):").pack(pady=(10, 0))
        bitrate_var = tk.StringVar(value=self.settings.get("bitrate", "2Mbps"))
        tk.Entry(win, textvariable=bitrate_var).pack()

        # MAC Header Length
        tk.Label(win, text="Длина заголовка MAC-кадра (MAC Header Length):").pack(pady=(10, 0))
        mac_header_var = tk.StringVar(value=self.settings.get("mac_header", "20B"))
        tk.Entry(win, textvariable=mac_header_var).pack()

        # TX Header Length
        tk.Label(win, text="Длина заголовка передатчика (TX Header Length):").pack(pady=(10, 0))
        tx_header_var = tk.StringVar(value=self.settings.get("tx_header", "96b"))
        tk.Entry(win, textvariable=tx_header_var).pack()

        def apply():
            self.settings["bitrate"] = bitrate_var.get()
            self.settings["mac_header"] = mac_header_var.get()
            self.settings["tx_header"] = tx_header_var.get()
            self.log("Настройки RadioMedium обновлены.")
            win.destroy()

        tk.Button(win, text="Применить", command=apply).pack(pady=20)

    def set_draggable(self, enabled):
        if enabled:
            for item in (self.icon, self.label):
                self.canvas.tag_bind(item, "<Button-1>", self.on_press)
                self.canvas.tag_bind(item, "<B1-Motion>", self.on_drag)
                self.canvas.tag_bind(item, "<ButtonRelease-1>", self.on_release)
        else:
            for item in (self.icon, self.label):
                self.canvas.tag_unbind(item, "<Button-1>")
                self.canvas.tag_unbind(item, "<B1-Motion>")
                self.canvas.tag_unbind(item, "<ButtonRelease-1>")

    def on_press(self, event):
        self.drag_data = {"x": event.x, "y": event.y}

    def on_drag(self, event):
        dx = event.x - self.drag_data["x"]
        dy = event.y - self.drag_data["y"]
        for item in (self.icon, self.label):
            self.canvas.move(item, dx, dy)
        self.drag_data["x"] = event.x
        self.drag_data["y"] = event.y

    def on_release(self, event):
        self.drag_data = None
