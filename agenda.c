#include <stdio.h>

int menu, inicioMenu;

void menuInicial() {
    do {
        printf("1 - Incluir contato\n");
        printf("2 - Listar contatos\n");
        printf("3 - Consultar contato pelo nome\n");
        printf("4 - Excluir contato\n");
        printf("5 – Sair\n");
        printf("Digite uma opção: ");
        scanf("%i", menu);
    
        switch (menu) {
            
            case 1:
                printf("1\n");
                break;
        
            case 2:
                printf("2\n");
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
    } while (menu != 5);
}

int main () {
    menuInicial();
    return 0;
}
