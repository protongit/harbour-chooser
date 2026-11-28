# Changelog

## 1.0.2

- Corrige la compilación en `armv7hl` e `i486`: en 32 bits `qreal` es `float`
  y las llamadas `qBound`/`qMax`/`qMin` mezclaban `double` y `qreal`.
- Primera release publicada desde GitHub Actions con los tres RPM.

## 1.0.1

- Icono rediseñado al estilo de las apps nativas de Sailfish OS: forma
  circular a sangre, degradado morado y glifo blanco del punto/anillo de
  Chooser. Generador reproducible en `tools/generate_icons.py`.
- Preparado para su publicación en GitHub: workflow de build y release,
  metadatos de Chum, README con badges, SECURITY, CONTRIBUTING y PRIVACY.

## 1.0.0

- Port nativo a Sailfish OS de Chooser.
- Modos Single, Group y Order con multitáctil real.
- Sonidos, vibración, tutorial, cover y ajustes persistentes.
- Autotest del motor (`--selftest`) y comprobación de QML (`--qmlcheck`).
