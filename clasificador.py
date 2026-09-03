import cv2
import serial
import serial.tools.list_ports
import numpy as np
import time
import sys
import tkinter as tk
from tkinter import ttk
from PIL import Image, ImageTk
import threading

try:
    import tensorflow as tf
    from tensorflow.keras.applications import MobileNetV2
    from tensorflow.keras.applications.mobilenet_v2 import (
        preprocess_input,
        decode_predictions,
    )
    from tensorflow.keras.preprocessing.image import img_to_array

    TF_AVAILABLE = True
except ImportError:
    TF_AVAILABLE = False

SERIAL_RATE = 115200
CAMERA_INDEX = 0

CLASIFICACIONES_RECICLABLES = {
    "water bottle", "plastic bag", "bottle", "wine bottle", "beer bottle",
    "pop bottle", "soda bottle", "pill bottle", "perfume",
    "newspaper", "magazine", "book", "notebook", "envelope",
    "paper towel", "menu", "comic book",
    "can", "tin can", "beer can", "soda can",
    "jar", "glass",
    "cardboard", "box",
}

model = None
if TF_AVAILABLE:
    try:
        model = MobileNetV2(weights="imagenet")
        print("Modelo MobileNetV2 cargado correctamente.")
    except Exception as e:
        print(f"Error cargando modelo: {e}")
        model = None


