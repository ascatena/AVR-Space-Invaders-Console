# Space Invaders en AVR — Consola de Juegos con ATmega328P

**Autor:** Adriano Scatena  
**Institución:** Facultad de Ingeniería, UNLP, La Plata  

![C](https://img.shields.io/badge/C-00599C?style=for-the-badge&logo=c&logoColor=white)
![AVR](https://img.shields.io/badge/AVR-Microcontroller-red?style=for-the-badge)
![I2C](https://img.shields.io/badge/Protocol-I2C-blue?style=for-the-badge)

---

## Resumen

A lo largo del presente documento se expone el proceso de realización del proyecto, que consta del diseño de un sistema propio optando por el uso del kit de desarrollo AVR con periféricos avanzados, tales como actuadores y módulos externos. El proyecto a tratar se trata de una simple consola de juegos, basada en el microcontrolador ATmega328P y la utilización del módulo display OLED SSD1306, con 128x64 píxeles y comunicación I2C, en conjunto con switches que permiten la interacción con el usuario. En la misma se implementó el clásico juego de arcade Space Invaders, programado completamente desde cero.

---

## I. Introducción

El documento describe el proceso de diseño, implementación, acondicionamiento y verificación del proyecto, que consiste en la conformación de una simple consola de juegos, en la cual se encuentra programado y replicado el videojuego clásico de arcade Space Invaders, junto con una lógica, animación y dificultad fiel y simplificada para los recursos del microcontrolador.

Se mantuvo el eje de trabajo en la gestión del proyecto, así como en la profundización y adaptación del uso de bibliotecas tanto estándar como de terceros. La importancia de codificar en forma comprensible y reutilizable ha sido un horizonte mantenido durante la evolución del proyecto. Debido a la inclusión del módulo display avanzado SSD1306, fue necesaria la inclusión de las librerías propias de AVR para la configuración y control de la comunicación I2C, así como también se integró la librería de un tercero [1], que facilitaría la comunicación y envío de comandos con el módulo mencionado. Se pensó así de disponer un kernel simple, es decir un núcleo básico que gestione las funciones esenciales del sistema, como la administración del hardware, la gestión de interrupciones, y la coordinación de tareas.

---

## II. Desarrollo

### A. Diseño del sistema de operación de la consola

Para comenzar, el diseño de la simple consola implementada tiene bien configurados los puertos que conforman el manejo de las entradas y salidas. Tomando como única salida el display SSD1306, se realiza la comunicación a través del protocolo I2C (puertos PC4 y PC5). Con respecto a los pines de entrada, quedan definidos los pines del Puerto D (PD6, PD5, PD4 y PD2) con resistencias de pull-up activas.

**Configuración de pines (Código Fig. 1)**
```c
int main(void) {
    // Seteo pin de interrupción PD2
    DDRD &= ~(1 << DDD2);    // PD2 como input
    PORTD |= (1 << PORTD2);  // Activo pull-up interno

    // Configuro los pines como entradas con pull-ups internas
    DDRD &= ~((1 << RIGHT_BUT) | (1 << LEFT_BUT) | (1 << FIRE_BUT));
    PORTD |= (1 << RIGHT_BUT) | (1 << LEFT_BUT) | (1 << FIRE_BUT);
}
```
## Implementación Física

### Componentes Utilizados

1. Arduino UNO R3 (ATmega328P)
2. Protoboard
3. Display OLED SSD1306 (128x64 I2C)
4. Botones (switches)
5. Cables tipo Dupont

### Diagrama de Conexión

![Diagrama de conexión de la consola implementada](img/diagrama_conexion.jpeg)
*Figura 1. Diagrama de conexión de la consola implementada.*

### B. Gestión de Interrupciones y Temporizadores

Se implementaron funciones para la configuración de interrupciones y sus respectivas rutinas de servicio (ISR).

- **Timer1:** Configurado en modo CTC (Clear Timer on Compare Match) [3], con un prescaler de 1024, generando una interrupción cada 1 segundo para controlar la inactividad.
- **INT0:** Habilitada en el pin PD2 para activarse con un flanco descendente, encargada de administrar el modo sleep (power down) y el estado de pausa.

**Rutinas de Servicio (Código Fig. 2 y 3)**
```c
// Rutina de servicio de interrupción Interna
ISR(TIMER1_COMPA_vect) {
    segs++;
    if (segs > TARGET_SECONDS) {
        inactivo = true;
        segs = 0;
    }
}

// Rutina de servicio de Interrupción Externa
ISR(INT0_vect) {
    PORTB |= (1 << PB5); // Chequeo visual
    _delay_ms(10);
    PORTB &= ~(1 << PB5);

    if (GameInPlay) {
        Pausa = !Pausa; // Control de pausa
    }
}
```

### C. Lectura de Entradas y Algoritmo Anti-rebote

Se incorporó un manejo de anti-rebote mediante software en la función `digitalRead`, tomando muestras consecutivas para garantizar estabilidad.
```c
uint8_t digitalRead(uint8_t pin) {
    uint8_t contEstabilidad = 0;
    uint8_t ultimoEstado = (PIND & (1 << pin)) ? 1 : 0;
    uint8_t estadoActual;

    while (contEstabilidad < DEBOUNCE_COUNT) {
        _delay_us(1); 
        estadoActual = (PIND & (1 << pin)) ? 1 : 0;

        if (estadoActual == ultimoEstado) {
            contEstabilidad++;
        } else {
            contEstabilidad = 0;
            ultimoEstado = estadoActual;
        }
    }
    return estadoActual;
}
```

### D. Programación del Juego Space Invaders

La lógica se basa en la estructura Productor-Consumidor [2]. El productor actualiza las estructuras de los objetos (`GameObjectStruct`, `AlienStruct`, `PlayerStruct`), y el consumidor (el display) procesa los mapas de bits.

**Funciones de Lógica (en orden de prioridad):**

1. **AlienControl:** Actualiza posiciones, gestiona márgenes y el descenso de la horda [4].
2. **MoveBombs:** Simula el movimiento de proyectiles enemigos.
3. **MotherShipPhysics:** Gestiona la aparición aleatoria de la nave nodriza.
4. **PlayerControl:** Procesa el movimiento del jugador y la inicialización de disparos.
5. **MissileControl:** Actualiza la trayectoria de los misiles del jugador.
6. **CheckCollisions:** Utiliza la función `Collision` [5] para detectar impactos y actualizar vidas o puntaje.

### E. Uso de EEPROM para HighScore

Ante el desafío de mantener un registro del puntaje más alto, se utilizó la memoria no volátil EEPROM mediante `<avr/eeprom.h>`, utilizando las funciones `eeprom_read_block` y `eeprom_update_word` para persistir el récord al finalizar el juego.

---

## III. Verificación y Limitaciones

### Análisis de Memoria

- **Data Memory (SRAM):** 1707 bytes (83,3%) — debido a la gran cantidad de variables globales y mapas de bits.
- **Program Memory (Flash):** 10956 bytes (33,4%).

### Verificación Audiovisual

Se adjunta el material donde se pone en funcionamiento el proyecto: [Link al Video de YouTube](https://youtu.be/pVimIF7dtJM)

---

## IV. Conclusión

La elección de crear una consola arcade permitió profundizar en la programación de microcontroladores en lenguajes de alto nivel para arquitectura AVR. El empleo de interrupciones y temporizadores resultó fundamental para crear un sistema eficiente que responda en tiempo real, optimizando el consumo de energía mediante el uso estratégico del modo sleep.

---

## V. Referencias

- [1] Librería SSD1306 (Marian Hrinko)
- [2] Esquemas de Software (Cátedra de Arquitectura de Computadoras)
- [3] AVR: Instruction Set Manual
- [4] Space Invaders Guide (Lógica de comportamiento)
- [5] Space Invaders Programming (Algoritmos de colisión)