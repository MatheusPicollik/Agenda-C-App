#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void menuInicial();
void IncluirContato();
void ListarContato();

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
            printf("3\n");
            break;
    
        case 4:
            printf("4\n");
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

    printf("Digite o telefone do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].teleContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].teleContato),
      stdin);
    
    printf("Digite o email do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].emailContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].emailContato),
      stdin);
    

    printf("Digite a cidade do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].cityContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].cityContato),
      stdin);
    

    printf("Digite a empresa do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].empreContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].empreContato),
      stdin);
    

    printf("Digite uma observação do contato: \n");
    fgets(agendaContatos.Contatos[agendaContatos.quantidadeContatos].obsContato,
      sizeof(agendaContatos.Contatos[agendaContatos.quantidadeContatos].obsContato),
      stdin);
    
    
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

int main () {
    agendaContatos.quantidadeContatos = 0;

    do {
        menuInicial();
    } while(menu != 5);

    return 0;
}