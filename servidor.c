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

int main(int argc, char *argv[]) {
    int sock_fd, client_fd, port_no, n;
    socklen_t client_len;
    struct sockaddr_in server_addr, client_addr;
    char buffer[BUF_SIZE], op, filename[BUF_SIZE];
    FILE *file;

    if (argc < 2) {
        fprintf(stderr, "Uso: %s <puerto>\n", argv[0]);
        exit(1);
    }

    port_no = atoi(argv[1]);

    sock_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (sock_fd < 0) {
        error("ERROR: No se pudo abrir el socket.");
    }

    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(port_no);

    if (bind(sock_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        error("ERROR: No se pudo hacer el bind del socket.");
    }

    listen(sock_fd, 1);

    client_len = sizeof(client_addr);
    client_fd = accept(sock_fd, (struct sockaddr *)&client_addr, &client_len);
    if (client_fd < 0) {
        error("ERROR: No se pudo aceptar la conexión con el cliente.");
    }

    memset(buffer, 0, BUF_SIZE);
    n = read(client_fd, buffer, 1);
    if (n < 0) {
        error("ERROR: No se pudo leer la operación del cliente.");
    }

    op = buffer[0];

    memset(buffer, 0, BUF_SIZE);
    n = read(client_fd, buffer, BUF_SIZE);
    if (n < 0) {
        error("ERROR: No se pudo leer el nombre del archivo del cliente.");
    }

    strcpy(filename, buffer);

    if (op == 'E') {
        file = fopen(filename, "wb");
        if (file == NULL) {
            error("ERROR: No se pudo crear el archivo a recibir.");
        }

        while ((n = read(client_fd, buffer, BUF_SIZE)) > 0) {
            if (fwrite(buffer, 1, n, file) < n) {
                error("ERROR: No se pudo escribir el archivo recibido.");
            }
        }

        fclose(file);
        printf("Archivo recibido exitosamente.\n");
    } else if (op == 'D') {
        file = fopen(filename, "rb");
        if (file == NULL) {
            error("ERROR: No se pudo abrir el archivo a enviar.");
        }

        while ((n = fread(buffer, 1, BUF_SIZE, file)) > 0) {
            if (write(client_fd, buffer, n) < 0) {
                error("ERROR: No se pudo enviar el archivo al cliente.");
            }
        }

        fclose(file);
        printf("Archivo enviado exitosamente.\n");
    }

    close(client_fd);
    close(sock_fd);

    return 0;
}

