#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "../TADS/arvoreAVL.h"
#include "../TADS/tabelaHash.h"
#include "../TADS/registro.h"

// Pega o tempo do processador com precisao de nanossegundos
double obter_tempo_atual() {
    struct timespec ts;
    clock_gettime(CLOCK_MONOTONIC, &ts);
    return ts.tv_sec + (ts.tv_nsec / 1e9);
}

#define QTD_REGISTROS 1200000
#define QTD_TESTES 30
#define ARQUIVO_BD "dados.bin"


int main() {
    
    // FASE 1: Geração do Banco de Dados e Construção dos Índices
    srand(time(NULL)); // Garante aleatoriedade baseada no relógio do sistema
    printf("Inicializando o Banco de Dados...\n");
    gerarArquivoDados(ARQUIVO_BD, QTD_REGISTROS);

    NoAVL *indice_id_avl = NULL;
    NoAVL *indice_salario_avl = NULL;

    // Tabela Hash com capacidade de 105% em relação aos dados para forçar colisões.
    // Isso resulta em um fator de carga alto (~95%). O recomendável para mitigar colisões 
    // seria manter o fator de carga abaixo de 70% (capacidade > 130% dos dados). (recomendado é acima de 130%)
    TabelaHash *indice_id_hash = criarTabelaHash((int)(QTD_REGISTROS * 1.05)); 

    FILE *arquivo = fopen(ARQUIVO_BD, "rb");
    if (arquivo == NULL) {

        printf("Erro ao abrir o banco de dados.\n");
        return 1;
    }

    Funcionario f;
    int num_registro = 0;
    printf("Carregando indices para a memoria RAM...\n");
    while (fread(&f, sizeof(Funcionario), 1, arquivo) == 1) {
        indice_id_avl = inserirAVL(indice_id_avl, f.id_funcionario, num_registro);
        inserirHash(indice_id_hash, f.id_funcionario, num_registro);
        indice_salario_avl = inserirAVL(indice_salario_avl, (int)f.salario, num_registro);
        num_registro++;
    }
    printf("Indices carregados com sucesso!\n\n");

    // ==============================================================================
    // FASE 1.5: AUDITORIA VISUAL (Exigência de Intervalo da Dica 2 do PDF)
    // ==============================================================================
    // Só imprime na tela se a quantidade de registros for menor que 100 (testes de mesa exigido no pdf)
    if (QTD_REGISTROS <= 100) {
        printf("--- DICA 2: Caminhamento In-Ordem AVL (Chave) ---\n");
        imprimirInOrdemAVL(indice_id_avl);
        printf("\n");
        
        imprimirTabelaHash(indice_id_hash);
        
        printf("\n--- EXIGENCIA DO PDF: Imprimindo resultado de intervalo (Salario > 4000) ---\n");
        buscarIntervaloAVL(indice_salario_avl, 4000, ">", arquivo, QTD_REGISTROS);
        printf("\nPressione ENTER para iniciar o Benchmark pesado...");
        getchar();
    }

    // ==============================================================================
    // FASE 2: Preparação dos Dados de Teste (15 Existentes e 15 Aleatórios)
    // ==============================================================================
    int chaves_busca_id[QTD_TESTES];
    float chaves_busca_salario[QTD_TESTES];
    
    printf("Preparando 30 chaves de teste...\n");
    for (int i = 0; i < QTD_TESTES; i++) {
        if (i < 15) {
            // Sorteia uma posição qualquer usando o rand_grande para alcançar 1.000.000
            int posicao_sorteada = rand_grande() % QTD_REGISTROS;
            
            // Vai no disco e descobre qual ID real caiu nessa posição
            Funcionario temp = lerRegistro(arquivo, posicao_sorteada);
            chaves_busca_id[i] = temp.id_funcionario; 
        } else {
            // Gera um ID totalmente aleatório. 
            // Grandes chances de não existir, mas se existir, o sistema acha normalmente
            chaves_busca_id[i] = rand_grande();
        }
        
        // Salários variam, testando faixas de 3000 a 18000
        chaves_busca_salario[i] = 3000.0 + (i * 500); 
    }

    // Variáveis para medição de tempo
    double inicio, fim;

    printf("====================================================\n");
    printf("           INICIANDO BENCHMARK (30 EXECUCOES)       \n");
    printf("====================================================\n\n");

    // ==============================================================================
    // ESTRATÉGIA 1: Busca AVL (Atributo Chave)
    // ==============================================================================
    double soma_tempos = 0;
    printf("\n1) DETALHES BUSCA AVL (CHAVE):\n");
    for (int i = 0; i < QTD_TESTES; i++) {
       inicio = obter_tempo_atual();
        NoAVL* resultado = buscarAVL(indice_id_avl, chaves_busca_id[i]);
        if (resultado != NULL) {
            Funcionario func = lerRegistro(arquivo, resultado->numero_registro);
            (void)func;
        }
       fim = obter_tempo_atual();
       double tempo_iter = fim - inicio;
       soma_tempos += tempo_iter;
       printf("   -> Execucao %2d: Buscando ID %-6d | Tempo: %f s\n", i+1, chaves_busca_id[i], tempo_iter);
    }
    printf("=> TEMPO MEDIO AVL (CHAVE): %f segundos\n", soma_tempos / QTD_TESTES);

    // ==============================================================================
    // ESTRATÉGIA 2: Busca HASH (Atributo Chave)
    // ==============================================================================
    int total_colisoes = 0;
    int colisoes_temp = 0;
    soma_tempos = 0;
    
    printf("\n2) DETALHES BUSCA HASH (CHAVE):\n");
    for (int i = 0; i < QTD_TESTES; i++) {
        inicio = obter_tempo_atual();
        int pos = buscarHash(indice_id_hash, chaves_busca_id[i], &colisoes_temp);
        if (pos != -1) {
            Funcionario func = lerRegistro(arquivo, pos);
            (void)func;
        }
        fim = obter_tempo_atual();
        double tempo_iter = fim - inicio;
        soma_tempos += tempo_iter;
        total_colisoes += colisoes_temp;
        printf("   -> Execucao %2d: Buscando ID %-6d | Tempo: %f s | Colisoes: %d\n", i+1, chaves_busca_id[i], tempo_iter, colisoes_temp);
    }
    printf("=> TEMPO MEDIO HASH (CHAVE): %f segundos (Media de %.2f colisoes/busca)\n", soma_tempos / QTD_TESTES, (double)total_colisoes / QTD_TESTES);
    // ==============================================================================
    // ESTRATÉGIA 3: Busca Sequencial no Disco (Atributo Chave)
    // ==============================================================================
    soma_tempos = 0;
    printf("\n3) DETALHES BUSCA SEQ. DISCO (CHAVE):\n");
    for (int i = 0; i < QTD_TESTES; i++) {
        inicio = obter_tempo_atual();
        buscaSequencialPorChave(ARQUIVO_BD, chaves_busca_id[i]);
        fim = obter_tempo_atual();
        double tempo_iter = fim - inicio;
        soma_tempos += tempo_iter;
        printf("   -> Execucao %2d: Buscando ID %-6d | Tempo: %f s\n", i+1, chaves_busca_id[i], tempo_iter);
    }
    printf("=> TEMPO MEDIO SEQ. DISCO (CHAVE): %f segundos\n", soma_tempos / QTD_TESTES);

    // ==============================================================================
    // ESTRATÉGIA 4: Busca AVL por Intervalo (Atributo Não-Chave - Salário)
    // ==============================================================================
    soma_tempos = 0;
    printf("\n4) DETALHES BUSCA AVL INTERVALO (SALARIO > X):\n");
    for (int i = 0; i < QTD_TESTES; i++) {
        inicio = obter_tempo_atual();
        buscarIntervaloAVL(indice_salario_avl, (int)chaves_busca_salario[i], ">", arquivo, QTD_REGISTROS);
        fim = obter_tempo_atual();
        double tempo_iter = fim - inicio;
        soma_tempos += tempo_iter;
        printf("   -> Execucao %2d: Salario > %-7.2f | Tempo: %f s\n", i+1, chaves_busca_salario[i], tempo_iter);
    }
    printf("=> TEMPO MEDIO AVL (SALARIO): %f segundos\n", soma_tempos / QTD_TESTES);

    // ==============================================================================
    // ESTRATÉGIA 5: Busca Sequencial no Disco (Atributo Não-Chave - Salário)
    // ==============================================================================
    soma_tempos = 0;
    printf("\n5) DETALHES BUSCA SEQ. DISCO INTERVALO (SALARIO > X):\n");
    for (int i = 0; i < QTD_TESTES; i++) {
        inicio = obter_tempo_atual();
        
        // "Mutando" o terminal para não sujar a tela com milhares de impressões
        #ifdef _WIN32
            freopen("nul", "w", stdout);
        #else
            freopen("/dev/null", "w", stdout);
        #endif
        
        buscaSequencialPorSalario(ARQUIVO_BD, chaves_busca_salario[i], ">");
        
        // Restaurando o terminal
        #ifdef _WIN32
            freopen("CON", "w", stdout);
        #else
            freopen("/dev/tty", "w", stdout);
        #endif

        fim = obter_tempo_atual();
        double tempo_iter = fim - inicio;
        soma_tempos += tempo_iter;
        
        // Imprime o tempo desta iteração
        printf("   -> Execucao %2d: Salario > %-7.2f | Tempo: %f s\n", i+1, chaves_busca_salario[i], tempo_iter);
    }
    printf("=> TEMPO MEDIO SEQ. DISCO (SALARIO): %f segundos\n", soma_tempos / QTD_TESTES);
    printf("====================================================\n");

    // ==============================================================================
    // FASE 3: Limpeza de Memória (Finalização)
    // ==============================================================================
    fclose(arquivo);
    liberarAVL(indice_id_avl);
    liberarAVL(indice_salario_avl);
    liberarTabelaHash(indice_id_hash);

    return 0;
}