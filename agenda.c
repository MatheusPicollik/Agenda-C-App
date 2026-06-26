#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CONTATOS 100
#define ARQUIVO_CSV "contatos.csv"

typedef struct contato
{
    char nomeContato[100];
    char cityContato[100];
    char emailContato[100];
    char empreContato[100];
    char obsContato[200];
    char teleContato[20];
} contato;

typedef struct Agenda
{
    contato contatos[MAX_CONTATOS];
    int quantidadeContatos;
} Agenda;

Agenda agendaContatos;

void limparTela(void);
void pausarTela(void);
void removerQuebraLinha(char *texto);
void lerTexto(const char *mensagem, char *destino, size_t tamanho);
int lerOpcaoMenu(void);
void exibirCabecalho(const char *titulo);
void exibirContato(const contato *dados, int indice);
int encontrarContatoPorNome(const char *nomeBusca);
void escreverCampoCSV(FILE *arquivo, const char *texto);
void lerCampoCSV(const char **cursor, char *destino, size_t tamanho);
void salvarContatosCSV(void);
void carregarContatosCSV(void);
void incluirContato(void);
void listarContatos(void);
void consultarContatoPorNome(void);
void alterarContato(void);
void excluirContato(void);

void limparTela(void) {
    system("cls");
}

void pausarTela(void) {
    printf("\nPressione ENTER para continuar...");
    getchar();
}

void removerQuebraLinha(char *texto) {
    texto[strcspn(texto, "\n")] = '\0';
}

void lerTexto(const char *mensagem, char *destino, size_t tamanho) {
    printf("%s", mensagem);
    if (fgets(destino, (int)tamanho, stdin) != NULL) {
        removerQuebraLinha(destino);
    } else {
        destino[0] = '\0';
    }
}

int lerOpcaoMenu(void) {
    char linha[20];
    char *fimConversao;
    long opcao;

    printf("Escolha uma opção: ");
    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return -1;
    }

    opcao = strtol(linha, &fimConversao, 10);
    if (fimConversao == linha) {
        return -1;
    }

    while (*fimConversao == ' ' || *fimConversao == '\t') {
        fimConversao++;
    }

    if (*fimConversao != '\n' && *fimConversao != '\0') {
        return -1;
    }

    return (int)opcao;
}

void exibirCabecalho(const char *titulo) {
    limparTela();
    printf("============================================================\n");
    printf("                     AGENDA DE CONTATOS                     \n");
    printf("============================================================\n");
    printf("%s\n", titulo);
    printf("------------------------------------------------------------\n");
}

void exibirContato(const contato *dados, int indice) {
    printf("Contato %d\n", indice + 1);
    printf("Nome      : %s\n", dados->nomeContato);
    printf("Telefone  : %s\n", dados->teleContato);
    printf("Email     : %s\n", dados->emailContato);
    printf("Cidade    : %s\n", dados->cityContato);
    printf("Empresa   : %s\n", dados->empreContato);
    printf("Observacao: %s\n", dados->obsContato);
    printf("------------------------------------------------------------\n");
}

int encontrarContatoPorNome(const char *nomeBusca) {
    int i;

    for (i = 0; i < agendaContatos.quantidadeContatos; i++) {
        if (strcmp(agendaContatos.contatos[i].nomeContato, nomeBusca) == 0) {
            return i;
        }
    }

    return -1;
}

void escreverCampoCSV(FILE *arquivo, const char *texto) {
    const char *cursor;

    fputc('"', arquivo);
    for (cursor = texto; *cursor != '\0'; cursor++) {
        if (*cursor == '"') {
            fputc('"', arquivo);
        }
        fputc(*cursor, arquivo);
    }
    fputc('"', arquivo);
}

void lerCampoCSV(const char **cursor, char *destino, size_t tamanho) {
    size_t indice = 0;
    int entreAspas = 0;
    const char *origem = *cursor;

    if (*origem == '"') {
        entreAspas = 1;
        origem++;
    }

    while (*origem != '\0') {
        if (entreAspas) {
            if (*origem == '"' && *(origem + 1) == '"') {
                if (indice + 1 < tamanho) {
                    destino[indice++] = '"';
                }
                origem += 2;
                continue;
            }

            if (*origem == '"') {
                origem++;
                break;
            }
        } else if (*origem == ',' || *origem == '\n' || *origem == '\r') {
            break;
        }

        if (indice + 1 < tamanho) {
            destino[indice++] = *origem;
        }
        origem++;
    }

    destino[indice] = '\0';

    while (*origem == ' ') {
        origem++;
    }

    if (*origem == ',') {
        origem++;
    }

    while (*origem == '\r' || *origem == '\n') {
        origem++;
    }

    *cursor = origem;
}

