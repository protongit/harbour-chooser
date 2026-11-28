# Publicar en GitHub y Chum

Repositorio:

```text
https://github.com/protongit/harbour-chooser
```

## 1. Primera publicación

```bash
# Solo si el repositorio no existe todavía
gh repo create protongit/harbour-chooser --public

git remote add origin https://github.com/protongit/harbour-chooser.git
git push -u origin main
git push origin v1.0.1
```

Si ya existe el remoto:

```bash
git push -u origin main
git push origin v1.0.1
```

### Alternativa con SSH

```bash
git remote set-url origin git@github.com:protongit/harbour-chooser.git
git push -u origin main
git push origin v1.0.1
```

## 2. Metadatos del repositorio

Descripción sugerida:

> Native Sailfish OS multi-touch chooser: pick a random finger, split into
> teams or number everyone.

Topics:

```text
sailfishos sailfish qt qml chooser random multitouch jolla
```

Con `gh`:

```bash
gh repo edit protongit/harbour-chooser \
  --description "Native Sailfish OS multi-touch chooser: pick a random finger, split into teams or number everyone." \
  --add-topic sailfishos \
  --add-topic sailfish \
  --add-topic qt \
  --add-topic qml \
  --add-topic chooser \
  --add-topic random \
  --add-topic multitouch \
  --add-topic jolla
```

## 3. Etiqueta y release

El workflow `.github/workflows/sailfish-release.yml` se dispara con etiquetas
`v*` y construye RPM para `aarch64`, `armv7hl` e `i486` con el
[SailfishOS Platform SDK](https://docs.sailfishos.org/Tools/Platform_SDK/)
5.1.0.11. Después crea una release de GitHub con los RPM adjuntos.

```bash
git tag -a v1.0.1 -m "harbour-chooser 1.0.1"
git push origin main
git push origin v1.0.1
```

Comprueba la pestaña **Actions** y, cuando termine, que la release contiene los
tres RPM.

El workflow `.github/workflows/build.yml` compila solo `aarch64` en cada push a
`main` y en pull requests; sirve como comprobación rápida.

## 4. Chum

El `.spec` incluye los metadatos de Chum dentro del bloque
`%if 0%{?_chum}`:

- `DeveloperName: protongit`
- `Repo`, `Homepage` y `Bugtracker` apuntando a
  `protongit/harbour-chooser`
- `PackageIcon` apuntando a `main/icons/256x256/harbour-chooser.png`

Para enviarlo a Chum:

1. Crea un paquete en tu proyecto OBS (`home:protongit` o similar) para los
   targets de Sailfish OS.
2. Sube un `_service` con `tar_git` apuntando a
   `https://github.com/protongit/harbour-chooser.git`, `branch=main` y
   `revision=v1.0.1`.
3. Compila y valida en OBS.
4. Envía el paquete a `sailfishos:chum:testing`.

## 5. Jolla Store (Harbour)

El RPM pasa la validación:

```bash
sfdk -c target=SailfishOS-5.1.0.11-aarch64 check -s harbour \
  RPMS/harbour-chooser-1.0.1-1.aarch64.rpm
```

Para Harbour hace falta una cuenta en <https://harbour.jolla.com/> y subir el
RPM de cada arquitectura. El paquete no incluye dependencias fuera de la imagen
base.
