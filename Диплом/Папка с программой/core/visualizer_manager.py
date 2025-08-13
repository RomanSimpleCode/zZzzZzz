
import tkinter as tk

class VisualizerManager:
    def __init__(self, canvas, log_callback):
        self.canvas = canvas
        self.log = log_callback
        self.tag = "Visualizer"

        # Позиция и иконка
        x, y, r = 470, 250, 22
        self.icon = canvas.create_oval(x - r, y - r, x + r, y + r, fill="lightgreen", tags=(self.tag,))
        self.label = canvas.create_text(x, y, text="Visualizer", font=("Arial", 8, "bold"), tags=(self.tag,))

        for item in (self.icon, self.label):
            canvas.tag_bind(item, "<Button-3>", self.show_context_menu)

        self.settings = {
            "displayRoutes": True,
            "displaySignals": False,
            "displayMobilityTrails": False
        }

    def show_context_menu(self, event):
        menu = tk.Menu(self.canvas, tearoff=0)
        menu.add_command(label="Настроить Visualizer", command=self.open_edit_window)
        try:
            menu.tk_popup(event.x_root, event.y_root)
        finally:
            menu.grab_release()

    def open_edit_window(self):
        win = tk.Toplevel(self.canvas)
        win.title("Настройки визуализатора")
        win.geometry("300x200")

        flags = {
            "displayRoutes": "Показывать маршруты",
            "displaySignals": "Показывать сигналы",
            "displayMobilityTrails": "Показывать траектории"
        }

        vars = {}
        for key, label in flags.items():
            var = tk.BooleanVar(value=self.settings[key])
            vars[key] = var
            tk.Checkbutton(win, text=label, variable=var).pack(anchor="w", padx=20, pady=5)

        def apply():
            for key in vars:
                self.settings[key] = vars[key].get()
            self.log("Параметры визуализатора обновлены.")
            win.destroy()

        tk.Button(win, text="Применить", command=apply).pack(pady=10)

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
