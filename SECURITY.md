# Política de seguridad

## Versiones soportadas

| Versión | Soporte |
| --- | --- |
| 1.0.x | Sí |

## Cómo reportar una vulnerabilidad

No abras un issue público para problemas de seguridad. Usa el
[aviso privado de seguridad de GitHub](https://github.com/protongit/harbour-chooser/security/advisories/new)
del repositorio.

Incluye, si es posible:

- versión de la app y de Sailfish OS;
- dispositivo y arquitectura;
- pasos para reproducir el problema;
- impacto esperado y cualquier prueba de concepto.

Se intentará confirmar la recepción y publicar una corrección en un plazo
razonable. No se comparte información del reporte antes de que exista una
solución.

## Alcance

Chooser es una aplicación local:

- no hace peticiones de red;
- no recopila ni envía datos;
- guarda únicamente ajustes y un log de diagnóstico en
  `QStandardPaths::AppDataLocation`;
- usa PulseAudio para los sonidos y ngfd para la vibración.

Los problemas relacionados con el sandbox de Sailfish OS, el compositor o los
servicios del sistema deben reportarse al proyecto correspondiente.
