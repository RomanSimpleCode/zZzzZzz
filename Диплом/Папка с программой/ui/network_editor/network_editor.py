# ui/network_editor/network_editor.py

import tkinter as tk
from tkinter import messagebox
from tkinter import filedialog

from core.node_manager import NodeManager
from core.project_exporter import ProjectExporter
from core.radio_medium_manager import RadioMediumManager
from core.visualizer_manager import VisualizerManager

from ui.network_editor.editor_window import EditorWindow
from ui.network_editor.canvas_controller import CanvasController
from ui.network_editor.node_edit_window import NodeEditWindow

NODE_TYPE_OPTIONS = {
    "MANET": ["Мобильный узел", "Роутер", "Стационарный компьютер"],
    "VANET": ["Автомобиль"],
    "WSN": ["Сенсор", "Роутер"]
}

color_map = {
    "Мобильный узел": "blue",
    "Роутер": "green",
    "Стационарный компьютер": "darkblue",
    "Автомобиль": "red",
    "Сенсор": "gray"
}

class NetworkEditor:
    def __init__(self, master, path, network_name="MyNetwork"):
        self.root = master
        self.chosen_path = path
        self.traffic = []
        self.network_name = tk.StringVar(value=network_name)
        self.sim_time = tk.StringVar(value="100")
        self.sim_unit = tk.StringVar(value="s")
        self.network_type = tk.StringVar(value="MANET")
        self.mobility_model = tk.StringVar(value="RandomWaypointMobility")
        self.node_mobility_settings = {}  # расширенные параметры мобильности
        self.routing_protocol = tk.StringVar(value="AODV")

        self.gui = EditorWindow(master, self.handle_left_click)
        self.canvas = self.gui.canvas
        self.radio_medium = RadioMediumManager(self.canvas, self.gui.write_log)
        self.radio_medium.set_draggable(True)
        self.visualizer = VisualizerManager(self.canvas, self.gui.write_log)
        self.visualizer.set_draggable(True)

        self.node_manager = NodeManager(self.canvas, self.gui.write_log)
        self.canvas_controller = CanvasController(self.canvas, self.node_manager, self.open_edit_window)

        self.gui.btn_network_settings.config(command=self.open_network_settings)
        self.gui.btn_add_node.config(command=self.choose_node_type)
        self.gui.btn_delete_node.config(command=self.toggle_delete_mode)
        self.gui.btn_edit_node.config(command=self.toggle_edit_mode)
        self.gui.btn_transfer.config(command=self.toggle_transfer_mode)
        self.gui.btn_view_transfers.config(command=self.show_transfer_list)
        self.gui.btn_node_info.config(command=self.show_node_info_list)
        self.gui.export_button.config(command=self.export_project)
        self.gui.save_logs_button.config(command=self.save_logs_to_file)

        self.transfer_pair = []

    def handle_left_click(self, event):
        clicked_items = self.canvas.find_withtag("current")
        if not clicked_items:
            return

        tags = self.canvas.gettags(clicked_items[0])
        for tag in tags:
            if tag in self.node_manager.node_centers:
                if self.node_manager.delete_mode:
                    self.node_manager.delete_node(tag)
                    return
                if self.canvas_controller.edit_mode:
                    self.open_edit_window(tag)
                elif self.canvas_controller.transfer_mode:
                    if tag in self.transfer_pair:
                        return
                    self.transfer_pair.append(tag)
                    self.gui.write_log(f"Выбран {tag} для передачи данных")
                    if len(self.transfer_pair) == 2:
                        self.ask_transfer_details(self.transfer_pair[0], self.transfer_pair[1])
                        self.transfer_pair.clear()
                break

    def toggle_edit_mode(self):
        current = self.canvas_controller.edit_mode
        self.canvas_controller.set_edit_mode(not current)
        self.radio_medium.set_draggable(current)
        self.visualizer.set_draggable(current)
        self.gui.write_log(f"Режим редактирования: {'вкл' if not current else 'выкл'}")
        new_text = "Выход из редактирования" if not current else "Редактировать узел"
        self.gui.btn_edit_node.config(text=new_text)

    def toggle_delete_mode(self):
        current = self.node_manager.delete_mode
        self.radio_medium.set_draggable(current)
        self.visualizer.set_draggable(current)
        self.node_manager.toggle_delete_mode()
        new_text = "Выход из удаления" if not current else "Удалить узел"
        self.gui.btn_delete_node.config(text=new_text)

    def toggle_transfer_mode(self):
        current = self.canvas_controller.transfer_mode
        self.canvas_controller.set_transfer_mode(not current)
        self.transfer_pair = []
        new_text = "Выберите 2 узла" if not current else "Передача данных"
        self.gui.btn_transfer.config(text=new_text)
        self.gui.write_log(f"Режим передачи данных: {'вкл' if not current else 'выкл'}")

    def open_edit_window(self, tag):
        NodeEditWindow(
            master=self.root,
            tag=tag,
            node_manager=self.node_manager,
            mobility_model=self.mobility_model.get(),
            apply_callback=self.refresh_node_display
        )

    def refresh_node_display(self, tag):
        self.canvas.delete(tag)
        cx, cy = self.node_manager.node_centers[tag]
        radius = self.node_manager.node_radius[tag]

        node_w, node_h = 80, 40
        self.canvas.create_rectangle(cx - node_w//2, cy - node_h//2, cx + node_w//2, cy + node_h//2, tags=("node", tag))
        self.canvas.create_text(cx, cy, text=tag, tags=("node", tag))
        self.canvas.create_oval(
            cx - radius, cy - radius,
            cx + radius, cy + radius,
            outline="blue", dash=(3, 3), tags=("node", tag, "range"))

        self.gui.write_log(f"Обновлён узел: {tag}")

    def ask_transfer_details(self, source, target, prefill=None, index=None):
        # Проверка на допустимость типов узлов
        src_type = self.node_manager.node_types.get(source, "")
        dst_type = self.node_manager.node_types.get(target, "")
    
        if src_type == "Роутер":
            self.gui.write_log(f"Ошибка: Роутер ({source}) не может быть отправителем данных.")
            return
    
        if dst_type == "Роутер":
            self.gui.write_log(f"Ошибка: Роутер ({target}) не может быть приёмником данных.")
            return
    
        if dst_type == "Сенсор":
            self.gui.write_log(f"Ошибка: Сенсор ({target}) не может быть приёмником данных.")
            return

        window = tk.Toplevel(self.root)
        window.title("Параметры передачи")
        window.geometry("300x300")

        tk.Label(window, text=f"Отправитель: {source}").pack(pady=5)
        tk.Label(window, text=f"Получатель: {target}").pack(pady=5)

        tk.Label(window, text="Размер сообщения:").pack()
        size_var = tk.StringVar(value="512B")
        size_menu = tk.OptionMenu(window, size_var, "512B", "1024B", "1400B")
        size_menu.pack()

        tk.Label(window, text="Интервал отправки (сек):").pack()
        interval_var = tk.StringVar(value="1.0")
        interval_entry = tk.Entry(window, textvariable=interval_var)
        interval_entry.pack()

        tk.Label(window, text="Порт передачи:").pack()
        port_var = tk.StringVar(value="1000")
        port_entry = tk.Entry(window, textvariable=port_var)
        port_entry.pack()

        tk.Label(window, text="Тип приёмника:").pack()
        recv_type_var = tk.StringVar(value="UdpSink")
        recv_menu = tk.OptionMenu(window, recv_type_var, "UdpSink", "UdpEchoApp")
        recv_menu.pack()

        def save():
            transfer = {
                "source": source,
                "target": target,
                "length": size_var.get(),
                "interval": interval_var.get() + "s",
                "port": int(port_var.get()),
                "receiver_type": recv_type_var.get()
            }
        
            if index is not None:
                self.traffic[index] = transfer
                self.gui.write_log(f"Передача обновлена: {transfer}")
            else:
                self.traffic.append(transfer)
                self.gui.write_log(f"Передача добавлена: {transfer}")
        
            window.destroy()

        tk.Button(window, text="Сохранить", command=save).pack(pady=20)

        def submit():
            size = int(size_var.get())
            self.traffic.append({"source": source, "target": target, "size": size, "unit": "B", "original_size": size})
            self.gui.write_log(f"Передача: {source} → {target}, {size}B")
            window.destroy()

        tk.Button(window, text="OK", command=submit).pack(pady=10)

    def show_transfer_list(self):
        if not self.traffic:
            messagebox.showinfo("Передачи", "Нет заданных передач.")
            return
    
        win = tk.Toplevel(self.root)
        win.title("Список передач")
        win.geometry("450x350")
        win.resizable(False, False)
    
        tk.Label(win, text="Передачи данных", font=("Arial", 11, "bold")).pack(pady=10)
    
        frame = tk.Frame(win)
        frame.pack(fill=tk.BOTH, expand=True)
    
        canvas = tk.Canvas(frame)
        scrollbar = tk.Scrollbar(frame, orient="vertical", command=canvas.yview)
        scroll_frame = tk.Frame(canvas)
    
        scroll_frame.bind("<Configure>", lambda e: canvas.configure(scrollregion=canvas.bbox("all")))
        canvas.create_window((0, 0), window=scroll_frame, anchor="nw")
        canvas.configure(yscrollcommand=scrollbar.set)
    
        canvas.pack(side="left", fill="both", expand=True)
        scrollbar.pack(side="right", fill="y")
    
        for i, traffic in enumerate(self.traffic):
            item_frame = tk.Frame(scroll_frame)
            item_frame.pack(fill="x", pady=4, padx=5)
    
            # Заголовок — кто кому
            title = tk.Label(
                item_frame,
                text=f"{traffic['source']} → {traffic['target']}",
                font=("Arial", 10, "bold"),
                anchor="w"
            )
            title.pack(side="top", anchor="w")
    
            # Подпись — детали
            subtitle = tk.Label(
                item_frame,
                text=f"{traffic['length']}, interval: {traffic['interval']}, port: {traffic['port']}, recv: {traffic['receiver_type']}",
                font=("Arial", 9), fg="gray", anchor="w"
            )
            subtitle.pack(side="top", anchor="w", padx=10)
    
            # Кнопки
            btn_frame = tk.Frame(item_frame)
            btn_frame.pack(side="top", anchor="e", pady=2)
    
            def make_delete(index=i):
                def delete_item():
                    removed = self.traffic.pop(index)
                    self.gui.write_log(f"Удалена передача: {removed['source']} → {removed['target']}")
                    win.destroy()
                    self.show_transfer_list()
                return delete_item
    
            def make_edit(index=i):
                def edit_item():
                    transfer = self.traffic[index]
                    self.ask_transfer_details(
                        transfer['source'],
                        transfer['target'],
                        prefill=transfer,
                        index=index
                    )
                    win.destroy()
                return edit_item
    
            tk.Button(btn_frame, text="✎", width=3, command=make_edit()).pack(side="left", padx=2)
            tk.Button(btn_frame, text="✕", width=3, command=make_delete()).pack(side="left", padx=2)

    def export_project(self):
        exporter = ProjectExporter(
            network_name_var=self.network_name,
            node_manager=self.node_manager,
            node_centers=self.node_manager.node_centers,
            connections=self.node_manager.connections,
            traffic=self.traffic,
            chosen_path=self.chosen_path,
            log_callback=self.gui.write_log,
            sim_time_var=self.sim_time,
            sim_unit_var=self.sim_unit,
            node_radius=self.node_manager.node_radius,
            radio_medium_settings=self.radio_medium.settings,
            visualizer_settings=self.visualizer.settings,
            node_types=self.node_manager.node_types,
            node_settings=self.node_manager.node_settings,
            node_mobility=self.node_manager.node_mobility,
            routing_protocol=self.routing_protocol.get()
        )
        exporter.export_project_structure()

    def open_network_settings(self):
        def update_mobility_options(*args):
            type_to_mobility = {
                "MANET": ["RandomWaypointMobility", "MassMobility", "LinearMobility"],
                "VANET": ["LinearMobility"],
                "WSN": ["StationaryMobility"]
            }
            options = type_to_mobility.get(temp_network_type.get(), ["RandomWaypointMobility"])
            temp_mobility_model.set(options[0])
    
            mobility_menu["menu"].delete(0, "end")
            for opt in options:
                mobility_menu["menu"].add_command(label=opt, command=tk._setit(temp_mobility_model, opt))
    
        def apply_settings():
            self.network_name.set(temp_name.get())
            self.sim_time.set(temp_time.get())
            self.sim_unit.set(temp_unit.get())
            self.network_type.set(temp_network_type.get())
            self.mobility_model.set(temp_mobility_model.get())
            self.routing_protocol.set(temp_routing_protocol.get())

            log_message = (
                f"Настройки проекта обновлены:\n"
                f"- Имя сети: {self.network_name.get()}\n"
                f"- Время симуляции: {self.sim_time.get()} {self.sim_unit.get()}\n"
                f"- Тип сети: {self.network_type.get()}\n"
                f"- Протокол мобильности: {self.mobility_model.get()}"
                f"- Протокол маршрутизации: {self.routing_protocol.get()}"
            )
            self.gui.write_log(log_message)
            settings_win.destroy()

        settings_win = tk.Toplevel(self.root)
        settings_win.title("Настройки проекта")
        settings_win.geometry("300x450")
    
        # Временные переменные
        temp_name = tk.StringVar(value=self.network_name.get())
        temp_time = tk.StringVar(value=self.sim_time.get())
        temp_unit = tk.StringVar(value=self.sim_unit.get())
        temp_network_type = tk.StringVar(value=self.network_type.get())
        temp_mobility_model = tk.StringVar(value=self.mobility_model.get())
        temp_routing_protocol = tk.StringVar(value=self.routing_protocol.get() if hasattr(self, "routing_protocol") else "AODV")

        # Имя сети
        tk.Label(settings_win, text="Имя сети:").pack(pady=(10, 0))
        tk.Entry(settings_win, textvariable=temp_name).pack()
    
        # Время симуляции
        tk.Label(settings_win, text="Время симуляции:").pack(pady=(10, 0))
        tk.Entry(settings_win, textvariable=temp_time).pack()
    
        # Единица времени
        tk.Label(settings_win, text="Единица времени:").pack(pady=(10, 0))
        time_units = ["s", "min", "h"]
        tk.OptionMenu(settings_win, temp_unit, *time_units).pack()

        # Протокол маршрутизации
        tk.Label(settings_win, text="Протокол маршрутизации:").pack(pady=(10, 0))
        tk.OptionMenu(settings_win, temp_routing_protocol, "AODV", "DSDV").pack()

        # Тип сети
        tk.Label(settings_win, text="Тип сети:").pack(pady=(10, 0))
        network_types = ["MANET", "VANET", "WSN"]
        network_menu = tk.OptionMenu(settings_win, temp_network_type, *network_types)
        network_menu.pack()
        temp_network_type.trace_add("write", update_mobility_options)

        # Протокол мобильности
        tk.Label(settings_win, text="Протокол мобильности:").pack(pady=(10, 0))
        mobility_menu = tk.OptionMenu(settings_win, temp_mobility_model, temp_mobility_model.get())
        mobility_menu.pack()

        if self.node_manager.node_centers:
            network_menu.config(state="disabled")
            mobility_menu.config(state="disabled")

        update_mobility_options()
    
        # Кнопка применить
        tk.Button(settings_win, text="Применить", command=apply_settings).pack(pady=20)

    def choose_node_type(self):
        type_options = {
            "MANET": ["Мобильный узел", "Роутер", "Стационарный компьютер"],
            "VANET": ["Автомобиль"],
            "WSN": ["Сенсор", "Роутер"]
        }

        current_network_type = self.network_type.get()
        available_types = type_options.get(current_network_type, ["Мобильный узел"])

        win = tk.Toplevel(self.root)
        win.title("Выбор типа узла")
        win.geometry("300x150")
        win.resizable(False, False)

        tk.Label(win, text=f"Тип сети: {current_network_type}", font=("Arial", 10, "bold")).pack(pady=(10, 5))
        tk.Label(win, text="Выберите тип узла:").pack()

        selected_type = tk.StringVar(value=available_types[0])
        tk.OptionMenu(win, selected_type, *available_types).pack()

        def confirm():
            node_type = selected_type.get()
            self.node_manager.add_adhoc_node(node_type, self.mobility_model.get())
            self.gui.write_log(f"Добавлен узел типа: {node_type}")
            win.destroy()

        tk.Button(win, text="OK", command=confirm).pack(pady=10)

    def save_logs_to_file(self):
        log_content = self.gui.log_text.get("1.0", tk.END).strip()
        if not log_content:
            messagebox.showinfo("Логи", "Нет логов для сохранения.")
            return
    
        file_path = filedialog.asksaveasfilename(defaultextension=".txt", filetypes=[("Text Files", "*.txt")])
        if file_path:
            with open(file_path, "w", encoding="utf-8") as f:
                f.write(log_content)
            self.gui.write_log(f"Логи сохранены в: {file_path}")

    def show_node_info_list(self):
        win = tk.Toplevel(self.root)
        win.title("Информация об узлах")
        win.geometry("250x400")
        win.resizable(False, False)
    
        tk.Label(win, text="Список узлов", font=("Arial", 11, "bold")).pack(pady=10)
    
        frame = tk.Frame(win)
        frame.pack(fill=tk.BOTH, expand=True)
    
        canvas = tk.Canvas(frame)
        scrollbar = tk.Scrollbar(frame, orient="vertical", command=canvas.yview)
        scroll_frame = tk.Frame(canvas)
    
        scroll_frame.bind("<Configure>", lambda e: canvas.configure(scrollregion=canvas.bbox("all")))
        canvas.create_window((0, 0), window=scroll_frame, anchor="nw")
        canvas.configure(yscrollcommand=scrollbar.set)
    
        canvas.pack(side="left", fill="both", expand=True)
        scrollbar.pack(side="right", fill="y")
    
        for tag, type_name in self.node_manager.node_types.items():
            item_frame = tk.Frame(scroll_frame, bd=1, relief="solid", padx=5, pady=5)
            item_frame.pack(fill="x", padx=5, pady=3)
    
            tk.Label(item_frame, text=f"{tag} ({type_name})", font=("Arial", 10, "bold")).pack(anchor="w")
            radius = self.node_manager.node_radius.get(tag, 0)
            tk.Label(item_frame, text=f"Радиус действия: {radius}", fg="gray").pack(anchor="w")
    
            btn_frame = tk.Frame(item_frame)
            btn_frame.pack(anchor="e", pady=3)
    
            def make_edit(t=tag):
                return lambda: (win.destroy(), self.open_edit_window(t))
    
            def make_delete(t=tag):
                def delete():
                    self.node_manager.delete_node(t)
                    win.destroy()
                    self.show_node_info_list()
                return delete

            tk.Button(btn_frame, text="✎", width=3, command=make_edit()).pack(side="left", padx=2)
            tk.Button(btn_frame, text="✕", width=3, command=make_delete()).pack(side="left", padx=2)
