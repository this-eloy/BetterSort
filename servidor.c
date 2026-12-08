#define _POSIX_C_SOURCE 200809L
#include "ordenacao.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#ifdef _WIN32
#include <winsock2.h>
#include <ws2tcpip.h>
#include <windows.h>
typedef SOCKET Socket;
#define fechar_socket closesocket
#define ler_socket(socket, buffer, tamanho) recv(socket, buffer, (int)(tamanho), 0)
#define enviar_socket(socket, buffer, tamanho) send(socket, buffer, (int)(tamanho), 0)
#else
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
typedef int Socket;
#define INVALID_SOCKET (-1)
#define SOCKET_ERROR (-1)
#define fechar_socket close
#define ler_socket(socket, buffer, tamanho) read(socket, buffer, tamanho)
#define enviar_socket(socket, buffer, tamanho) write(socket, buffer, tamanho)
#endif

#define PORTA 8080
#define BUFFER_TAM 65536

static void escrever_tudo(Socket fd, const void *buf, size_t len);
static double agora_ms(void);
static void gerar_vetor(int *vetor, size_t n, const char *tipo, unsigned int seed);
static int comparar_double(const void *a, const void *b);
static Algoritmo parse_algoritmo(const char *nome);
static void enviar_arquivo(Socket cliente_fd, const char *caminho, const char *content_type);
static void processar_api(Socket cliente_fd, const char *query);

static void escrever_tudo(Socket fd, const void *buf, size_t len) {
    const char *ptr = (const char *)buf;
    size_t total = 0;
    while (total < len) {
        int escritos = enviar_socket(fd, ptr + total, len - total);
        if (escritos <= 0) {
            break;
        }
        total += (size_t)escritos;
    }
}

static double agora_ms(void) {
#ifdef _WIN32
    LARGE_INTEGER contador, frequencia;
    QueryPerformanceFrequency(&frequencia);
    QueryPerformanceCounter(&contador);
    return (double)contador.QuadPart * 1000.0 / (double)frequencia.QuadPart;
#else
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return (double)ts.tv_sec * 1000.0 + (double)ts.tv_nsec / 1000000.0;
#endif
}

static void gerar_vetor(int *vetor, size_t n, const char *tipo, unsigned int seed) {
    size_t i;
    srand(seed);

    if (strcmp(tipo, "ascending") == 0) {
        for (i = 0; i < n; i++) {
            vetor[i] = (int)i;
        }
    } else if (strcmp(tipo, "descending") == 0) {
        for (i = 0; i < n; i++) {
            vetor[i] = (int)(n - i);
        }
    } else if (strcmp(tipo, "nearly") == 0) {
        size_t trocas = n / 20;
        if (trocas == 0 && n > 1) {
            trocas = 1;
        }
        for (i = 0; i < n; i++) {
            vetor[i] = (int)i;
        }
        for (i = 0; i < trocas; i++) {
            size_t a = (size_t)rand() % n;
            size_t b = (size_t)rand() % n;
            int temp = vetor[a];
            vetor[a] = vetor[b];
            vetor[b] = temp;
        }
    } else {
        for (i = 0; i < n; i++) {
            vetor[i] = rand() % (int)(n * 10 + 1);
        }
    }
}

static int comparar_double(const void *a, const void *b) {
    double da = *(const double *)a;
    double db = *(const double *)b;
    return (da > db) - (da < db);
}

static Algoritmo parse_algoritmo(const char *nome) {
    if (strcmp(nome, "bubble") == 0) return BUBBLE_SORT;
    if (strcmp(nome, "insertion") == 0) return INSERTION_SORT;
    if (strcmp(nome, "insertionbin") == 0) return INSERTION_BINARIO_SORT;
    if (strcmp(nome, "selection") == 0) return SELECTION_SORT;
    if (strcmp(nome, "shell") == 0) return SHELL_SORT;
    if (strcmp(nome, "heap") == 0) return HEAP_SORT;
    if (strcmp(nome, "quick") == 0) return QUICK_SORT;
    if (strcmp(nome, "quickrand") == 0) return QUICK_ALEATORIO_SORT;
    return MERGE_SORT;
}

static void enviar_arquivo(Socket cliente_fd, const char *caminho, const char *content_type) {
    FILE *f = fopen(caminho, "rb");
    char cabecalho[512];
    char bloco[4096];
    size_t lidos;

    if (!f) {
        const char *not_found = "HTTP/1.1 404 Not Found\r\nContent-Length: 9\r\n\r\nNot Found";
        escrever_tudo(cliente_fd, not_found, strlen(not_found));
        return;
    }

    fseek(f, 0, SEEK_END);
    long tamanho = ftell(f);
    fseek(f, 0, SEEK_SET);

    snprintf(cabecalho, sizeof(cabecalho),
             "HTTP/1.1 200 OK\r\nContent-Type: %s\r\nContent-Length: %ld\r\nConnection: close\r\n\r\n",
             content_type, tamanho);
    escrever_tudo(cliente_fd, cabecalho, strlen(cabecalho));

    while ((lidos = fread(bloco, 1, sizeof(bloco), f)) > 0) {
        escrever_tudo(cliente_fd, bloco, lidos);
    }

    fclose(f);
}

