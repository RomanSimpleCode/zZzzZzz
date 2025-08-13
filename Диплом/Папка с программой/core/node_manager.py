
# Логика работы с узлами

import random
from tkinter import messagebox

DEFAULT_NODE_SETTINGS = {
    "Мобильный узел": {
        "radius": 150,
        "speed": 3.0,
        "direction": 0.0,
        "immobile": False,
    },
    "Автомобиль": {
        "radius": 200,
        "speed": 8.0,
        "direction": 0.0,
        "immobile": False,
    },
    "Сенсор": {
        "radius": 100,
        "immobile": True,
    },
    "Роутер": {
        "radius": 200,
        "immobile": True,
    },
    "Стационарный компьютер": {
        "radius": 150,
        "immobile": True,
    }
}

TYPE_NAME_MAP = {
    "Мобильный узел": "MobileNode",
    "Автомобиль": "Car",
    "Сенсор": "Sensor",
    "Роутер": "Router",
    "Стационарный компьютер": "PC"
}

class NodeManager:
    def __init__(self, canvas, log_callback):
        self.canvas = canvas
        self.log = log_callback
        self.node_count = 0
        self.node_centers = {}
        self.node_radius = {}
        self.connections = []
        self.drag_enabled = True
        self.selected_node_for_connection = None
        self.transfer_pair = []
        self.delete_mode = False
        self.btn_delete_node = None
        self.node_types = {}
        self.node_mobility = {}
        self.node_settings = {}
        self.movable_nodes = set()

    def add_adhoc_node(self, type_name, mobility_model="StationaryMobility"):
        width, height = 700, 450
        node_w, node_h = 80, 40
    
        existing = self.canvas.find_all()
        for _ in range(100):
            x = random.randint(0, width - node_w)
            y = random.randint(0, height - node_h)
    
            overlap = False
            for item in existing:
                coords = self.canvas.coords(item)
                if len(coords) == 4:
                    x1, y1, x2, y2 = coords
                    if not (x + node_w < x1 or x > x2 or y + node_h < y1 or y > y2):
                        overlap = True
                        break
    
            if not overlap:
                english_name = TYPE_NAME_MAP.get(type_name, "Node")

                # Собираем занятые номера
                used_indices = set()
                for tag in self.node_centers:
                    if tag.startswith(english_name):
                        suffix = tag[len(english_name):]
                        if suffix.isdigit():
                            used_indices.add(int(suffix))
                
                # Находим первый свободный номер
                index = 1
                while index in used_indices:
                    index += 1
                
                tag = f"{english_name}{index}"
                label = tag

                rect = self.canvas.create_rectangle(x, y, x + node_w, y + node_h, tags=("node", tag))
                text = self.canvas.create_text(x + node_w // 2, y + node_h // 2, text=label, tags=("node", tag))

                self.node_centers[tag] = (x + node_w // 2, y + node_h // 2)
                radius = DEFAULT_NODE_SETTINGS.get(type_name, {}).get("radius", 150)
                self.node_radius[tag] = radius
                self.node_types[tag] = type_name
                # Определим подвижные типы
                movable_types = {"MobileNode"}
                if type_name in movable_types:
                    self.movable_nodes.add(tag)
                cx, cy = self.node_centers[tag]

                for other_tag, (ox, oy) in self.node_centers.items():
                    if other_tag == tag:
                        continue
                    dist = ((cx - ox) ** 2 + (cy - oy) ** 2) ** 0.5
                    r1 = self.node_radius.get(tag, radius)
                    r2 = self.node_radius.get(other_tag, radius)
                    if dist <= max(r1, r2):
                        pair = tuple(sorted((tag, other_tag)))
                        if pair not in self.connections:
                            self.connections.append(pair)
                            self.draw_connection(pair[0], pair[1])
                            self.log(f"Автосоединение: {pair[0]} ↔ {pair[1]}")
    
                self.canvas.create_oval(
                    cx - radius, cy - radius,
                    cx + radius, cy + radius,
                    outline="blue", dash=(3, 2), tags=("range", tag)
                )
    
                for item in (rect, text):
                    self.canvas.tag_bind(item, "<Button-1>", self.on_node_press)
                    self.canvas.tag_bind(item, "<B1-Motion>", self.on_node_drag)
                    self.canvas.tag_bind(item, "<Button-3>", self.on_node_right_click)
                    self.canvas.tag_bind(item, "<ButtonRelease-1>", self.on_node_release)
    
                self.log(f"Добавлен {type_name}: {label}")
                self.node_mobility[tag] = {
                    "immobile": True,
                    "speed": 0.0,
                    "direction": 0.0,
                }
                self.node_settings[tag] = DEFAULT_NODE_SETTINGS.get(type_name, {}).copy()
                # Определим mobility-протокол и параметры по умолчанию
                if mobility_model == "RandomWaypointMobility":
                    mobility_params = {
                        "mobility_type": "RandomWaypointMobility",
                        "speed": DEFAULT_NODE_SETTINGS[type_name].get("speed", 2.0),
                        "updateInterval": 1.0
                    }
                elif mobility_model == "MassMobility":
                    mobility_params = {
                        "mobility_type": "MassMobility",
                        "speed": DEFAULT_NODE_SETTINGS[type_name].get("speed", 2.0),
                        "angleDelta": 10.0,
                        "updateInterval": 1.0,
                        "changeInterval": "normal(5s, 0.1s)"
                    }
                elif mobility_model == "LinearMobility":
                    mobility_params = {
                        "mobility_type": "LinearMobility",
                        "speed": DEFAULT_NODE_SETTINGS[type_name].get("speed", 2.0),
                        "angle": 0.0
                    }
                else:
                    mobility_params = {}  # или None, если неподвижен

                # Сохраняем mobility-параметры
                if not hasattr(self, 'node_mobility_params'):
                    self.node_mobility_params = {}
                self.node_mobility_params[tag] = mobility_params

                return

        messagebox.showwarning("Предупреждение", "Не удалось разместить узел без перекрытия.")

    def toggle_delete_mode(self):
        self.delete_mode = not self.delete_mode
        if self.delete_mode:
            self.log("Режим удаления узлов ВКЛЮЧЁН")
        else:
            self.log("Режим удаления узлов ВЫКЛЮЧЕН")

    def on_node_press(self, event):
        if not self.drag_enabled:
            return

        item = self.canvas.find_withtag("current")
        if not item:
            return
        tags = self.canvas.gettags(item[0])
        if len(tags) < 2:
            return
        tag = tags[1]

        if self.delete_mode:
            self.delete_node(tag)
            self.log(f"Удалён {tag}")
            return

        self.drag_data = {"tag": tag, "x": event.x, "y": event.y, "is_dragging": True}

    def on_node_drag(self, event):
        if not self.drag_enabled:
            return

        if not hasattr(self, "drag_data") or not self.drag_data.get("is_dragging"):
            return
        dx = event.x - self.drag_data["x"]
        dy = event.y - self.drag_data["y"]
        tag = self.drag_data["tag"]

        for item in self.canvas.find_withtag(tag):
            self.canvas.move(item, dx, dy)

        coords = self.canvas.coords(tag)
        if len(coords) >= 2:
            cx = (coords[0] + coords[2]) / 2
            cy = (coords[1] + coords[3]) / 2
            self.node_centers[tag] = (cx, cy)

        self.drag_data["x"] = event.x
        self.drag_data["y"] = event.y

    def on_node_release(self, event):
        if hasattr(self, "drag_data") and self.drag_data.get("is_dragging"):
            tag = self.drag_data.get("tag")
            self.drag_data["is_dragging"] = False
            self.log(f"Перемещён {tag}")
            self.update_connections()

    def on_node_right_click(self, event):
        item = self.canvas.find_withtag("current")[0]
        tag = self.canvas.gettags(item)[1]

        if getattr(self, 'transfer_mode', False):
            if tag in self.transfer_pair:
                return
            self.transfer_pair.append(tag)
            self.log(f"Выбран {tag} для передачи")
            if len(self.transfer_pair) == 2:
                src, dst = self.transfer_pair
                self.ask_transfer_details(src, dst)
                self.transfer_pair.clear()
            return

        if self.selected_node_for_connection is None:
            self.selected_node_for_connection = tag
            self.log(f"Выбран {tag} для соединения")
        elif self.selected_node_for_connection != tag:
            node1, node2 = self.selected_node_for_connection, tag
            self.selected_node_for_connection = None

    def delete_node(self, tag):
        # Удалить визуальные элементы
        for item in self.canvas.find_withtag(tag):
            self.canvas.delete(item)
        for item in self.canvas.find_withtag("range"):
            if tag in self.canvas.gettags(item):
                self.canvas.delete(item)

        # Удалить связи на холсте
        to_remove = [pair for pair in self.connections if tag in pair]
        for pair in to_remove:
            self.connections.remove(pair)
            line_tag1 = f"conn_{pair[0]}_{pair[1]}"
            line_tag2 = f"conn_{pair[1]}_{pair[0]}"
            for item in self.canvas.find_withtag(line_tag1):
                self.canvas.delete(item)
            for item in self.canvas.find_withtag(line_tag2):
                self.canvas.delete(item)

        # Удалить данные
        self.node_centers.pop(tag, None)
        self.node_radius.pop(tag, None)
        self.node_mobility.pop(tag, None)
        self.log(f"Удалён узел {tag} и его соединения")

    def draw_connection(self, tag1, tag2):
        if tag1 not in self.node_centers or tag2 not in self.node_centers:
            return
        x1, y1 = self.node_centers[tag1]
        x2, y2 = self.node_centers[tag2]
        line_tag = f"conn_{tag1}_{tag2}"
        self.canvas.create_line(
            x1, y1, x2, y2,
            fill="black", width=2,
            tags=("connection", line_tag)
        )

    def update_connections(self):
        existing_pairs = set(self.connections)
        self.canvas.delete("connection")
        self.connections.clear()
    
        tags = list(self.node_centers.keys())
        for i in range(len(tags)):
            for j in range(i + 1, len(tags)):
                tag1, tag2 = tags[i], tags[j]
                cx1, cy1 = self.node_centers[tag1]
                cx2, cy2 = self.node_centers[tag2]
                dist = ((cx1 - cx2) ** 2 + (cy1 - cy2) ** 2) ** 0.5
                pair = tuple(sorted((tag1, tag2)))
                r1 = self.node_radius.get(tag1, 150)
                r2 = self.node_radius.get(tag2, 150)
                if dist <= max(r1, r2):
                    self.connections.append(pair)
                    self.draw_connection(tag1, tag2)
                    if pair not in existing_pairs:
                        self.log(f"Связь установлена: {pair[0]} ↔ {pair[1]}")
                elif pair in existing_pairs:
                    self.log(f"Связь разорвана: {pair[0]} и {pair[1]} вышли из зоны видимости")


    def set_mobility(self, tag, immobile, speed, direction):
        self.node_mobility[tag] = {
            "immobile": immobile,
            "speed": speed,
            "direction": direction
        }

    def get_mobility(self, tag):
        return self.node_mobility.get(tag, {
            "immobile": True,
            "speed": 0.0,
            "direction": 0.0
        })

    def rename_node(self, old_tag, new_tag):
        if new_tag in self.node_centers:
            raise ValueError("Узел с таким именем уже существует.")

        self.node_centers[new_tag] = self.node_centers.pop(old_tag)
        self.node_radius[new_tag] = self.node_radius.pop(old_tag)
        self.node_mobility[new_tag] = self.node_mobility.pop(old_tag)

        self.connections = [
            tuple(new_tag if t == old_tag else t for t in pair)
            for pair in self.connections
        ]

        for item in self.canvas.find_withtag(old_tag):
            tags = self.canvas.gettags(item)
            new_tags = tuple("node" if t == "node" else new_tag if t == old_tag else t for t in tags)
            self.canvas.itemconfig(item, tags=new_tags)

        for item in self.canvas.find_withtag(new_tag):
            if self.canvas.type(item) == "text":
                self.canvas.itemconfig(item, text=new_tag)

    def update_node_radius(self, tag, radius):
        # Удалить старые круги
        for item in self.canvas.find_withtag("range"):
            if tag in self.canvas.gettags(item):
                self.canvas.delete(item)
        # Нарисовать новый круг
        cx, cy = self.node_centers.get(tag, (0, 0))
        self.canvas.create_oval(
            cx - radius, cy - radius,
            cx + radius, cy + radius,
            outline="blue", dash=(3, 2), tags=("range", tag)
        )
        # Сохранить новый радиус
        self.node_radius[tag] = radius
