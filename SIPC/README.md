# SIPC — Laberinto controlado con la mano

**Álvaro Pérez Ramos** · Grado en Ingeniería Informática · Universidad de La Laguna
Asignatura: *Sistemas de Interacción Persona-Computador* (3.º) · Curso 2024-25

Juego en el que **giras un laberinto con la mano delante de la cámara** para llevar una bola desde la salida (verde) hasta la meta (roja). La mano se detecta en tiempo real con **MediaPipe Hand Landmarker** y el juego se dibuja con **Pygame**.

## Cómo funciona

1. **Menú de configuración**: eliges el tamaño del laberinto (celdas de ancho y alto, tamaño de celda).
2. **Generación aleatoria**: cada partida genera un laberinto nuevo con *backtracking* recursivo (DFS que va abriendo paredes entre celdas no visitadas).
3. **Control por gestos**: se calcula el ángulo del vector que une la base del índice (landmark 5) y la del meñique (landmark 17). Ese ángulo, limitado a ±45°, es la inclinación del laberinto.
4. **Física de la bola**: la gravedad se proyecta según la inclinación, y las colisiones se resuelven por distancia del centro de la bola a cada segmento de pared.
5. **Fin de partida**: al llegar a la meta se muestra el tiempo empleado y puedes volver a jugar.

## Controles

| Pantalla | Tecla | Acción |
|---|---|---|
| Menú | `W` / `S` | Más / menos celdas de ancho (1–40) |
| Menú | `A` / `D` | Más / menos celdas de alto (1–40) |
| Menú | `+` / `-` | Tamaño de celda (15–40 px) |
| Menú | `Enter` / `Esc` | Empezar / salir |
| Juego | Mano frente a la cámara | Girar el laberinto |
| Final | `Enter` / `Esc` | Jugar otra vez / salir |

## Requisitos e instalación

- Python 3.9–3.12 (compatibles con MediaPipe)
- Webcam

```bash
pip install pygame opencv-python mediapipe numpy pymunk
```

`pymunk` solo hace falta para los tutoriales de `Tuto_1/` y `Tuto_2/`.

## Ejecución

El modelo `hand_landmarker.task` se carga con una ruta relativa al directorio de trabajo, así que todos los scripts (también los de los tutoriales y las pruebas) se lanzan **desde esta carpeta**:

```bash
cd SIPC
python SIPC_P03_reconocimiento_gestos.py
python Tuto_2/draw_hand_landmarks.py     # por ejemplo
```

## Estructura

```
SIPC_P03_reconocimiento_gestos.py   Versión final entregada (P03)
hand_landmarker.task                Modelo de MediaPipe para detectar la mano (único para todo el repo)
Tuto_1/, Tuto_2/                    Tutoriales de clase: Pymunk, colisiones y landmarks
Pruebas_Alvaro/                     Prototipos intermedios:
  hand.py, handb.py, ball.py, prueba.py  primeras pruebas de MediaPipe y Pymunk
  Gen_Laberinto.py                    generador de laberintos
  Mov_lab_man*.py                     laberinto controlado con teclado
  Mov_lab_Cam*.py                     laberinto controlado con la cámara (Cam6 ≈ versión final)
  Juan/                               prototipos de Juan Esteban Tamayo Marmolejo
```

## Tecnologías

Python · MediaPipe (Tasks API, modo `LIVE_STREAM`) · OpenCV · Pygame · NumPy · Pymunk