static void processar_api(Socket cliente_fd, const char *query) {
    char algo_str[32] = "bubble";
    char tipo_str[32] = "random";
    size_t n = 1000;
    unsigned int seed = 42;
    char resposta[1024];
    char cabecalho[512];

    const char *p_algo = strstr(query, "algo=");
    const char *p_tipo = strstr(query, "type=");
    const char *p_n = strstr(query, "n=");
    const char *p_seed = strstr(query, "seed=");

    if (p_algo) sscanf(p_algo + 5, "%31[^& ]", algo_str);
    if (p_tipo) sscanf(p_tipo + 5, "%31[^& ]", tipo_str);
    if (p_n) sscanf(p_n + 2, "%zu", &n);
    if (p_seed) sscanf(p_seed + 5, "%u", &seed);

    Algoritmo algo = parse_algoritmo(algo_str);
    int quadratico = (algo == BUBBLE_SORT || algo == INSERTION_SORT ||
    algo == INSERTION_BINARIO_SORT || algo == SELECTION_SORT);

    if (quadratico && n > 16000) {
        snprintf(resposta, sizeof(resposta),
                 "{\"status\":\"Não medido (n > 16.000)\",\"tempo\":0,\"min\":0,\"max\":0,\"comparacoes\":0,\"movimentacoes\":0}");
    } else {
        int *base = (int *)malloc(n * sizeof(int));
        int *copia = (int *)malloc(n * sizeof(int));
        double amostras[5];
        Ordenacao dados;
        dados.vetor = copia;
        dados.tamanho = n;

        gerar_vetor(base, n, tipo_str, seed);

        memcpy(copia, base, n * sizeof(int));
        ordenar_vetor(&dados, algo);

        for (int a = 0; a < 5; a++) {
            int lotes = 0;
            double acumulado = 0.0;
            while (acumulado < 5.0 && lotes < 200) {
                memcpy(copia, base, n * sizeof(int));
                double t0 = agora_ms();
                ordenar_vetor(&dados, algo);
                double t1 = agora_ms();
                acumulado += (t1 - t0);
                lotes++;
            }
            amostras[a] = acumulado / (double)lotes;
        }

        qsort(amostras, 5, sizeof(double), comparar_double);

        snprintf(resposta, sizeof(resposta),
                 "{\"status\":\"OK\",\"tempo\":%.6f,\"min\":%.6f,\"max\":%.6f,\"comparacoes\":%lu,\"movimentacoes\":%lu}",
                 amostras[2], amostras[0], amostras[4],
                 (unsigned long)dados.metricas.comparacoes,
                 (unsigned long)dados.metricas.movimentacoes);

        free(base);
        free(copia);
    }

    snprintf(cabecalho, sizeof(cabecalho),
             "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\nContent-Length: %zu\r\nConnection: close\r\n\r\n",
             strlen(resposta));
    escrever_tudo(cliente_fd, cabecalho, strlen(cabecalho));
    escrever_tudo(cliente_fd, resposta, strlen(resposta));
}

int main(void) {
    Socket server_fd, cliente_fd;
    struct sockaddr_in endereco;
    int opt = 1;
    char buffer[BUFFER_TAM];

#ifdef _WIN32
    WSADATA winsock;
    if (WSAStartup(MAKEWORD(2, 2), &winsock) != 0) {
        fprintf(stderr, "Erro ao inicializar Winsock\n");
        return 1;
    }
#endif

    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == INVALID_SOCKET) {
        fprintf(stderr, "Erro ao criar socket\n");
        goto erro;
    }
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, (const char *)&opt, sizeof(opt));

    endereco.sin_family = AF_INET;
    endereco.sin_addr.s_addr = INADDR_ANY;
    endereco.sin_port = htons(PORTA);

    if (bind(server_fd, (struct sockaddr *)&endereco, sizeof(endereco)) == SOCKET_ERROR) {
        fprintf(stderr, "Erro no bind\n");
        goto erro;
    }

    if (listen(server_fd, 10) == SOCKET_ERROR) {
        fprintf(stderr, "Erro no listen\n");
        goto erro;
    }
    printf("Servidor rodando em http://localhost:%d\n", PORTA);

    while (1) {
        cliente_fd = accept(server_fd, NULL, NULL);
        if (cliente_fd == INVALID_SOCKET) {
            continue;
        }

        int lidos = ler_socket(cliente_fd, buffer, sizeof(buffer) - 1);
        if (lidos > 0) {
            buffer[lidos] = '\0';
            if (strncmp(buffer, "GET /api/ordenar?", 17) == 0) {
                processar_api(cliente_fd, buffer + 17);
            } else if (strncmp(buffer, "GET /style.css", 14) == 0) {
                enviar_arquivo(cliente_fd, "style.css", "text/css; charset=utf-8");
            } else if (strncmp(buffer, "GET /main.js", 12) == 0) {
                enviar_arquivo(cliente_fd, "main.js", "application/javascript; charset=utf-8");
            } else if (strncmp(buffer, "GET /logo.png", 13) == 0) {
                enviar_arquivo(cliente_fd, "logo.png", "image/png");
            } else if (strncmp(buffer, "GET /favicon.png", 16) == 0) {
                enviar_arquivo(cliente_fd, "favicon.png", "image/png");
            } else {
                enviar_arquivo(cliente_fd, "index.html", "text/html; charset=utf-8");
            }
        }

        fechar_socket(cliente_fd);
    }

erro:
    if (server_fd != INVALID_SOCKET) {
        fechar_socket(server_fd);
    }
#ifdef _WIN32
    WSACleanup();
#endif
    return 1;
}
