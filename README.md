# FitSur – Aplicativo para gimnasio

Trabajo aplicativo de fin de ciclo (UNTELS, Ingeniería de Sistemas).
Módulo de **aforo virtual** en C++ y un **prototipo de interfaz móvil** en HTML/CSS/JavaScript.

## Qué hace
- Registrar **entrada** y **salida** de socios con su código (3 a 10 letras o números).
- Mostrar el **aforo** en tiempo real (máximo configurable, 30 por defecto) con nivel Bajo / Medio / Casi lleno / Lleno.
- **Programar** una asistencia para un día y hora, con cupos por franja horaria.
- Marcar una asistencia programada como **cumplida**.

## Estructura
```
cpp/
  aforo_virtual.cpp   versión en un solo archivo (menú interactivo)
  modular/            versión dividida en .h y .cpp (con modo comandos que responde JSON)
web/
  index.html          prototipo de la interfaz (un solo archivo, sin instalar nada)
```

## Cómo compilar el C++
Con Dev-C++ (Embarcadero 6.3): abrir los archivos de `cpp/modular/` en un mismo proyecto y compilar.
Con g++:
```
cd cpp/modular
g++ -std=c++11 -Wall -Wextra datos.cpp salida.cpp operaciones.cpp main.cpp -o gimnasio
./gimnasio                 # menú interactivo
./gimnasio entrada SOC014  # modo comandos: responde una línea de JSON
```
Comandos: `entrada COD`, `salida COD`, `programar COD FECHA HORA`, `cumplida COD FECHA ENTRADA SALIDA`, `aforo`, `tabla [FECHA]`.

## Cómo ver el prototipo
Abrir `web/index.html` en el navegador (mejor en vista de celular). Los datos son de ejemplo y se reinician al recargar.
El prototipo **todavía no está conectado** al C++: replica sus reglas en JavaScript.

## Trabajo futuro
Puente en Python, base de datos MySQL y publicación como app instalable (PWA).

## Integrantes
ESCALANTE ECHEVARRÍA STHEFANO RAÚL (ENCARGADO)
CARDENAS CABREJOS JEAN FRANCO
GORDILLO HUAMANÍ CARLOS MIGUEL
TASAYCO LOPEZ FABRICIO AXEL
PAUCAR CUNYA SAMIRK DAYRON
HUANCA ORTEGA JESÚS ÁNGEL
