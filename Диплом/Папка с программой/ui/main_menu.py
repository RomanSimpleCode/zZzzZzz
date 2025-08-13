# ui/main_menu.py

import tkinter as tk
import os
from tkinter import filedialog, messagebox
from ui.network_editor.network_editor import NetworkEditor

AUTHOR_SIGNATURE = "Создатель: Конюхов Роман Дмитриевич\nгруппа 4412"
WINDOW_TITLE = "OMNeT++ Network Configuration"

class MainMenu:
    def __init__(self, root):
        self.root = root
        self.root.title("OMNeT++ Menu")
        self.root.geometry("600x500")
        self.root.resizable(False, False)
        self.clear_widgets = []
        self.create_main_menu()

    def create_main_menu(self):
        self.clear_menu()

        self.add_title()
        self.add_button("Создать новую сеть", self.create_new_network)
        self.add_button("Выход", self.root.quit)
        self.add_author_signature()

    def add_title(self):
        title_label = tk.Label(self.root, text=WINDOW_TITLE, font=("Helvetica", 16, "bold"))
        title_label.pack(pady=30)
        self.clear_widgets.append(title_label)

    def add_button(self, text, command):
        button = tk.Button(self.root, text=text, width=35, command=command)
        button.pack(pady=10)
        self.clear_widgets.append(button)

    def add_author_signature(self):
        label = tk.Label(
            self.root,
            text=AUTHOR_SIGNATURE,
            font=("Arial", 8),
            anchor="se",
            justify="right"
        )
        label.place(relx=1.0, rely=1.0, x=-10, y=-10, anchor="se")
        self.clear_widgets.append(label)

    def clear_menu(self):
        for widget in self.clear_widgets:
            widget.destroy()
        self.clear_widgets.clear()

    def create_new_network(self):
        self.is_new_network = True
        self.choosing_a_path()

    def edit_network(self):
        self.is_new_network = False
        self.choosing_a_path()

    def choosing_a_path(self):
        self.clear_menu()
        self.add_title()
        self.add_author_signature()

        label = tk.Label(self.root, text="Выберите путь", font=("Helvetica", 12))
        label.place(x=20, y=100)
        self.clear_widgets.append(label)

        self.path_var = tk.StringVar()
        entry = tk.Entry(self.root, textvariable=self.path_var, width=30)
        entry.place(x=140, y=102)
        self.clear_widgets.append(entry)

        browse_btn = tk.Button(self.root, text="Browse", command=self.browse_folder)
        browse_btn.place(x=330, y=98)
        self.clear_widgets.append(browse_btn)

        done_btn = tk.Button(self.root, text="Готово", width=10, command=self.validate_path)
        done_btn.place(x=140, y=140)
        self.clear_widgets.append(done_btn)

        back_btn = tk.Button(self.root, text="Назад", width=10, command=self.create_main_menu)
        back_btn.place(x=20, y=450)
        self.clear_widgets.append(back_btn)

    def browse_folder(self):
        folder = filedialog.askdirectory()
        if folder:
            self.path_var.set(folder)

    def validate_path(self):
        path = self.path_var.get().strip()
        if not path:
            messagebox.showerror("Ошибка", "Путь не может быть пустым.")
            return
        if not os.path.isdir(path):
            messagebox.showerror("Ошибка", "Указанный путь не является директорией.")
            return

        self.chosen_path = path
        messagebox.showinfo("Успех", f"Выбран путь: {path}")
        NetworkEditor(self.root, path)
