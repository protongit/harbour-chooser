# Privacidad

Chooser funciona por completo en el dispositivo.

## Qué datos usa

- **Ajustes**: modo, número de dedos/equipos, sonido, vibración, tamaños y
  tiempos. Se guardan en un `settings.ini` dentro del directorio de datos de la
  app (`QStandardPaths::AppDataLocation`).
- **Log de diagnóstico**: `chooser.log`, en el mismo directorio. Registra
  arranques, errores de sonido/vibración y capturas de demostración. No incluye
  datos personales.
- **Capturas de demostración**: solo si se ejecuta `--demo`, se escriben en
  `/tmp`. La app normal no crea capturas.

## Qué datos NO usa

- No hay cuentas, telemetría, analíticas ni publicidad.
- No hay conexiones de red.
- No se leen contactos, ubicación, cámara, micrófono ni archivos personales.
- No se comparte nada con terceros.

## Servicios del sistema

- **PulseAudio**: reproduce los sonidos incluidos en el paquete.
- **ngfd**: solicita los patrones de vibración del sistema.
- **Sailjail**: la app se ejecuta en el sandbox de Sailfish con el permiso
  `Audio`. La vibración usa el permiso base del sistema.

## Eliminar los datos

Al desinstalar el paquete, los ajustes y el log pueden permanecer en el
directorio de datos del usuario. Se pueden borrar manualmente:

```bash
rm -rf ~/.local/share/org.hensip/harbour-chooser
# o el directorio que muestre QStandardPaths::AppDataLocation
```

## Contacto

Para cualquier duda, abre un issue en
<https://github.com/protongit/harbour-chooser/issues>.
