# Notas del port

Mapa entre la app Android original y esta versión nativa para Sailfish OS.

| Chooser (Android) | harbour-chooser (Sailfish OS) |
| --- | --- |
| `Chooser : View` + `Canvas` | `ChooserBoard : QQuickPaintedItem` + `QPainter` |
| `MotionEvent` (multitáctil) | `QTouchEvent` en `ChooserBoard::touchEvent()` |
| `CircleManager` / `Circle` | `ChooserEngine` + `QVector<ChooserCircle>` |
| `SoundPool` + Opus | `QSoundEffect` + WAV (48 kHz, mono) |
| `Vibrator` / `VibrationEffect` | ngfd por D-Bus (`com.nokia.NonGraphicFeedback1`) |
| Jetpack Compose + Material 3 | QML + Silica |
| `SettingsDataStore` (JSON) | `QSettings` en `AppDataLocation/settings.ini` |
| Tutorial con páginas Compose | `TutorialPage.qml` + ilustraciones animadas |
| Iconos vectoriales Android | SVG con los mismos `pathData` |
| Icono de lanzador (círculo morado) | `tools/generate_icons.py`: forma a sangre, degradado y glifo blanco |

## Lógica

`ChooserEngine` reproduce las reglas del original:

- Cada dedo crece a 0,6 px/ms hasta `50 dp` (12 % del lado corto).
- El anillo exterior gira y el círculo respira un ±8 %.
- La selección se reprograma cada vez que entra un dedo y solo se ejecuta
  cuando hay más dedos que ganadores.
- **Single** baraja los dedos, conserva `count` ganadores, descarta el resto y
  tiñe el fondo con el color medio.
- **Group** baraja, reparte en equipos con diferencia máxima de un dedo y
  asigna un color por equipo con una transición de 100 ms.
- **Order** elige un dedo no numerado cada `min(3000 / n, 800)` ms, le asigna
  el siguiente número y lanza un número flotante.
- Al levantar todos los dedos, el resultado se mantiene durante el tiempo de
  vida configurado y luego se limpia. Un toque nuevo lo borra antes si
  «limpiar al tocar» está activo.

## Hilos

`QQuickPaintedItem::paint()` se ejecuta en el hilo de render mientras el hilo
GUI está bloqueado (garantía de Qt 5.6). Todas las mutaciones del motor
(temporizador y eventos táctiles) ocurren en el hilo GUI, así que no hacen
falta mutex.

## Comprobaciones

- `--selftest`: 8 escenarios, 24 aserciones del motor.
- `--qmlcheck`: carga las 5 páginas QML con la plataforma `minimal`.
- `--hapticcheck`: comprueba el marshalling de ngfd y el estado de los tres
  sonidos (`Ready`).
- `--touchtest`: construye un `QTouchDevice` y envía `TouchBegin`, `TouchUpdate`
  y `TouchEnd` reales a `ChooserBoard`; verifica altas, movimiento, selección y
  reinicio.
- `--demo=single|group|order|idle|settings|tutorial`: inyecta dedos y guarda
  una captura con `grabToImage`.

Las capturas de `screenshots/` se generaron en el Jolla Phone con
`--demo=single`, `--demo=group` y `--demo=order`.

## Pendiente de verificación manual

- Instalación system-wide con `pkcon` (requiere la contraseña de desarrollo).
- Prueba multitáctil real con varios dedos y confirmación visual del
  lanzador, la cover y los botones superiores.