void salvarContatosCSV(void) {
    FILE *arquivo = fopen(ARQUIVO_CSV, "w");
    int i;

    if (arquivo == NULL) {
        printf("\nNao foi possivel salvar o arquivo `%s`.\n", ARQUIVO_CSV);
        return;
    }

    fprintf(arquivo, "nome,telefone,email,cidade,empresa,observacao\n");
    for (i = 0; i < agendaContatos.quantidadeContatos; i++) {
        escreverCampoCSV(arquivo, agendaContatos.contatos[i].nomeContato);
        fputc(',', arquivo);
        escreverCampoCSV(arquivo, agendaContatos.contatos[i].teleContato);
        fputc(',', arquivo);
        escreverCampoCSV(arquivo, agendaContatos.contatos[i].emailContato);
        fputc(',', arquivo);
        escreverCampoCSV(arquivo, agendaContatos.contatos[i].cityContato);
        fputc(',', arquivo);
        escreverCampoCSV(arquivo, agendaContatos.contatos[i].empreContato);
        fputc(',', arquivo);
        escreverCampoCSV(arquivo, agendaContatos.contatos[i].obsContato);
        fputc('\n', arquivo);
    }

    fclose(arquivo);
}

void carregarContatosCSV(void) {
    FILE *arquivo = fopen(ARQUIVO_CSV, "r");
    char linha[1024];

    agendaContatos.quantidadeContatos = 0;

    if (arquivo == NULL) {
        return;
    }

    if (fgets(linha, sizeof(linha), arquivo) == NULL) {
        fclose(arquivo);
        return;
    }

    while (fgets(linha, sizeof(linha), arquivo) != NULL &&
           agendaContatos.quantidadeContatos < MAX_CONTATOS) {
        const char *cursor = linha;
        contato *dados = &agendaContatos.contatos[agendaContatos.quantidadeContatos];

        lerCampoCSV(&cursor, dados->nomeContato, sizeof(dados->nomeContato));
        lerCampoCSV(&cursor, dados->teleContato, sizeof(dados->teleContato));
        lerCampoCSV(&cursor, dados->emailContato, sizeof(dados->emailContato));
        lerCampoCSV(&cursor, dados->cityContato, sizeof(dados->cityContato));
        lerCampoCSV(&cursor, dados->empreContato, sizeof(dados->empreContato));
        lerCampoCSV(&cursor, dados->obsContato, sizeof(dados->obsContato));

        if (strlen(dados->nomeContato) > 0) {
            agendaContatos.quantidadeContatos++;
        }
    }

    fclose(arquivo);
}

void incluirContato(void) {
    contato *novoContato;

    exibirCabecalho("NOVO CONTATO");

    if (agendaContatos.quantidadeContatos >= MAX_CONTATOS) {
        printf("Agenda cheia. Exclua ou edite contatos antes de incluir novos.\n");
        pausarTela();
        return;
    }

    novoContato = &agendaContatos.contatos[agendaContatos.quantidadeContatos];

    lerTexto("Nome: ", novoContato->nomeContato, sizeof(novoContato->nomeContato));
    lerTexto("Telefone: ", novoContato->teleContato, sizeof(novoContato->teleContato));
    lerTexto("Email: ", novoContato->emailContato, sizeof(novoContato->emailContato));
    lerTexto("Cidade: ", novoContato->cityContato, sizeof(novoContato->cityContato));
    lerTexto("Empresa: ", novoContato->empreContato, sizeof(novoContato->empreContato));
    lerTexto("Observacao: ", novoContato->obsContato, sizeof(novoContato->obsContato));

    if (strlen(novoContato->nomeContato) == 0) {
        printf("\nO nome do contato e obrigatorio.\n");
        pausarTela();
        return;
    }

    agendaContatos.quantidadeContatos++;
    salvarContatosCSV();

    printf("\nContato cadastrado com sucesso.\n");
    pausarTela();
}

void listarContatos(void) {
    int i;

    exibirCabecalho("LISTA DE CONTATOS");

    if (agendaContatos.quantidadeContatos == 0) {
        printf("Nenhum contato cadastrado.\n");
        pausarTela();
        return;
    }

    printf("Total de contatos: %d\n", agendaContatos.quantidadeContatos);
    printf("------------------------------------------------------------\n");
    for (i = 0; i < agendaContatos.quantidadeContatos; i++) {
        exibirContato(&agendaContatos.contatos[i], i);
    }

    pausarTela();
}

void consultarContatoPorNome(void) {
    char nomeBusca[100];
    int indiceEncontrado;

    exibirCabecalho("CONSULTA POR NOME");

    if (agendaContatos.quantidadeContatos == 0) {
        printf("Nenhum contato cadastrado.\n");
        pausarTela();
        return;
    }

    lerTexto("Digite o nome do contato: ", nomeBusca, sizeof(nomeBusca));
    indiceEncontrado = encontrarContatoPorNome(nomeBusca);

    if (indiceEncontrado == -1) {
        printf("\nContato nao encontrado.\n");
        pausarTela();
        return;
    }

    printf("\nContato encontrado:\n");
    printf("------------------------------------------------------------\n");
    exibirContato(&agendaContatos.contatos[indiceEncontrado], indiceEncontrado);
    pausarTela();
}

