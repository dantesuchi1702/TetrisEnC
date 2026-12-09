# 🎮 Tetris en C

Un juego de **Tetris desarrollado en lenguaje C**, que se ejecuta directamente en la consola de Windows.

Este proyecto fue desarrollado desde cero como una práctica personal para aplicar conceptos de programación, estructuras de datos y lógica algorítmica.

## 🕹️ Características

- Generación aleatoria de las siete piezas clásicas de Tetris.
- Movimiento de piezas mediante el teclado.
- Rotación de piezas.
- Detección de colisiones con las paredes y otras piezas.
- Representación del tablero mediante matrices bidimensionales.
- Almacenamiento de las posiciones de cada bloque mediante estructuras (`struct`).

## 🎮 Controles

| Tecla | Acción |
| :---: | -------------------- |
| A | Mover a la izquierda |
| D | Mover a la derecha |
| Q | Rotar la pieza |

Las piezas descienden automáticamente durante la partida.
El juego se basa en una lógica similar a la de Snake: utiliza un **Game Loop** que ejecuta continuamente las distintas operaciones necesarias para el funcionamiento del juego. Cada acción realizada durante el ciclo está implementada mediante funciones independientes, lo que permite modularizar el código y organizar mejor su estructura.

## 🛠️ Tecnologías utilizadas

- Lenguaje C
- GCC / MinGW
- Visual Studio Code
- Bibliotecas estándar de C y bibliotecas de Windows (`conio.h`, `windows.h`).

## 📚 Objetivo del proyecto

Este proyecto forma parte de mi aprendizaje en programación. Su desarrollo me permitió trabajar con:

- Vectores y matrices.
- Estructuras (`struct`).
- Funciones y modularización.
- Punteros.
- Manejo de memoria.
- Algoritmos de movimiento, rotación y detección de colisiones.

## 🚧 Estado del proyecto

Proyecto personal en desarrollo. Se irán incorporando mejoras y nuevas funcionalidades progresivamente.

---

**Desarrollado con C.**
