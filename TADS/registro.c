#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "registro.h"


// Mesma função auxiliar dos trabalhos anteriores para gerar números aleatorios até ~1bilhao, 
// pois o limite do rand() padrao no windows é apenas 32767 
int rand_grande() {
    return (rand() * 32768) + rand();
}

// Função Auxiliar de Impressão
void imprimirFuncionario(Funcionario f) {
    printf("ID: %-8d | Nome: %-20s | Cargo: %-22s | Idade: %d | Salario: R$ %.2f\n", 
           f.id_funcionario, f.nome, f.cargo, f.idade, f.salario);
}

//Função de Geração e Inicialização
void gerarArquivoDados(const char *nomeArquivo, int quantidade) {
    FILE *arquivo = fopen(nomeArquivo, "wb");
    if (arquivo == NULL) {
        printf("Erro ao criar o arquivo de banco de dados!\n");
        return;
    }

    const char *nomes[] = {"Ana", "Carlos", "Beatriz", "Daniel", "Eduarda", "Fernando", "Gabriela", "Henrique", "Isabela", "Joao", "Laura", "Marcelo", "Natalia", "Otavio", "Paula", "Rafael", "Sofia", "Thiago", "Vitoria", "Bruno"};
    const char *sobrenomes[] = {"Silva", "Souza", "Costa", "Santos", "Lima", "Alves", "Ribeiro", "Martins", "Carvalho", "Gomes", "Mendes", "Ferreira", "Rodrigues", "Almeida", "Nunes", "Vieira", "Barbosa", "Rocha", "Dias", "Moraes"};
    const char *cargos[] = {"Desenvolvedor Junior", "Desenvolvedor Pleno", "Desenvolvedor Senior", "Analista de Sistemas", "Gerente de Projetos", "Arquiteto de Software", "Tech Lead", "Engenheiro de Dados", "Cientista de Dados", "DevOps", "QA", "Scrum Master"};

    int num_nomes = sizeof(nomes) / sizeof(nomes[0]);
    int num_sobrenomes = sizeof(sobrenomes) / sizeof(sobrenomes[0]);
    int num_cargos = sizeof(cargos) / sizeof(cargos[0]);

    int id_atual = 1000; // O primeiro ID da empresa começa em 1000

    for (int i = 0; i < quantidade; i++) {
        Funcionario f;
        
        // Garante IDs únicos, crescentes, com saltos imprevisíveis de 1 a 10 posições
        f.id_funcionario = id_atual;
        id_atual += (rand_grande() % 10) + 1; 
        
        sprintf(f.nome, "%s %s", nomes[rand_grande() % num_nomes], sobrenomes[rand_grande() % num_sobrenomes]);
        strcpy(f.cargo, cargos[rand_grande() % num_cargos]);
        
        f.idade = 20 + (rand_grande() % 40); // Idade entre 20 e 59
        
        // Variabilidade  de salários para os testes de intervalo funcionarem perfeitamente
        float salario_base = 3000.0 + (rand_grande() % 15000); 
        float centavos = (rand_grande() % 100) / 100.0;        
        f.salario = salario_base + centavos; 

        fwrite(&f, sizeof(Funcionario), 1, arquivo);
    }

    fclose(arquivo);
    printf("Arquivo '%s' gerado com sucesso com %d registros.\n", nomeArquivo, quantidade);
}

// Função de Acesso Direto (Disco)
Funcionario lerRegistro(FILE *arquivo, int numero_registro) {
    Funcionario f;
    f.id_funcionario = -1; 

    if (arquivo == NULL) return f;

    long offset = (long)numero_registro * sizeof(Funcionario);
    fseek(arquivo, offset, SEEK_SET);
    fread(&f, sizeof(Funcionario), 1, arquivo);

    return f;
}

// Funções de Busca Sequencial (O(n))
int buscaSequencialPorChave(const char *nomeArquivo, int id_buscado) {
    FILE *arquivo = fopen(nomeArquivo, "rb");
    if (arquivo == NULL) return -1;

    Funcionario f;
    int posicao = 0;
    int encontrado = -1;

    while (fread(&f, sizeof(Funcionario), 1, arquivo) == 1) {
        if (f.id_funcionario == id_buscado) {
            encontrado = posicao;
            break; 
        }
        posicao++;
    }

    fclose(arquivo);
    return encontrado;
}

void buscaSequencialPorSalario(const char *nomeArquivo, float salario_buscado, const char* operador) {
    FILE *arquivo = fopen(nomeArquivo, "rb");
    if (arquivo == NULL) return;

    Funcionario f;
    int encontrou_algum = 0;

    
    while (fread(&f, sizeof(Funcionario), 1, arquivo) == 1) {
        int condicao_atendida = 0;

        if (strcmp(operador, ">") == 0 && f.salario > salario_buscado) condicao_atendida = 1;
        else if (strcmp(operador, ">=") == 0 && f.salario >= salario_buscado) condicao_atendida = 1;
        else if (strcmp(operador, "<") == 0 && f.salario < salario_buscado) condicao_atendida = 1;
        else if (strcmp(operador, "<=") == 0 && f.salario <= salario_buscado) condicao_atendida = 1;

        if (condicao_atendida) {
            // manter a função comentada, pois foi utilizada somente para o teste de mesa (com menos de 100 registro conforme exigido no pdf) 
            // e para não sujar a tela com milhares de impressões no benchmark pesado
            //imprimirFuncionario(f); 
            encontrou_algum = 1;
        }
    }

    if (!encontrou_algum) {
        
    }

    fclose(arquivo);
}