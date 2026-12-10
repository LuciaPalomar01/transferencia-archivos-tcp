# Transferencia de archivos cliente/servidor por TCP 📡

Aplicación cliente/servidor en **C** con **sockets de Berkeley (POSIX)** para **enviar y descargar archivos** a través de una conexión **TCP**. El cliente indica la operación (enviar o descargar) y el nombre del archivo, y el servidor lo recibe o lo devuelve en bloques de 1 KB.

| | |
|---|---|
| **Asignatura** | Software de Comunicaciones (2º cuatrimestre) |
| **Curso** | 2º · Curso académico 2022-2023 |
| **Titulación** | Grado en Ingeniería Informática y Tecnologías Virtuales, Universidad Loyola |
| **Autora** | Lucía Palomar Sánchez |
| **Fecha** | Mayo de 2023 (entregado el 16/05/2023) |
| **Lenguaje** | C (Linux) |

---

## Cómo funciona

```
 CLIENTE                                         SERVIDOR (puerto N)
    │  socket() + connect() ──────────────────►  socket() + bind() + listen() + accept()
    │  1 byte: operación  'E' o 'D'  ─────────►  lee la operación
    │  nombre del archivo  ───────────────────►  lee el nombre
    │
    │  'E' (enviar):    datos del archivo ────►  los escribe en disco
    │  'D' (descargar): ◄──────────────────────  lee el archivo y envía los datos
    │  close()                                   close()
```

| Operación | Qué hace |
|---|---|
| `E` (enviar) | El cliente sube un archivo local al servidor |
| `D` (descargar) | El cliente descarga un archivo del servidor |

Los archivos se leen y escriben en **modo binario**, así que sirve para cualquier tipo de archivo, no solo texto. Todos los errores de sockets y ficheros se controlan y se muestran con `perror`.

**Probado:** subida y descarga de archivos binarios aleatorios de 50 a 200 KB; el archivo recibido es idéntico byte a byte al original en todas las pruebas (12 de 12).

## Compilar

Necesitas Linux (o WSL en Windows) y `gcc`:

```bash
gcc -o servidor servidor.c
gcc -o cliente cliente.c
```

## Uso

**1. Arrancar el servidor**, indicando el puerto:
```bash
./servidor 1234
```

**2. Desde el cliente**, indicando la IP del servidor, el puerto, la operación y el archivo:
```bash
# Enviar (subir) archivo.txt al servidor
./cliente 192.168.1.10 1234 E archivo.txt

# Descargar archivo.txt del servidor
./cliente 192.168.1.10 1234 D archivo.txt
```

Para probarlo en una sola máquina, usa `127.0.0.1` como IP.

> El servidor atiende **una conexión por ejecución**: después de cada transferencia termina y hay que volver a lanzarlo.

## Tecnologías y librerías

Solo la biblioteca estándar de C y la API de sockets POSIX:

| Cabecera | Uso |
|---|---|
| `<sys/socket.h>` | `socket`, `bind`, `listen`, `accept`, `connect` |
| `<arpa/inet.h>` | `inet_addr`, `htons`, `struct sockaddr_in` |
| `<unistd.h>` | `read`, `write`, `close` |
| `<stdio.h>`, `<stdlib.h>`, `<string.h>` | Ficheros (`fopen`, `fread`, `fwrite`), `atoi` y cadenas |

## Posibles mejoras

- **Separar los mensajes del protocolo:** la operación y el nombre del archivo se envían seguidos y sin delimitador. Como TCP es un flujo de bytes, el servidor podría leer parte de los datos del archivo junto con el nombre. Se arreglaría enviando primero la longitud del nombre o terminándolo con `\n`.
- **Atender varios clientes**, con un bucle de `accept()` y `fork()` o hilos.
- **Validar el nombre del archivo** en el servidor para que no se puedan leer ni escribir rutas fuera de su carpeta (por ejemplo, `../`).

## Estructura del repositorio

```
├── servidor.c    # servidor TCP: recibe o envía el archivo
└── cliente.c     # cliente TCP: elige la operación y el archivo
```

---

*Proyecto académico realizado en 2º del Grado en Ingeniería Informática y Tecnologías Virtuales (Universidad Loyola).*
