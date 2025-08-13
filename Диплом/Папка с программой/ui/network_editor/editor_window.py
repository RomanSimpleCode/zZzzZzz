# ui/network_editor/editor_window.py
import tkinter as tk

class EditorWindow:
    def __init__(self, master, on_canvas_click):
        self.editor_window = tk.Toplevel(master)
        self.editor_window.title("Редактор сети")
        self.editor_window.geometry("1000x600")
        self.editor_window.resizable(False, False)

        main_frame = tk.Frame(self.editor_window)
        main_frame.pack(fill=tk.BOTH, expand=True)

        self.canvas = tk.Canvas(main_frame, bg="light gray", width=700, height=500)
        self.canvas.pack(side=tk.LEFT, fill=tk.BOTH, expand=True)
        self.canvas.bind("<Button-1>", on_canvas_click)

        self.palette_frame = tk.Frame(main_frame, width=300, bg="white", relief=tk.GROOVE, borderwidth=2)
        self.palette_frame.pack(side=tk.RIGHT, fill=tk.Y)

        self.bottom_button_frame = tk.Frame(self.palette_frame, bg="white")
        self.bottom_button_frame.pack(side=tk.BOTTOM, pady=10, anchor="s", fill=tk.X)

        self._build_palette()

    def _build_palette(self):
        self.btn_network_settings = tk.Button(self.palette_frame, text="Настройки проекта", width=25)
        self.btn_network_settings.pack(pady=10)

        self.btn_add_node = tk.Button(self.palette_frame, text="Добавить новый узел", width=25)
        self.btn_add_node.pack(pady=10)

        self.btn_delete_node = tk.Button(self.palette_frame, text="Удалить узел", width=25)
        self.btn_delete_node.pack(pady=10)

        self.btn_edit_node = tk.Button(self.palette_frame, text="Редактировать узел", width=25)
        self.btn_edit_node.pack(pady=10)

        self.btn_transfer = tk.Button(self.palette_frame, text="Передача данных", width=25)
        self.btn_transfer.pack(pady=5)

        self.btn_view_transfers = tk.Button(self.palette_frame, text="Список передач", width=25)
        self.btn_view_transfers.pack(pady=5)

        self.btn_node_info = tk.Button(self.palette_frame, text="Информация об узлах", width=25)
        self.btn_node_info.pack(pady=5)

        self.save_logs_button = tk.Button(self.bottom_button_frame, text="Сохранить логи", width=25)
        self.save_logs_button.pack(pady=(5, 0))

        self.export_button = tk.Button(self.bottom_button_frame, text="Экспортировать проект", width=25)
        self.export_button.pack(pady=(20, 10))

        self.log_text = tk.Text(self.editor_window, height=6, bg="white", font=("Arial", 9))
        self.log_text.pack(side=tk.BOTTOM, fill=tk.X)
        self.log_text.configure(state=tk.DISABLED)

    def write_log(self, message):
        self.log_text.configure(state=tk.NORMAL)
        current = self.log_text.get("1.0", tk.END)
        self.log_text.delete("1.0", tk.END)
        self.log_text.insert("1.0", f"{message}\n{current}")
        self.log_text.configure(state=tk.DISABLED)
