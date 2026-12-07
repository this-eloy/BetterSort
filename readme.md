# BetterSort | Comparador de Algoritmos de Ordenação

Aplicação web desenvolvida para a disciplina de **ARQORIN** (Instituto Federal de São Paulo — Câmpus Araraquara) com o objetivo de comparar experimentalmente o desempenho de diferentes algoritmos de ordenação e confrontar as medições reais com suas ordens de complexidade assintótica.

O projeto combina um **backend em C** (servidor HTTP próprio com sockets e medição de tempo em alta precisão) e um **frontend em HTML, CSS e JavaScript** com visualização interativa em gráficos via **Chart.js**.

---

## Capturas de Tela

| Tela Principal | Resultados Detalhados e Complexidade |
| <img src="tela-principal.png" alt="Tela Principal" width="100%"> | <img src="detalhes.png" alt="Resultados Detalhados" width="100%"> |

---

## Funcionalidades e Métricas

- **Algoritmos implementados:**
  - Bubble Sort (com flag de parada)
  - Insertion Sort
  - Insertion Sort (com busca binária)
  - Selection Sort
  - Shell Sort
  - Heap Sort
  - Quick Sort (partição de Lomuto com pivô no último elemento)
  - Quick Sort (com pivô aleatório)
  - Merge Sort (com vetor auxiliar único)
- **Cenários de entrada:** Aleatório (com semente configurável), Crescente, Decrescente, Quase ordenado (~5% fora do lugar) e leitura a partir de arquivos `.txt`.
- **Métricas coletadas:** Tempo de execução em milissegundos (mediana de 5 amostras), número de comparações e número de movimentações/trocas, além de corte automático para algoritmos $O(n^2)$ acima de $n = 16.000$.

---

## Branches do Repositório

- **`master` (Linux):** Versão principal utilizando sockets POSIX (`<sys/socket.h>`, `<arpa/inet.h>`, `<unistd.h>`).
- **`windows` (Windows):** Versão adaptada para compilação e execução em ambiente Windows (Winsock).

---

## Como Rodar

### Pré-requisitos
- Compilador **GCC** instalado no sistema (no Linux, via pacote `build-essential` ou `gcc`; no Windows, via **MinGW-w64** / **MSYS2** configurado no PATH).
- Navegador web moderno (Chrome, Firefox, Edge, Brave, etc.) com acesso à internet para carregar a biblioteca **Chart.js** via CDN.

### Linux (branch `master`)

1. **Clone o repositório e entre na pasta do projeto:**
   ```bash
   git clone https://github.com/this-eloy/BetterSort.git
   cd BetterSort
   ```

2. **Compile o servidor e os algoritmos em C usando o GCC:**
   ```bash
   gcc -O2 servidor.c ordenacao.c -o servidor
   ```

3. **Inicie o servidor local:**
   ```bash
   ./servidor
   ```

4. **Acesse a aplicação no navegador:**
   Abra o navegador e acesse **`http://localhost:8080`** para configurar os algoritmos, cenários e tamanhos dos vetores. *(Mantenha o terminal aberto enquanto estiver usando a interface; para encerrar o servidor, pressione `Ctrl + C`).*

---

### Windows (branch `windows`)

1. **Clone o repositório, entre na pasta e mude para a branch `windows`:**
   ```bash
   git clone https://github.com/this-eloy/BetterSort.git
   cd BetterSort
   git checkout windows
   ```

2. **Compile o servidor com o GCC (MinGW) linkando a biblioteca Winsock (`-lws2_32`):**
   ```bash
   gcc -O2 servidor.c ordenacao.c -o servidor.exe -lws2_32
   ```

3. **Inicie o servidor local:**
   ```bash
   servidor.exe
   ```

4. **Acesse a aplicação no navegador:**
   Abra o navegador e acesse **`http://localhost:8080`** para utilizar a aplicação. *(Mantenha o terminal aberto enquanto estiver usando a interface; para encerrar o servidor, pressione `Ctrl + C`).*

---

## Autores

- **Larissa**
- **Leslie**
- **Victor**
