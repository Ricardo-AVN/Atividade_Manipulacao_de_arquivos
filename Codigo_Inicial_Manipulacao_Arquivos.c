#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define ARQUIVO_TEXTO "alunos.txt"
#define ARQUIVO_BINARIO "alunos.dat"
#define TAM_NOME 50

typedef struct {
    int ra;
    char nome[TAM_NOME];
    float media;
} Aluno;

static void descartarRestoDaLinha(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) { }
}

static void lerAluno(Aluno *aluno)
{
    printf("Digite o RA do aluno: ");
    scanf("%d", &aluno->ra);

    printf("Digite o nome completo do aluno: ");
    scanf(" %49[^\n]", aluno->nome);

    printf("Digite a media do aluno: ");
    scanf("%f", &aluno->media);
}

static void testarArquivo(void)
{
    FILE *arquivo = fopen(ARQUIVO_TEXTO, "a");
    if (arquivo == NULL) {
        perror("Nao foi possivel abrir o arquivo texto");
        return;
    }
    fclose(arquivo);
    printf("Arquivo texto aberto/criado com sucesso.\n");
}

static void cadastrarAlunoTexto(void)
{
    Aluno aluno;
    lerAluno(&aluno);

    FILE *arquivo = fopen(ARQUIVO_TEXTO, "a");
    if (arquivo == NULL) {
        perror("Nao foi possivel abrir o arquivo texto");
        return;
    }
    if (fprintf(arquivo, "Aluno_RA: %d | Aluno_nome: %s | Aluno_media: %.2f\n",
                aluno.ra, aluno.nome, aluno.media) < 0) {
        perror("Erro ao gravar aluno");
    } else {
        printf("Aluno cadastrado com sucesso.\n");
    }
    fclose(arquivo);
}

static void listarAlunosTexto(void)
{
    FILE *arquivo = fopen(ARQUIVO_TEXTO, "r");
    if (arquivo == NULL) {
        perror("Nao foi possivel abrir o arquivo texto");
        return;
    }
    char linha[256];
    int encontrou = 0;
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        fputs(linha, stdout);
        encontrou = 1;
    }
    if (!encontrou) printf("Arquivo sem alunos cadastrados.\n");
    fclose(arquivo);
}

static void cadastrarAlunoBinario(void)
{
    Aluno aluno;
    lerAluno(&aluno);

    /* "ab" acrescenta registros; "wb" apagaria os anteriores. */
    FILE *arquivo = fopen(ARQUIVO_BINARIO, "ab");
    if (arquivo == NULL) {
        perror("Nao foi possivel abrir o arquivo binario");
        return;
    }
    if (fwrite(&aluno, sizeof aluno, 1, arquivo) != 1) {
        perror("Erro ao gravar aluno");
    } else {
        printf("Aluno cadastrado no arquivo binario.\n");
    }
    fclose(arquivo);
}

static void listarAlunosBinario(void)
{
    FILE *arquivo = fopen(ARQUIVO_BINARIO, "rb");
    if (arquivo == NULL) {
        perror("Nao foi possivel abrir o arquivo binario");
        return;
    }
    Aluno aluno;
    int encontrou = 0;
    while (fread(&aluno, sizeof aluno, 1, arquivo) == 1) {
        printf("Aluno_RA: %d | Aluno_nome: %s | Media: %.2f\n",
               aluno.ra, aluno.nome, aluno.media);
        encontrou = 1;
    }
    if (ferror(arquivo)) perror("Erro ao ler o arquivo binario");
    else if (!encontrou) printf("Nenhum aluno cadastrado no arquivo binario.\n");
    fclose(arquivo);
}

static void exibirCaracteres(void)
{
    FILE *arquivo = fopen(ARQUIVO_TEXTO, "r");
    if (arquivo == NULL) {
        perror("Nao foi possivel abrir o arquivo texto");
        return;
    }
    int caractere;
    while ((caractere = fgetc(arquivo)) != EOF) putchar(caractere);
    if (ferror(arquivo)) perror("Erro ao ler o arquivo texto");
    fclose(arquivo);
    printf("\nLeitura concluida.\n");
}

static void excluirArquivos(void)
{
    char confirmacao;
    printf("Confirma excluir os arquivos de alunos? (S/N): ");
    if (scanf(" %c", &confirmacao) != 1) return;
    descartarRestoDaLinha();
    if (confirmacao != 'S' && confirmacao != 's') {
        printf("Exclusao cancelada.\n");
        return;
    }
    if (remove(ARQUIVO_TEXTO) == 0) printf("Arquivo texto excluido.\n");
    else if (errno == ENOENT) printf("Arquivo texto nao existia.\n");
    else perror("Nao foi possivel excluir o arquivo texto");

    if (remove(ARQUIVO_BINARIO) == 0) printf("Arquivo binario excluido.\n");
    else if (errno == ENOENT) printf("Arquivo binario nao existia.\n");
    else perror("Nao foi possivel excluir o arquivo binario");
}

int main(void)
{
    int opcao;
    do {
        printf("\n=====================================\n"
               "       SISTEMA DE ARQUIVOS\n"
               "=====================================\n"
               "1 - Testar abertura do arquivo texto\n"
               "2 - Cadastrar aluno em arquivo texto\n"
               "3 - Listar alunos do arquivo texto\n"
               "4 - Cadastrar aluno em arquivo binario\n"
               "5 - Listar alunos do arquivo binario\n"
               "6 - Exibir arquivo texto caractere por caractere\n"
               "7 - Excluir arquivos de alunos\n"
               "0 - Sair\n\nOpcao: ");
        if (scanf("%d", &opcao) != 1) {
            printf("Opcao invalida. Digite um numero.\n");
            descartarRestoDaLinha();
            continue;
        }
        descartarRestoDaLinha();
        switch (opcao) {
            case 1: testarArquivo(); break;
            case 2: cadastrarAlunoTexto(); break;
            case 3: listarAlunosTexto(); break;
            case 4: cadastrarAlunoBinario(); break;
            case 5: listarAlunosBinario(); break;
            case 6: exibirCaracteres(); break;
            case 7: excluirArquivos(); break;
            case 0: printf("Encerrando o programa.\n"); break;
            default: printf("Opcao invalida.\n");
        }
    } while (opcao != 0);
    return 0;
}