void alterarContato(void) {
    char nomeBusca[100];
    char entrada[200];
    int indiceEncontrado;
    contato *dados;

    exibirCabecalho("ALTERACAO DE CONTATO");

    if (agendaContatos.quantidadeContatos == 0) {
        printf("Nenhum contato cadastrado.\n");
        pausarTela();
        return;
    }

    lerTexto("Digite o nome do contato que deseja alterar: ", nomeBusca, sizeof(nomeBusca));
    indiceEncontrado = encontrarContatoPorNome(nomeBusca);

    if (indiceEncontrado == -1) {
        printf("\nContato nao encontrado.\n");
        pausarTela();
        return;
    }

    dados = &agendaContatos.contatos[indiceEncontrado];
    printf("\nContato atual:\n");
    printf("------------------------------------------------------------\n");
    exibirContato(dados, indiceEncontrado);
    printf("Deixe em branco e pressione ENTER para manter o valor atual.\n\n");

    lerTexto("Novo nome: ", entrada, sizeof(entrada));
    if (strlen(entrada) > 0) {
        strncpy(dados->nomeContato, entrada, sizeof(dados->nomeContato) - 1);
        dados->nomeContato[sizeof(dados->nomeContato) - 1] = '\0';
    }

    lerTexto("Novo telefone: ", entrada, sizeof(entrada));
    if (strlen(entrada) > 0) {
        strncpy(dados->teleContato, entrada, sizeof(dados->teleContato) - 1);
        dados->teleContato[sizeof(dados->teleContato) - 1] = '\0';
    }

    lerTexto("Novo email: ", entrada, sizeof(entrada));
    if (strlen(entrada) > 0) {
        strncpy(dados->emailContato, entrada, sizeof(dados->emailContato) - 1);
        dados->emailContato[sizeof(dados->emailContato) - 1] = '\0';
    }

    lerTexto("Nova cidade: ", entrada, sizeof(entrada));
    if (strlen(entrada) > 0) {
        strncpy(dados->cityContato, entrada, sizeof(dados->cityContato) - 1);
        dados->cityContato[sizeof(dados->cityContato) - 1] = '\0';
    }

    lerTexto("Nova empresa: ", entrada, sizeof(entrada));
    if (strlen(entrada) > 0) {
        strncpy(dados->empreContato, entrada, sizeof(dados->empreContato) - 1);
        dados->empreContato[sizeof(dados->empreContato) - 1] = '\0';
    }

    lerTexto("Nova observacao: ", entrada, sizeof(entrada));
    if (strlen(entrada) > 0) {
        strncpy(dados->obsContato, entrada, sizeof(dados->obsContato) - 1);
        dados->obsContato[sizeof(dados->obsContato) - 1] = '\0';
    }

    salvarContatosCSV();

    printf("\nContato alterado com sucesso.\n");
    pausarTela();
}

void excluirContato(void) {
    char nomeBusca[100];
    int indiceEncontrado;
    int i;

    exibirCabecalho("EXCLUSAO DE CONTATO");

    if (agendaContatos.quantidadeContatos == 0) {
        printf("Nenhum contato cadastrado.\n");
        pausarTela();
        return;
    }

    lerTexto("Digite o nome do contato que deseja excluir: ", nomeBusca, sizeof(nomeBusca));
    indiceEncontrado = encontrarContatoPorNome(nomeBusca);

    if (indiceEncontrado == -1) {
        printf("\nContato nao encontrado.\n");
        pausarTela();
        return;
    }

    for (i = indiceEncontrado; i < agendaContatos.quantidadeContatos - 1; i++) {
        agendaContatos.contatos[i] = agendaContatos.contatos[i + 1];
    }

    agendaContatos.quantidadeContatos--;
    salvarContatosCSV();

    printf("\nContato excluido com sucesso.\n");
    pausarTela();
}

int main(void) {
    int opcao;

    carregarContatosCSV();

    do {
        exibirCabecalho("MENU PRINCIPAL");
        printf("1 - Incluir contato\n");
        printf("2 - Listar contatos\n");
        printf("3 - Consultar contato por nome\n");
        printf("4 - Alterar contato\n");
        printf("5 - Excluir contato\n");
        printf("6 - Sair\n");
        printf("------------------------------------------------------------\n");

        opcao = lerOpcaoMenu();

        switch (opcao) {
            case 1:
                incluirContato();
                break;
            case 2:
                listarContatos();
                break;
            case 3:
                consultarContatoPorNome();
                break;
            case 4:
                alterarContato();
                break;
            case 5:
                excluirContato();
                break;
            case 6:
                exibirCabecalho("ENCERRANDO");
                printf("Agenda salva em `%s`.\n", ARQUIVO_CSV);
                printf("Ate logo!\n");
                break;
            default:
                printf("\nOpcao invalida.\n");
                pausarTela();
                break;
        }
    } while (opcao != 6);

    return 0;
}
