# Banda transportadora automatizada para clasificación de limones

## Descripción del proyecto

Este proyecto consiste en el desarrollo de una banda transportadora automatizada capaz de clasificar y contar limones según su tamaño mediante sensores infrarrojos (IR), servomotores y un microcontrolador ESP32.

El sistema fue desarrollado como proyecto integrador de Ingeniería Mecatrónica y permite realizar monitoreo IoT en tiempo real mediante la plataforma Blynk.

---

# Funciones principales

* Transporte automático de limones.
* Clasificación por tamaños.
* Conteo automático.
* Control de velocidad del motor.
* Cambio de sentido de giro.
* Monitoreo IoT en tiempo real.
* Control remoto mediante Blynk.

---

# Tecnologías utilizadas

* ESP32
* Arduino IDE
* Sensores IR
* Servomotores SG90
* Motor DC
* Puente H L298N
* Plataforma Blynk IoT

---

# Funcionamiento general

Los limones ingresan por la tolva de alimentación y son desplazados por la banda transportadora.

Durante el recorrido, los sensores IR ubicados a diferentes alturas detectan el tamaño aproximado de cada limón dependiendo de qué sensores sean activados.

El ESP32 procesa esta información y activa los servomotores correspondientes para desviar el limón hacia la categoría adecuada:

* Pequeño
* Mediano
* Grande

Finalmente, el sistema actualiza los contadores y envía la información hacia el dashboard IoT desarrollado en Blynk.

---

# Distribución del código

El código se encuentra dividido en diferentes secciones:

## Configuración WiFi y Blynk

Permite establecer conexión inalámbrica y comunicación con la plataforma IoT.

## Control del motor DC

Encargado del movimiento de la banda transportadora mediante PWM.

## Control de servomotores

Gestiona las compuertas de clasificación automática.

## Lectura de sensores IR

Detecta el tamaño de los limones mediante sensores ubicados a diferentes alturas.

## Sistema de clasificación

Determina si el limón es pequeño, mediano o grande.

## Conteo automático

Actualiza los contadores de cada categoría y el total general.

## Comunicación IoT

Envía información en tiempo real hacia el dashboard de Blynk.

---

# Autores

* Marlon Buitrago
* Juan Mozo
* Santiago Martínez


Ingeniería Mecatrónica