class ClassificadorApp:
    def __init__(self, root):
        self.root = root
        self.root.title("Clasificador de Residuos + Radar")
        self.root.geometry("1100x700")
        self.root.configure(bg="#1a1a2e")

        self.arduino = None
        self.cap = None
        self.radar_distances = [0] * 181
        self.running = True
        self.ultima_clasificacion = "Esperando..."
        self.color_clasificacion = "#ffffff"
        self.serial_lock = threading.Lock()

        self._setup_ui()
        self._conectar_arduino()
        self._iniciar_camara()
        self._iniciar_lectura_serial()
        self._actualizar_frame()
        self._dibujar_radar()

        self.root.protocol("WM_DELETE_WINDOW", self._cerrar)

    def _setup_ui(self):
        panel_izq = tk.Frame(self.root, bg="#16213e", width=540, height=680)
        panel_izq.pack(side=tk.LEFT, fill=tk.BOTH, expand=True, padx=5, pady=5)

        tk.Label(
            panel_izq, text="CAMARA - CLASIFICACION",
            font=("Consolas", 14, "bold"), bg="#16213e", fg="#00d4ff"
        ).pack(pady=(10, 5))

        self.canvas_camara = tk.Label(panel_izq, bg="#000000")
        self.canvas_camara.pack(padx=10, pady=5)

        self.lbl_clasificacion = tk.Label(
            panel_izq, text="Esperando objeto...",
            font=("Consolas", 16, "bold"), bg="#1a1a2e", fg="#ffffff", wraplength=500
        )
        self.lbl_clasificacion.pack(pady=10)

        self.lbl_estado_serial = tk.Label(
            panel_izq, text="Arduino: Desconectado",
            font=("Consolas", 10), bg="#1a1a2e", fg="#ff4444"
        )
        self.lbl_estado_serial.pack(pady=5)

        panel_der = tk.Frame(self.root, bg="#16213e", width=540, height=680)
        panel_der.pack(side=tk.RIGHT, fill=tk.BOTH, expand=True, padx=5, pady=5)

        tk.Label(
            panel_der, text="RADAR",
            font=("Consolas", 14, "bold"), bg="#16213e", fg="#00ff88"
        ).pack(pady=(10, 5))

        self.canvas_radar = tk.Canvas(
            panel_der, width=500, height=450, bg="#0a0a1a", highlightthickness=0
        )
        self.canvas_radar.pack(padx=10, pady=5)

        self.btn_clasificar = tk.Button(
            panel_der, text="CLASIFICAR OBJETO",
            font=("Consolas", 12, "bold"), bg="#00d4ff", fg="#000000",
            activebackground="#0099cc", command=self._clasificar_manual, width=25, height=2
        )
        self.btn_clasificar.pack(pady=15)

        info_frame = tk.Frame(panel_der, bg="#16213e")
        info_frame.pack(pady=5)
        tk.Label(
            info_frame, text="Verde = Reciclable  |  Rojo = No Reciclable",
            font=("Consolas", 10), bg="#16213e", fg="#aaaaaa"
        ).pack()

    def _conectar_arduino(self):
        ports = serial.tools.list_ports.comports()
        arduino_ports = []
        for port in ports:
            name = port.description.lower()
            if "arduino" in name or "mega" in name or "ch340" in name or "cp210" in name:
                arduino_ports.append(port.device)
            elif "usb" in name or "serial" in name:
                arduino_ports.append(port.device)

        if not arduino_ports:
            for port in ports:
                arduino_ports.append(port.device)

        for port_name in arduino_ports:
            try:
                self.arduino = serial.Serial(port_name, SERIAL_RATE, timeout=1)
                time.sleep(2)
                self.lbl_estado_serial.config(
                    text=f"Arduino: Conectado ({port_name})", fg="#44ff44"
                )
                print(f"Conectado a Arduino en {port_name}")
                return
            except Exception as e:
                print(f"No se pudo conectar en {port_name}: {e}")

        self.lbl_estado_serial.config(text="Arduino: No encontrado", fg="#ff4444")
        print("No se encontro Arduino conectado.")

    def _iniciar_camara(self):
        self.cap = cv2.VideoCapture(CAMERA_INDEX)
        if not self.cap.isOpened():
            print("Error: No se pudo abrir la camara.")
            self.cap = None

    def _iniciar_lectura_serial(self):
        def leer_serial():
            buffer = ""
            while self.running:
                if self.arduino and self.arduino.is_open:
                    try:
                        b = self.arduino.read()
                        if b:
                            data = b.decode("utf-8", errors="ignore")
                            buffer += data
                            while "." in buffer:
                                idx = buffer.index(".")
                                msg = buffer[:idx]
                                buffer = buffer[idx + 1:]
                                parts = msg.split(",")
                                if len(parts) == 2:
                                    try:
                                        angle = int(parts[0])
                                        dist = int(parts[1])
                                        if 0 <= angle <= 180:
                                            self.radar_distances[angle] = dist
                                    except ValueError:
                                        pass
                    except Exception:
                        pass
                time.sleep(0.005)

        t = threading.Thread(target=leer_serial, daemon=True)
        t.start()

    def _clasificar_manual(self):
        if not self.cap or not self.cap.isOpened():
            self.lbl_clasificacion.config(text="Camara no disponible", fg="#ff4444")
            return

        ret, frame = self.cap.read()
        if not ret:
            self.lbl_clasificacion.config(text="Error leyendo camara", fg="#ff4444")
            return

        resultado, color = self._clasificar_frame(frame)
        self.ultima_clasificacion = resultado
        self.color_clasificacion = color
        self.lbl_clasificacion.config(text=resultado, fg=color)

        if "NO RECICLABLE" in resultado or "ORGANICO" in resultado:
            self._enviar_comando("N")
        elif "RECICLABLE" in resultado:
            self._enviar_comando("R")
        else:
            print(f"Sin comando para: {resultado}")

    def _clasificar_frame(self, frame):
        if model is not None and TF_AVAILABLE:
            resized = cv2.resize(frame, (224, 224))
            img_array = img_to_array(resized)
            img_array = np.expand_dims(img_array, axis=0)
            img_array = preprocess_input(img_array)
            predictions = model.predict(img_array, verbose=0)
            decoded = decode_predictions(predictions, top=5)[0]

            mejor_etiqueta, mejor_confianza = None, 0.0
            for _, label, confidence in decoded:
                if confidence > mejor_confianza:
                    mejor_confianza = confidence
                    mejor_etiqueta = label
                clean_label = label.replace("_", " ").lower()
                for reciclable in CLASIFICACIONES_RECICLABLES:
                    if reciclable in clean_label or clean_label in reciclable:
                        return f"RECICLABLE: {label} ({confidence*100:.1f}%)", "#44ff44"

            alto = max(p[2] for p in decoded)
            if alto < 0.15:
                return "NO DETECTADO - objeto no claro", "#ffaa00"

            return f"NO RECICLABLE: {mejor_etiqueta.replace('_',' ')} ({mejor_confianza*100:.1f}%)", "#ff4444"
        else:
            promedio_bgr = frame.mean(axis=(0, 1))
            b, g, r = promedio_bgr
            gris = frame.mean()
            saturacion = (frame.max(axis=2) - frame.min(axis=2)).mean()

            if saturacion < 40 and gris < 100:
                return "Posible ORGANICO (oscuro)", "#ff4444"
            elif saturacion < 40 and gris > 140:
                return "Posible PAPEL/CARTON (claro)", "#44ff44"
            elif r > 140 and g > 140 and b > 140:
                return "Posible PAPEL/CARTON (blanco)", "#44ff44"
            elif r > 140 and g < 100 and b < 100:
                return "Posible RECICLABLE (rojo/metal)", "#44ff44"
            elif b > 120 and b > r and b > g:
                return "Posible RECICLABLE (plastico azul)", "#44ff44"
            elif g > 100 and g > r and g > b:
                return "Posible RECICLABLE (plastico verde)", "#44ff44"
            else:
                return "NO RECICLABLE (clase desorganizada)", "#ff4444"

    def _enviar_comando(self, cmd):
        with self.serial_lock:
            if self.arduino and self.arduino.is_open:
                try:
                    self.arduino.write(cmd.encode())
                    print(f"Enviado al Arduino: {cmd}")
                except Exception as e:
                    print(f"Error enviando comando: {e}")

    def _actualizar_frame(self):
        if self.cap and self.cap.isOpened() and self.running:
            ret, frame = self.cap.read()
            if ret:
                frame_rgb = cv2.cvtColor(frame, cv2.COLOR_BGR2RGB)
                frame_resized = cv2.resize(frame_rgb, (520, 380))
                img = Image.fromarray(frame_resized)
                imgtk = ImageTk.PhotoImage(image=img)
                self.canvas_camara.imgtk = imgtk
                self.canvas_camara.configure(image=imgtk)

        if self.running:
            self.root.after(33, self._actualizar_frame)

    def _dibujar_radar(self):
        canvas = self.canvas_radar
        canvas.delete("all")
        w, h = 500, 450
        cx, cy = w // 2, h - 20

        for r in [100, 200, 300, 400]:
            canvas.create_arc(
                cx - r, cy - r, cx + r, cy + r,
                start=0, extent=180, outline="#1a3a5c", style=tk.ARC, width=1
            )

        for angle in range(0, 181, 30):
            rad = np.radians(angle)
            ex = cx - 400 * np.cos(rad)
            ey = cy - 400 * np.sin(rad)
            canvas.create_line(cx, cy, ex, ey, fill="#1a3a5c", width=1)

        for angle in range(181):
            dist = self.radar_distances[angle]
            if 0 < dist < 400:
                rad = np.radians(angle)
                d = (dist / 400) * 400
                ex = cx - d * np.cos(rad)
                ey = cy - d * np.sin(rad)

                if dist < 50:
                    color = "#ff3232"
                    grosor = 5
                elif dist < 150:
                    color = "#ffa01e"
                    grosor = 4
                else:
                    color = "#1edc50"
                    grosor = 3

                canvas.create_line(
                    cx - grosor * np.cos(rad),
                    cy - grosor * np.sin(rad),
                    ex, ey,
                    fill=color, width=grosor
                )

        canvas.create_oval(cx - 4, cy - 4, cx + 4, cy + 4, fill="#00ffb4", outline="")

        sweep_t = (int(time.time() * 60)) % 360
        sweep = sweep_t if sweep_t <= 180 else (360 - sweep_t)
        rad = np.radians(sweep)
        sweep_x = cx - 400 * np.cos(rad)
        sweep_y = cy - 400 * np.sin(rad)
        canvas.create_line(cx, cy, sweep_x, sweep_y, fill="#00ffb4", width=2)

        canvas.create_text(
            cx, 15, text="RADAR", font=("Consolas", 12, "bold"), fill="#00d4ff"
        )

        canvas.create_text(
            cx, 40, text=f"Distancia obj. mas cercano: {self._distancia_minima()} cm",
            font=("Consolas", 10), fill="#aaaaaa"
        )

        lx, ly = 15, 340
        for color, label in [
            ("#1edc50", "Lejos (>150cm)"),
            ("#ffa01e", "Medio (50-150cm)"),
            ("#ff3232", "Peligro (<50cm)"),
        ]:
            canvas.create_rectangle(lx, ly, lx + 10, ly + 10, fill=color, outline="")
            canvas.create_text(lx + 15, ly + 5, text=label, anchor=tk.W, fill="#cccccc", font=("Consolas", 9))
            ly += 18

        if self.running:
            self.root.after(100, self._dibujar_radar)

    def _distancia_minima(self):
        minimas = [d for d in self.radar_distances if 0 < d < 400]
        return min(minimas) if minimas else 400

    def _cerrar(self):
        self.running = False
        if self.cap:
            self.cap.release()
        if self.arduino and self.arduino.is_open:
            self.arduino.close()
        self.root.destroy()


def main():
    root = tk.Tk()
    app = ClassificadorApp(root)
    root.mainloop()


if __name__ == "__main__":
    main()
