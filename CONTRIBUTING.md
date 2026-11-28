# Contribuir a Chooser

Gracias por querer mejorar el port. Este proyecto es pequeño y prioriza que la
app sea fiable en el dispositivo por encima de añadir funciones.

## Entorno

- Sailfish SDK con el target `SailfishOS-5.1.0.11-aarch64` (o el de tu
  dispositivo).
- Qt 5.6 y Silica. Evita APIs de Qt posteriores a 5.6.
- C++11 y QML.

## Compilar y probar

```bash
sfdk -c target=SailfishOS-5.1.0.11-aarch64 build
sfdk -c target=SailfishOS-5.1.0.11-aarch64 check -s harbour \
  RPMS/harbour-chooser-*.aarch64.rpm
```

Antes de enviar un cambio, ejecuta en el dispositivo (o en el binario
compilado):

```bash
harbour-chooser --selftest
QT_QPA_PLATFORM=minimal harbour-chooser --qmlcheck
QT_QPA_PLATFORM=minimal harbour-chooser --touchtest
QT_QPA_PLATFORM=minimal harbour-chooser --hapticcheck
```

`--demo=single|group|order` permite revisar el render sin tocar la pantalla.

## Estilo

- Mantén la lógica de juego en `ChooserEngine` (sin dependencias de QML) y la
  pintura/entrada en `ChooserBoard`.
- Respeta los tiempos y reglas de `docs/PORT_NOTES.md`; si cambias una regla
  del original, documéntalo.
- QML: usa Silica (`Page`, `Label`, `Slider`, `TextSwitch`...) y los
  componentes de `qml/components`.
- No añadas dependencias que Harbour no permita (por ejemplo QtFeedback).
- Los textos nuevos deben ir en `qsTr()`.

## Commits y pull requests

- Un cambio por PR, con una descripción de qué problema resuelve.
- Incluye la salida de las comprobaciones que hayas ejecutado.
- No reformatees archivos que no tengan que ver con el cambio.
- Al enviar una contribución aceptas que se publique bajo
  GPL-3.0-or-later.

## Licencia

El proyecto es GPL-3.0-or-later. Es un port de
[Chooser](https://github.com/UrAvgCode/Chooser), Copyright (C) 2025 UrAvgCode.
