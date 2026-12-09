#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<locale.h>

//Definição para a formação de uma função que apague a tela anterior para evitar acumulo indesejado de informações na tela
#ifdef _WIN32
	#define CLEAR "cls"
#else
	#define CLEAR "clear"
#endif

typedef struct{
    char nome[80];
    char marca[80];
    int qnt_fardo;
    int fardos;
    float preco;
} produto_estoque;

typedef struct{
    char nome[80];
    char marca[80];
    int qnt;
    float preco;
} produto_caixa;

//Protótipos
void limpa();

void limpa_buffer();

void aloca();

void localiza();

int menu_adm();

void cadastro();

void localizar_estoque();

void listar_estoque();

void excluir_estoque();

void alterar_quantidade();

void alterar_valor();

int menu_cliente();

void lista_compras(int op2);

void adicionar();

void listar();

void remover();

//Corpo do código
int main(){
    produto_estoque estoque = {.qnt_fardo = 0, .fardos = 0, .preco = 0.0};
    produto_caixa caixa = {.qnt = 0, .preco = 0.0};
    int op1,op2;

    do{
        op1 = menu_adm();

        switch(op1){
            case 1:
                cadastro();
            break;
            case 2:
                localizar_estoque();
            break;
            case 3:
                listar_estoque();
            break;
            case 4:
                alterar_quantidade();
            break;
            case 5:
                alterar_valor();
            break;
            case 6:
                excluir_estoque();
            break;
            case 7: //A partir deste ponto, os clientes que utilizarão o programa para listar os produtos que irão comprar
                do{
                    op2 = menu_cliente();

                    if(op2 != 0){
                        lista_compras(op2);
                    }
                }while(op2 != 0);
            break;
            case 0:
                printf("\nEncerrando programa...\n");
            break;
            default:
                printf("\nAlternativa inválida.\n");

                printf("\nPresse ENTER para continuar\n");

                getchar();

        }
        limpa();
    }while(op1 != 0);

    return 0;
}

//função para remover informações desnecessárias na tela, fazendo a divisão de telas pelo escape "presse ENTER"
void limpa(){
	system(CLEAR);
}

//função para limpar o buffer dos scanfs, para o devido funcionamento do escape "presse ENTER"
void limpa_buffer(){
	int aux;

	while ((aux = getchar()) != '\n' && aux != EOF);
}

//Menu do administrador ira cadastrar produtos no estoque e colocar para os clientes listarem o que compraram
int menu_adm(){
    int alt;

    printf("\n\t\t\tMENU DE ESTOQUE\n");
    printf("\n\t1 - CADASTRAR");
    printf("\n\t2 - LOCALIZAR NO ESTOQUE");
    printf("\n\t3 - LISTAR O ESTOQUE");
    printf("\n\t4 - ALTERAR QUANTIDADE DE CERTO PRODUTO");
    printf("\n\t5 - ALTERAR PREÇO DE CERTO PRODUTO");
    printf("\n\t6 - EXCLUIR PRODUTO DO ESTOQUE");
    printf("\n\t7 - MENU DOS CLIENTES");

    scanf("%d",&alt);

    limpa_buffer();
    limpa();

    return alt;
}

int menu_cliente(){
    int alt;

    printf("\n\t\t\tCAIXA");
    printf("\n\t1 - ADICIONAR AO CARRINHO");
    printf("\n\t2 - LISTAR PRODUTOS DO CARRINHO");
    printf("\n\t3 - REMOVER DO CARRINHO");

    scanf("%d",&alt);

    limpa_buffer();
    limpa();

    return alt;
}

void lista_compras(int op2){
    switch(op2){
        case 1:
            adicionar();
        break;
        case 2:
            listar();
        break;
        case 3:
            remover();
        break;
        default:
            printf("\nOpção inválida.\n");

            printf("\nPresse ENTER para continuar\n");

            getchar();
    }
}
