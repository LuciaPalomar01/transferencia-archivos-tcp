# Transferencia de archivos cliente/servidor por TCP

Aplicación cliente/servidor desarrollada en C con sockets de Berkeley (POSIX) para enviar y descargar archivos a través de una conexión TCP. El cliente indica la operación que quiere realizar y el nombre del archivo, y el servidor lo recibe o lo devuelve en bloques de 1 KB.

| | |
|---|---|
| **Asignatura** | Software de Comunicaciones |
| **Titulación** | Grado en Ingeniería Informática y Tecnologías Virtuales, Universidad Loyola |
| **Autor** | Lucía Palomar Sánchez |
| **Año** | 2023 |
| **Lenguaje** | C (Linux) |

---

## Funcionamiento

El servidor se queda escuchando en el puerto indicado y, cuando el cliente se conecta, este le envía primero un byte con la operación (`E` para enviar o `D` para descargar) y después el nombre del archivo. En el caso de un envío, el cliente transmite el contenido del archivo y el servidor lo escribe en disco; en el caso de una descarga, es el servidor quien lee el archivo y envía los datos al cliente. Al terminar, ambos cierran la conexión.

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

Los archivos se leen y escriben en modo binario, por lo que la aplicación sirve para cualquier tipo de archivo y no solo para texto. Asimismo, todos los errores de sockets y ficheros se controlan y se muestran con `perror`.

Para comprobar su funcionamiento, se han realizado subidas y descargas de archivos binarios aleatorios de entre 50 y 200 KB. En las 12 pruebas el archivo recibido es idéntico byte a byte al original.

## Compilación

El proyecto necesita Linux (o WSL en Windows) y `gcc`:

```bash
gcc -o servidor servidor.c
gcc -o cliente cliente.c
```

## Uso

En primer lugar se arranca el servidor, indicando el puerto:

```bash
./servidor 1234
```

Después, desde el cliente se indican la IP del servidor, el puerto, la operación y el archivo:

```bash
# Enviar (subir) archivo.txt al servidor
./cliente 192.168.1.10 1234 E archivo.txt

# Descargar archivo.txt del servidor
./cliente 192.168.1.10 1234 D archivo.txt
```

Para probarlo en una sola máquina basta con usar `127.0.0.1` como IP. Hay que tener en cuenta que el servidor atiende una única conexión por ejecución, de modo que después de cada transferencia termina y es necesario volver a lanzarlo.

## Librerías

Solo se utilizan la biblioteca estándar de C y la API de sockets POSIX: `<sys/socket.h>` para `socket`, `bind`, `listen`, `accept` y `connect`; `<arpa/inet.h>` para `inet_addr`, `htons` y `struct sockaddr_in`; `<unistd.h>` para `read`, `write` y `close`; y `<stdio.h>`, `<stdlib.h>` y `<string.h>` para los ficheros (`fopen`, `fread`, `fwrite`), `atoi` y el manejo de cadenas.

## Posibles mejoras

La operación y el nombre del archivo se envían seguidos y sin delimitador. Como TCP es un flujo de bytes, el servidor podría leer parte de los datos del archivo junto con el nombre; esto se solucionaría enviando primero la longitud del nombre o terminándolo con `\n`. Por otro lado, el servidor podría atender a varios clientes con un bucle de `accept()` y `fork()` o hilos, y debería validar el nombre del archivo para impedir el acceso a rutas fuera de su carpeta (por ejemplo, con `../`).

## Estructura del repositorio

```
├── servidor.c    # servidor TCP: recibe o envía el archivo
└── cliente.c     # cliente TCP: elige la operación y el archivo
```

---

*Proyecto académico de la asignatura de Software de Comunicaciones, Grado en Ingeniería Informática y Tecnologías Virtuales (Universidad Loyola).*
