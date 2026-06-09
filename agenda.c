#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void menuInicial();
void IncluirContato();
void ListarContato();
void ConsultarContatoPorNome();
void ExcluirContato();
void removerQuebraLinha(char *texto);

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
    contato Contatos[100];
    int quantidadeContatos;
} Agenda;


int menu;
Agenda agendaContatos;
char nomeContato[100];
char cityContato[100];
char emailContato[100];
char empreContato[100];
char obsContato[200];
char teleContato[20];

void removerQuebraLinha(char *texto) {
    texto[strcspn(texto, "\n")] = '\0';
}

void menuInicial() {
    printf("1 - Incluir contato\n");
    printf("2 - Listar contatos\n");
    printf("3 - Consultar contato pelo nome\n");
    printf("4 - Excluir contato\n");
    printf("5 - Sair\n");
    printf("Digite uma opção: ");
    scanf("%i", &menu);
    getchar();
    
    switch (menu) {
            
        case 1: 
            if (agendaContatos.quantidadeContatos >= 100) {
            printf("Agenda cheia!\n");
            return;
            }   
            IncluirContato();
            break;
        
        case 2:
            ListarContato();
            break;
            
        case 3: 
            ConsultarContatoPorNome();
            break;
    
        case 4:
            ExcluirContato();
            break;
    
        case 5: printf("Até logo!\n");
            break;
    
        default: printf("Opção Invalida!\n");
            break;
        }            
}

void IncluirContato() {
    system("cls");

    printf("Digite o nome do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].nomeContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].nomeContato),
      stdin);
    removerQuebraLinha(agendaContatos.Contatos[agendaContatos.quantidadeContatos].nomeContato);

    printf("Digite o telefone do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].teleContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].teleContato),
      stdin);
    removerQuebraLinha(agendaContatos.Contatos[agendaContatos.quantidadeContatos].teleContato);
    
    printf("Digite o email do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].emailContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].emailContato),
      stdin);
    removerQuebraLinha(agendaContatos.Contatos[agendaContatos.quantidadeContatos].emailContato);
    

    printf("Digite a cidade do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].cityContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].cityContato),
      stdin);
    removerQuebraLinha(agendaContatos.Contatos[agendaContatos.quantidadeContatos].cityContato);
    

    printf("Digite a empresa do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].empreContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].empreContato),
      stdin);
    removerQuebraLinha(agendaContatos.Contatos[agendaContatos.quantidadeContatos].empreContato);
    

    printf("Digite uma observação do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].obsContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].obsContato),
      stdin);
    removerQuebraLinha(agendaContatos.Contatos[agendaContatos.quantidadeContatos].obsContato);
    
    
    agendaContatos.quantidadeContatos++;
    system("cls");
    sleep(2);
    menuInicial();
}

void ListarContato() {
    for (int i = 0; i < agendaContatos.quantidadeContatos; i++) {
        printf("\nContato %d\n", i + 1);
        printf("Nome: %s\n", agendaContatos.Contatos[i].nomeContato);
        printf("Telefone: %s\n", agendaContatos.Contatos[i].teleContato);
        printf("Email: %s\n", agendaContatos.Contatos[i].emailContato);
        printf("Cidade: %s\n", agendaContatos.Contatos[i].cityContato);
        printf("Empresa: %s\n", agendaContatos.Contatos[i].empreContato);
        printf("Observacao: %s\n", agendaContatos.Contatos[i].obsContato);
        printf("---------------------------------------------");
    }

    printf("\nPressione ENTER para continuar...");
    getchar();
}

void ConsultarContatoPorNome() {
    char nomeBusca[100];
    int encontrou = 0;

    system("cls");

    if (agendaContatos.quantidadeContatos == 0) {
        printf("Nenhum contato cadastrado.\n");
        printf("\nPressione ENTER para continuar...");
        getchar();
        return;
    }

    printf("Digite o nome do contato que deseja consultar: \n");
    fgets(nomeBusca, sizeof(nomeBusca), stdin);
    removerQuebraLinha(nomeBusca);

    for (int i = 0; i < agendaContatos.quantidadeContatos; i++) {
        if (strcmp(agendaContatos.Contatos[i].nomeContato, nomeBusca) == 0) {
            printf("\nContato encontrado:\n");
            printf("Nome: %s\n", agendaContatos.Contatos[i].nomeContato);
            printf("Telefone: %s\n", agendaContatos.Contatos[i].teleContato);
            printf("Email: %s\n", agendaContatos.Contatos[i].emailContato);
            printf("Cidade: %s\n", agendaContatos.Contatos[i].cityContato);
            printf("Empresa: %s\n", agendaContatos.Contatos[i].empreContato);
            printf("Observacao: %s\n", agendaContatos.Contatos[i].obsContato);
            encontrou = 1;
            break;
        }
    }

    if (!encontrou) {
        printf("\nContato não encontrado.\n");
    }

    printf("\nPressione ENTER para continuar...");
    getchar();
}

void ExcluirContato() {
    char nomeBusca[100];
    int indiceEncontrado = -1;

    system("cls");

    if (agendaContatos.quantidadeContatos == 0) {
        printf("Nenhum contato cadastrado.\n");
        printf("\nPressione ENTER para continuar...");
        getchar();
        return;
    }

    printf("Digite o nome do contato que deseja excluir: \n");
    fgets(nomeBusca, sizeof(nomeBusca), stdin);
    removerQuebraLinha(nomeBusca);

    for (int i = 0; i < agendaContatos.quantidadeContatos; i++) {
        if (strcmp(agendaContatos.Contatos[i].nomeContato, nomeBusca) == 0) {
            indiceEncontrado = i;
            break;
        }
    }

    if (indiceEncontrado == -1) {
        printf("\nContato não encontrado.\n");
        printf("\nPressione ENTER para continuar...");
        getchar();
        return;
    }

    for (int i = indiceEncontrado; i < agendaContatos.quantidadeContatos - 1; i++) {
        agendaContatos.Contatos[i] = agendaContatos.Contatos[i + 1];
    }

    agendaContatos.quantidadeContatos--;

    printf("\nContato excluído com sucesso.\n");
    printf("\nPressione ENTER para continuar...");
    getchar();
}

int main () {
    agendaContatos.quantidadeContatos = 0;

    do {
        menuInicial();
    } while(menu != 5);

    return 0;
}