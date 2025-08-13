
# Точка входа

import tkinter as tk
from ui.main_menu import MainMenu  # Здесь Main — это твой основной GUI-класс из main_menu.py

def main():
    root = tk.Tk()
    app = MainMenu(root)
    root.mainloop()

if __name__ == "__main__":
    main()
