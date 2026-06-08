#include <stdio.h>

int menu,inicioMenu;

int menuInical () {
    printf("1 - Incluir contato\n ");
    printf("2 - Listar contatos\n ");
    printf("3 - Consultar contato pelo nome\n ");
    printf("4 - Excluir contato\n ");
    printf("5 – Sair\n ");
    printf("Digite uma opção: ");
    scanf("%i", &menu);

    switch (inicioMenu) {
        
        case 1: IncluirContato();
            break;
    
        case 2: ListarContato();
            break;
        
        case 3: ConsultarContato();
            break;

        case 4: ExcluirContato();
            break;

        case 5: printf("Até logo: ");
            break;

        default: printf("Opção Invalidaa: ");
            break;
    }

}







int main ()