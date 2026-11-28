<p align="right">
  <img src="icons/256x256/harbour-chooser.png" width="112" alt="Icono de Chooser">
</p>

# Chooser para Sailfish OS

[![Release](https://img.shields.io/github/v/release/protongit/harbour-chooser?logo=github&label=release)](https://github.com/protongit/harbour-chooser/releases)
[![License](https://img.shields.io/badge/license-GPL--3.0--or--later-blue)](LICENSE)
[![Sailfish OS](https://img.shields.io/badge/Sailfish_OS-5.x-00a5dc)](https://sailfishos.org)

Port nativo a Sailfish OS de [Chooser](https://github.com/UrAvgCode/Chooser),
la aplicación Android que decide al azar entre varias personas: todo el mundo
pone un dedo en la pantalla y la app elige uno, reparte equipos o numera a
todos los dedos.

La interfaz está escrita en QML con Silica y el juego (multitáctil, tiempos,
selección, animaciones y colores) en C++ con `QQuickPaintedItem`. No usa
Android, Java ni WebView. Todo ocurre en el dispositivo y no hace ninguna
conexión de red.

**Repositorio:** <https://github.com/protongit/harbour-chooser>  
**Versión:** 1.0.1 · probada en Jolla Phone 2026 (Sailfish OS 5.2.0.22)

## Capturas

| Single | Group | Order |
| --- | --- | --- |
| ![Single](screenshots/single.png) | ![Group](screenshots/group.png) | ![Order](screenshots/order.png) |

Las capturas están tomadas en el propio dispositivo con el modo de
demostración de la app.

## Modos

- **Single**: elige al azar uno o varios dedos de todos los que tocan la
  pantalla. El resto desaparece y el fondo toma el color medio de los
  elegidos.
- **Group**: baraja todos los dedos y los reparte en equipos equilibrados con
  un color por equipo. La diferencia de tamaño entre equipos es como mucho un
  dedo.
- **Order**: numera todos los dedos en un orden aleatorio, de uno en uno, con
  un número flotante por cada elección.

El botón superior izquierdo cambia de modo; una pulsación larga abre los
ajustes. El botón superior derecho cambia cuántos dedos se eligen (Single) o
cuántos equipos se crean (Group). Ambos desaparecen al tocar la mesa y vuelven
al terminar la ronda.

## Funciones nativas

- Multitáctil real con `QTouchEvent` (también hay ratón para probar en el
  escritorio).
- Sonidos originales de Chooser (convertidos de Opus a WAV) con
  `QSoundEffect`.
- Vibración a través de ngfd (`com.nokia.NonGraphicFeedback1.Backend`), sin
  dependencias extra.
- Ajustes persistentes: sonido, vibración, tamaño de los círculos, retardo de
  selección por modo, duración de los círculos, «limpiar al tocar» y reinicio.
- Tutorial ilustrado la primera vez que se abre la app.
- Cover con el modo actual.
- Iconos SVG del modo, basados en los originales de Chooser.
- Icono de lanzador al estilo Sailfish: forma circular a sangre, degradado
  morado y glifo blanco del punto/anillo original. Se regenera con
  `tools/generate_icons.py`.

## Instalación

### Desde GitHub Releases

1. Abre la [última release](https://github.com/protongit/harbour-chooser/releases/latest)
   y descarga el RPM de tu arquitectura (`aarch64`, `armv7hl` o `i486`).
2. Cópialo al teléfono e instálalo:

```bash
scp harbour-chooser-*.aarch64.rpm defaultuser@<telefono>:/home/defaultuser/
ssh -t defaultuser@<telefono> \
  'devel-su pkcon install-local -y /home/defaultuser/harbour-chooser-*.rpm'
```

`devel-su` pide la contraseña de modo desarrollador configurada en
**Ajustes → Sistema → Modo desarrollador**.

### Compilar

Requisitos: Sailfish SDK con el target `SailfishOS-5.1.0.11-aarch64` (o el
target correspondiente a tu dispositivo).

```bash
git clone https://github.com/protongit/harbour-chooser.git
cd harbour-chooser
sfdk -c target=SailfishOS-5.1.0.11-aarch64 build
```

El RPM aparece en `RPMS/harbour-chooser-*.aarch64.rpm`. El proyecto también
pasa la validación de Harbour:

```bash
sfdk -c target=SailfishOS-5.1.0.11-aarch64 check -s harbour \
  RPMS/harbour-chooser-*.aarch64.rpm
```

## Verificar sin pantalla

El binario incluye comprobaciones que no abren ventana:

```bash
# Lógica del motor: 8 escenarios (single, grupos, orden, reinicio, ...)
harbour-chooser --selftest

# Carga de todas las páginas QML con la plataforma "minimal"
QT_QPA_PLATFORM=minimal harbour-chooser --qmlcheck

# Comprueba sonido y vibración (ngfd) sin abrir ventana
QT_QPA_PLATFORM=minimal harbour-chooser --hapticcheck

# Recorre el camino real de QTouchEvent en ChooserBoard
QT_QPA_PLATFORM=minimal harbour-chooser --touchtest

# Inyecta dedos y guarda una captura: single, group, order, idle,
# settings o tutorial
harbour-chooser --demo=single
```

En el dispositivo:

```bash
ssh defaultuser@<telefono> '/usr/bin/harbour-chooser --selftest'
```

## Estructura

```
harbour-chooser/
├── src/
│   ├── chooserengine.*      lógica pura: dedos, modos, tiempos, colores
│   ├── chooserboard.*       QQuickPaintedItem: pintura y multitáctil
│   ├── choosersettings.*    QSettings dentro de AppDataLocation
│   ├── chooserfeedback.*    QSoundEffect + ngfd (D-Bus) para la vibración
│   └── main.cpp             arranque, autotest y comprobación QML
├── qml/                     interfaz Silica
├── sounds/                  sonidos WAV
├── icons/                   iconos de lanzador
├── tools/generate_icons.py  generador del icono
├── docs/                    notas del port y publicación
└── rpm/                     empaquetado RPM
```

## Diferencias con la versión Android

- Sailfish ya entrega la ventana a pantalla completa y no permite ocultar la
  barra de estado del sistema, así que los ajustes «Full Screen» y «Additional
  Button Padding» de Android se han sustituido por un margen fijo adaptado a
  Silica.
- La vibración usa ngfd (`com.nokia.NonGraphicFeedback1`) en lugar de
  `Vibrator`/`VibrationEffect`, porque QtFeedback no está permitido por
  Harbour.
- No se incluyen la importación/exportación JSON de ajustes ni el selector de
  idioma de Android; el texto usa `qsTr()` y sigue el idioma del sistema.
- El efecto de «círculos negros» tras elegir en Single se ha adaptado a un
  destello del color medio que funde a negro.

## Documentación

- [Notas del port](docs/PORT_NOTES.md): mapa Android → Sailfish, hilos y
  comprobaciones.
- [Publicación](docs/PUBLISHING.md): crear el repositorio, etiquetas, CI y
  Chum.
- [Changelog](CHANGELOG.md)
- [Contribuir](CONTRIBUTING.md)
- [Seguridad](SECURITY.md)
- [Privacidad](PRIVACY.md)

## Licencia

GPL-3.0-or-later. Es un port de Chooser, Copyright (C) 2025 UrAvgCode,
publicado bajo la misma licencia. Los iconos de modo y los sonidos proceden de
ese proyecto.
