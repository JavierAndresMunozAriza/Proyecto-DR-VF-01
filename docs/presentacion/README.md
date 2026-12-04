# Presentación de la nota de aplicación

Explicación de la nota de aplicación de la PCB del DR-VF-01 en 11 diapositivas y unos 6 minutos (5 min 36 s a ritmo normal). Nueve diapositivas explican cómo funciona el hardware, en el orden de la nota; las dos últimas son el pitch: valor de fabricación y comercial, y competencia.

- [Descargar el PDF](DR-VF-01_Pitch.pdf): en pantalla completa (F11 en el navegador, Ctrl+L en Acrobat) se pasa hoja por hoja con las flechas.
- [Descargar el PowerPoint](DR-VF-01_Pitch.pptx): se presenta con F5 y el guion aparece en las notas del orador. Cada diapositiva es una imagen de 2520 × 1417 píxeles; para cambiar un texto hay que editar `main.tex` y volver a generar.
- Fuentes LaTeX: [`reports/pitch/`](../../reports/pitch/)
- Las imágenes de la placa y el esquemático (hoja 1B) vienen de Altium; las medidas, de la nota de aplicación y del informe de ingeniería de la prueba de concepto (prototipo Thingy:91 X). El costo de fabricación sale de la sección 4 de `hardware/BOM.md`, que es una estimación sin lista de precios.

## Diapositivas

### 1. Portada

![Diapositiva 1](slides/slide-01.png)

### 2. Requerimientos: tres restricciones

![Diapositiva 2](slides/slide-02.png)

### 3. Diagrama de bloques

![Diapositiva 3](slides/slide-03.png)

### 4. La placa

![Diapositiva 4](slides/slide-04.png)

### 5. Cargador solar CN3791

![Diapositiva 5](slides/slide-05.png)

### 6. Cargador USB y regulador

![Diapositiva 6](slides/slide-06.png)

### 7. Consumo y autonomía

![Diapositiva 7](slides/slide-07.png)

### 8. Diseño de la PCB: radio y layout

![Diapositiva 8](slides/slide-08.png)

### 9. Firmware y validación

![Diapositiva 9](slides/slide-09.png)

### 10. Pitch: valor de fabricación y comercial

![Diapositiva 10](slides/slide-10.png)

### 11. Pitch: competencia

![Diapositiva 11](slides/slide-11.png)

## Guion (unos 5 min 36 s; 785 palabras)

| # | Diapositiva | Inicio | Qué decir |
|---|---|---|---|
| 1 | Portada | 0:00 | Buenas. Voy a explicar cómo funciona el hardware del DR-VF-01, un collar de cerca virtual para ganado, siguiendo la nota de aplicación de su placa. Al final dejo dos diapositivas de pitch: el valor de fabricación y comercial, y la competencia. |
| 2 | Requerimientos: tres restricciones | 0:18 | Todo el diseño parte de tres restricciones. Primera: el collar debe dormir casi todo el tiempo, con menos de 150 microamperios. Segunda: su única fuente de energía es un panel solar de 6 voltios y apenas uno a uno y medio vatios. Tercera: en una placa de dos capas de 2535 por 3496 mils conviven tres radios: GNSS a 1575 megahercios, LoRa a 915 y Wi-Fi a 2,4 gigahercios. |
| 3 | Diagrama de bloques | 0:47 | Esta es la arquitectura. La batería es el nodo central. Dos cargadores independientes la llenan: el CN3791 desde el panel solar y el TP4056 desde el USB-C. De la batería sale un regulador de 3,3 voltios que alimenta al procesador, al GNSS, al LoRa y a la IMU, y un medidor, el MAX17048, que informa el nivel de carga. Una decisión que parece menor y no lo es: el USB no alimenta el sistema, solo carga la batería. |
| 4 | La placa | 1:21 | Así se ve la placa en 3D, con 112 piezas. Cada bloque de la arquitectura tiene su lugar: el GNSS arriba, el ESP32-S3 en el centro, el LoRa a la derecha, y a la izquierda el cargador solar con su bobina, el cargador USB con el conector y la IMU, que despierta al procesador del sueño. |
| 5 | Cargador solar CN3791 | 1:45 | Empiezo por el cargador solar. El CN3791 busca el punto de máxima potencia del panel, y ese punto lo fija un divisor de resistencias: 400 kilohmios sobre 100 dan unos 6,03 voltios; a la derecha está el esquemático real. La corriente la fija una resistencia de 0,47 ohmios con la referencia de 120 milivoltios: unos 255 miliamperios. La bobina de 47 microhenrios deja un rizado de 89 miliamperios; con 10 microhenrios no cumpliría. Descarté usar este cargador también para el USB: con 5 voltios el pin MPPT nunca llega a 1,23 voltios. |
| 6 | Cargador USB y regulador | 2:24 | Por eso el USB tiene su propio cargador, el TP4056. Su corriente la fija una resistencia de 1,9 kilohmios: unos 480 miliamperios. Es un cargador lineal, así que disipa la diferencia de tensión por la corriente: unos 0,65 vatios, y por eso su pad térmico va a una zona amplia de cobre. Para el regulador de 3,3 voltios elegí el TLV75733P, que consume 25 microamperios; el que traía el docente consume 600, 24 veces más. |
| 7 | Consumo y autonomía | 2:56 | Sumé el consumo en reposo de cada módulo: unos 124 microamperios frente al techo de 150. Tres piezas, el GNSS, el cargador solar y el regulador, suman el 82 por ciento. Sobre la autonomía sin sol hay tres cifras: siete días es el requisito; de 40 a 190 es la estimación con uso normal; y 343 es solo el techo teórico durmiendo todo el tiempo. |
| 8 | Diseño de la PCB: radio y layout | 3:24 | Con dos capas no hay impedancia controlada: la línea de 50 ohmios es un microstrip de 53 mils sobre FR4 de 31,5, con el plano de masa continuo de la cara inferior; de 46 a 54 ohmios con la tolerancia. Los criterios de ubicación separan el parche GNSS del Wi-Fi y del LoRa, y alejan el lazo del cargador solar del GNSS y del cristal. Cada señal tiene su clase de red. |
| 9 | Firmware y validación | 3:55 | El firmware es un solo código base sobre Zephyr para dos placas. Se comparte el motor de geocerca, en C puro, la máquina de estados, la alerta y el registro; cada placa aporta sus adaptadores. Lo validé en un prototipo, la Thingy:91 X, no en esta placa: 350 microsegundos por llamada con cuatro vértices, y los 50 milisegundos se alcanzan con unos 833. A cielo abierto, el receptor estimó de 2 a 2,6 metros de exactitud, y el primer fix en frío tardó de 54 a 136 segundos. |
| 10 | Pitch: valor de fabricación y comercial | 4:33 | Ahora el pitch. El costo de fabricación estimado es de unos 43 dólares por unidad en un lote de mil; es una estimación, sin lista de precios todavía. El precio sugerido del modelo básico con LoRa es 149,99. Y como la telemetría va por LoRa a 915 megahercios, no depende de cobertura celular: no hay suscripción de datos. Además cumple los siete días sin sol, con 124 microamperios en sueño y recarga solar. |
| 11 | Pitch: competencia | 5:04 | La competencia es la cerca física, que contiene al animal con una barrera. El collar cambia tres cosas. El límite deja de ser alambre y postes y pasa a ser un polígono en el collar, que se edita por software. Sabemos dónde está el animal, porque reporta su posición por LoRa. Y el mantenimiento ya no es el perímetro: el collar se recarga con su panel solar. La cerca física contiene; el collar además informa. Gracias. |
