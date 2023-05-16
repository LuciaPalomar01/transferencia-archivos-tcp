#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

#define BUF_SIZE 1024

void error(char *msg) {
    perror(msg);
    exit(1);
}

int main(int argc, char *argv[]) {       // ./cliente 192.168.175.128 1234 E archivo.txt    ./cliente 192.168.175.128 1234 D archivo.txt
    int sock_fd, port_no, n;
    struct sockaddr_in server_addr;
    char buffer[BUF_SIZE], op, filename[BUF_SIZE];
    FILE *file;

    if (argc < 5) {
        fprintf(stderr, "Uso: %s <IP del servidor> <puerto> <E/D> <nombre del archivo>\n", argv[0]);
        exit(1);
    }

    port_no = atoi(argv[2]);
    op = argv[3][0];
    strcpy(filename, argv[4]);

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        error("ERROR: No se pudo abrir el socket.");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = inet_addr(argv[1]);
    server_addr.sin_port = htons(port_no);

    if (connect(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR: No se pudo establecer conexión con el servidor.");
    }

    memset(buffer, 0, BUF_SIZE);
    buffer[0] = op;

    n = write(sock_fd, buffer, 1);
    if (n < 0) {
        error("ERROR: No se pudo enviar la operación al servidor.");
    }

    memset(buffer, 0, BUF_SIZE);
    strcpy(buffer, filename);

    n = write(sock_fd, buffer, strlen(buffer));
    if (n < 0) {
        error("ERROR: No se pudo enviar el nombre del archivo al servidor.");
    }

    if (op == 'E') {
        file = fopen(filename, "rb");
        if (file == NULL) {
            error("ERROR: No se pudo abrir el archivo a enviar.");
        }

        while ((n = fread(buffer, 1, BUF_SIZE, file)) > 0) {
            if (write(sock_fd, buffer, n) < 0) {
                error("ERROR: No se pudo enviar el archivo al servidor.");
            }
        }

        fclose(file);
        printf("Archivo enviado exitosamente.\n");
    } else if (op == 'D') {
        file = fopen(filename, "wb");
        if (file == NULL) {
            error("ERROR: No se pudo crear el archivo a descargar.");
        }

        while ((n = read(sock_fd, buffer, BUF_SIZE)) > 0) {
            if (fwrite(buffer, 1, n, file) < n) {
                error("ERROR: No se pudo escribir el archivo descargado.");
            }
        }

        fclose(file);
        printf("Archivo descargado exitosamente.\n");
    }

    close(sock_fd);

    return 0;
}

