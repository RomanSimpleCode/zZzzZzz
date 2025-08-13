# ui/network_editor/canvas_controller.py

class CanvasController:
    def __init__(self, canvas, node_manager, open_edit_callback=None):
        self.canvas = canvas
        self.node_manager = node_manager
        self.open_edit_callback = open_edit_callback

        self.edit_mode = False
        self.transfer_mode = False
        self.transfer_pair = []

    def handle_left_click(self, event):
        clicked_items = self.canvas.find_withtag("current")
        if not clicked_items:
            return

        tags = self.canvas.gettags(clicked_items[0])
        for tag in tags:
            if tag.startswith("Node"):
                if self.edit_mode and self.open_edit_callback:
                    self.open_edit_callback(tag)
                elif self.transfer_mode:
                    if tag in self.transfer_pair:
                        return
                    self.transfer_pair.append(tag)
                    self.node_manager.log(f"Выбран {tag} для передачи данных")
                    if len(self.transfer_pair) == 2:
                        self._handle_data_transfer()
                else:
                    self.node_manager.log(f"Клик по узлу: {tag}")
                break

    def _handle_data_transfer(self):
        src, dst = self.transfer_pair
        self.node_manager.log(f"Передача данных: {src} -> {dst}")
        # Реализация самой передачи может быть расширена здесь
        self.transfer_pair.clear()

    def set_edit_mode(self, enabled):
        self.edit_mode = enabled
        self.node_manager.drag_enabled = not enabled

    def set_transfer_mode(self, enabled):
        self.transfer_mode = enabled
        self.node_manager.drag_enabled = not enabled
        if not enabled:
            self.transfer_pair.clear()
