# Sistema de Control de Versiones (VCS) en C

Proyecto de **Sistemas Operativos (2024-2)**, Universidad del Cauca.

`versions` es un sistema de control de versiones sencillo, escrito en C, que funciona desde la línea de comandos. Permite guardar versiones de los archivos de un directorio, listarlas y recuperar cualquier versión anterior. Es una versión simplificada de la idea detrás de herramientas como Git.

## Funcionalidades

- **Agregar** una nueva versión de un archivo con un comentario.
- **Evitar duplicados**: si el contenido del archivo no cambió, no se guarda una versión nueva.
- **Listar** las versiones de un archivo, o todo lo almacenado en el repositorio.
- **Recuperar** cualquier versión anterior de un archivo.

## Cómo funciona

- Al usarlo por primera vez se crea un directorio oculto `.versions/` en la carpeta actual, que funciona como repositorio.
- Cada versión se identifica con el **hash SHA-256** de su contenido. Una copia del archivo se guarda en `.versions/` con ese hash como nombre, así que dos versiones con el mismo contenido nunca se almacenan dos veces.
- Los metadatos de cada versión (nombre del archivo, hash y comentario) se guardan como registros binarios en `.versions/versions.db`.
- Usa llamadas al sistema y funciones de bajo nivel de C para el manejo de archivos y directorios (`stat`, `mkdir`, `creat`, `fopen`, `fread`, `fwrite`).

## Tecnologías

C · GCC · Make · SHA-256 · Doxygen · Linux

## Compilación e instalación

Requiere `gcc` y `make` en Linux.

```bash
make            # compila el ejecutable "versions"
make install    # opcional: lo instala en /usr/local/bin
make doc        # opcional: genera la documentación con Doxygen
make clean      # borra los archivos compilados
make clean-repo # borra el repositorio .versions/ del directorio actual
```

## Uso

```
versions add ARCHIVO "Comentario"   Agrega una versión del archivo al repositorio
versions list ARCHIVO               Lista las versiones del archivo
versions list                       Lista todo lo almacenado en el repositorio
versions get NUMVER ARCHIVO         Recupera la versión NUMVER del archivo
```

### Ejemplo

```bash
$ echo "hola" > notas.txt
$ versions add notas.txt "Primera versión"

$ echo "chao" >> notas.txt
$ versions add notas.txt "Agrego una línea"

$ versions list notas.txt
Version: 1
Archivo: notas.txt
Hash: 133ee989293f92736301280c6f14c89d521200c17dcdcecca30cd20705332d44
Comentario: Primera versión
--------------------------------
Version: 2
Archivo: notas.txt
Hash: 4ab49559cd21f176fb591a1fa90645efe0e9f5966c528b2103d4ca1fdb112202
Comentario: Agrego una línea
--------------------------------

$ versions get 1 notas.txt
$ cat notas.txt
hola
```

## Estructura del código

| Archivo | Contenido |
|---|---|
| `main.c` | Punto de entrada: crea el repositorio y procesa los comandos |
| `versions.c` / `versions.h` | Lógica del control de versiones: agregar, listar y recuperar |
| `sha256.c` / `sha256.h` | Cálculo del hash SHA-256 de los archivos |
| `Makefile` | Compilación, instalación y generación de documentación |
| `Doxyfile` | Configuración de Doxygen |

## Autoras

- **Isabela Sánchez Saavedra**: [@Zombisa](https://github.com/Zombisa)
- **Isabela Mosquera Fernández**: [@isa0813](https://github.com/isa0813)

Plantilla base y enunciado del proyecto: Erwin Meza Vega (Universidad del Cauca).
