# ui/network_editor/node_edit_window.py

import tkinter as tk
from tkinter import messagebox

class NodeEditWindow:
    def __init__(self, master, tag, node_manager, mobility_model, apply_callback=None):
        self.tag = tag
        self.node_manager = node_manager
        self.apply_callback = apply_callback

        self.window = tk.Toplevel(master)
        self.window.title(f"Редактировать узел: {tag}")
        self.window.geometry("200x430")
        self.window.resizable(False, False)

        # Данные узла
        cx, cy = self.node_manager.node_centers.get(tag, (0, 0))
        radius = self.node_manager.node_radius.get(tag, 150)
        mobility = self.node_manager.node_mobility.get(tag, {})

        immobile = mobility.get("immobile", True)
        speed = mobility.get("speed", 0.0)
        direction = mobility.get("direction", 0)

        # Тип узла
        type_name = self.node_manager.node_types.get(tag, "Неизвестно")
        settings = self.node_manager.node_settings.get(tag, {})
        
        show_speed = "speed" in settings and mobility_model in ["MassMobility", "RandomWaypointMobility", "LinearMobility"]
        show_direction = "direction" in settings and mobility_model == "LinearMobility"

        # Переменные для формы
        self.name_var = tk.StringVar(value=tag)
        self.radius_var = tk.IntVar(value=radius)
        self.x_var = tk.IntVar(value=int(cx))
        self.y_var = tk.IntVar(value=int(cy))
        self.immobile_var = tk.BooleanVar(value=immobile)
        self.speed_var = tk.DoubleVar(value=speed)
        self.direction_var = tk.IntVar(value=direction)

        # Построение формы
        tk.Label(self.window, text=f"Тип узла: {type_name}").pack(pady=(5, 2))
        tk.Entry(self.window, textvariable=self.name_var).pack()

        tk.Label(self.window, text="Радиус").pack()
        tk.Entry(self.window, textvariable=self.radius_var).pack()

        tk.Label(self.window, text="Координата X").pack()
        tk.Entry(self.window, textvariable=self.x_var).pack()

        tk.Label(self.window, text="Координата Y").pack()
        tk.Entry(self.window, textvariable=self.y_var).pack()

        if "speed" in settings:
            tk.Checkbutton(self.window, text="Неподвижен", variable=self.immobile_var, command=self.toggle_mobility_fields).pack(pady=5)
        
            if show_speed:
                tk.Label(self.window, text="Скорость (м/с)").pack()
                self.speed_entry = tk.Entry(self.window, textvariable=self.speed_var)
                self.speed_entry.pack()
            else:
                self.speed_entry = None
        
            if show_direction:
                tk.Label(self.window, text="Направление (0–359°)").pack()
                self.direction_spin = tk.Spinbox(self.window, from_=0, to=359, textvariable=self.direction_var)
                self.direction_spin.pack()
            else:
                self.direction_spin = None
        else:
            self.speed_entry = None
            self.direction_spin = None

        self.toggle_mobility_fields()

        # Дополнительные mobility-поля
        self.mobility_params_frame = tk.Frame(self.window)
        self.mobility_params_frame.pack()

        self.mobility_entries = {}
        mobility_params = self.node_manager.node_mobility_params.get(tag, {})
        self.populate_mobility_fields(mobility_params, enabled=not immobile)

        tk.Button(self.window, text="Применить", command=self.apply_changes).pack(pady=15)

    def toggle_mobility_fields(self):
        state = tk.DISABLED if self.immobile_var.get() else tk.NORMAL
        if self.speed_entry:
            self.speed_entry.config(state=state)
        if self.direction_spin:
            self.direction_spin.config(state=state)
        for entry in getattr(self, 'mobility_entries', {}).values():
            entry.config(state=state)

    def apply_changes(self):
        try:
            new_x = float(self.x_var.get())
            new_y = float(self.y_var.get())
            new_radius = float(self.radius_var.get())
        except ValueError:
            messagebox.showerror("Ошибка", "Координаты и радиус должны быть числами")
            return

        new_tag = self.name_var.get().strip() or self.tag
        current_tag = self.tag

        dx = new_x - self.node_manager.node_centers[current_tag][0]
        dy = new_y - self.node_manager.node_centers[current_tag][1]

        for item in self.node_manager.canvas.find_withtag(current_tag):
            self.node_manager.canvas.move(item, dx, dy)

        self.node_manager.node_centers[current_tag] = (new_x, new_y)
        self.node_manager.update_node_radius(current_tag, new_radius)
        self.node_manager.set_mobility(
            current_tag,
            immobile=self.immobile_var.get(),
            speed=self.speed_var.get(),
            direction=self.direction_var.get()
        )
        self.node_manager.update_connections()

        if new_tag != current_tag:
            self.node_manager.rename_node(current_tag, new_tag)

        self.save_mobility_params()

        if self.apply_callback:
            self.apply_callback(new_tag)

        self.window.destroy()

    def on_mobility_change(self, selected_type):
        for widget in self.mobility_params_frame.winfo_children():
            widget.destroy()
    
        default_params = {
            "MassMobility": {"speed": 3.0},
            "LinearMobility": {"speed": 5.0, "angle": 0.0},
            "RandomWaypointMobility": {"speed": 2.0, "updateInterval": 1.0, "targetPositionX": 100.0, "targetPositionY": 100.0}
        }
        self.populate_mobility_fields(default_params.get(selected_type, {}))
    
    def populate_mobility_fields(self, params, enabled=True):
        skip_keys = {"speed", "direction", "immobile", "mobility_type"}
        param_labels = {
            "angleDelta": "Изменение угла (°)",
            "updateInterval": "Интервал обновления (с)",
            "changeInterval": "Интервал смены направления"
        }

        self.mobility_entries = {}
        for key, value in params.items():
            if key in skip_keys:
                continue
            label_text = param_labels.get(key, key)
            tk.Label(self.mobility_params_frame, text=label_text).pack()
            entry = tk.Entry(self.mobility_params_frame)
            entry.insert(0, str(value))
            if not enabled:
                entry.configure(state="disabled")
            entry.pack()
            self.mobility_entries[key] = entry

    def save_mobility_params(self):
        selected_type = self.node_manager.node_mobility_params.get(self.tag, {}).get("mobility_type", "MassMobility")
        params = {"mobility_type": selected_type}
        for key, entry in self.mobility_entries.items():
            value = entry.get()
            try:
                value = float(value)
            except ValueError:
                pass  # оставить строку как есть (например, "normal(5s, 0.1s)")
            params[key] = value
        self.node_manager.node_mobility_params[self.tag] = params
