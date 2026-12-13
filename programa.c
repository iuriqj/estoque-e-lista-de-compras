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
    int qnt;
    int fardos;
    int cod;
    int num_total;
    float preco;
} produto_estoque;

typedef struct{
    char nome[80];
    char marca[80];
    int qnt;
    int cod;
    float preco;
} produto_caixa;

//Protótipos
void limpa();

void limpa_buffer();

void aloca(produto_estoque **estoque,int cont_estoque);

int localiza(produto_estoque *estoque,int aux,int cont_estoque);

int menu_adm();

void cadastro(produto_estoque **estoque,int *cont_estoque);

void localizar_estoque(produto_estoque *estoque,int cont_estoque);

void listar_estoque(produto_estoque *estoque,int cont_estoque);

void excluir_estoque(produto_estoque **estoque,int *cont_estoque);

void alterar_quantidade(produto_estoque *estoque,int cont_estoque);

void alterar_valor(produto_estoque *estoque,int cont_estoque);

int menu_cliente();

void lista_compras(int op2,produto_caixa **caixa,int *cont_caixa,produto_estoque **estoque,int cont_estoque);

void adicionar(produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque);

void listar(produto_caixa *caixa,int cont_caixa);

void remover(produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque);

//Corpo do código
int main(){
    produto_estoque *estoque = NULL;
    produto_caixa *caixa = NULL;
    int op1,op2,cont_estoque = 0,cont_caixa = 0;

    setlocale(LC_ALL, "Portuguese"); //tradução para os textos aceitarem os acentos da lingua portuguesa

    do{
        op1 = menu_adm();

        switch(op1){
            case 1:
                cadastro(&estoque,&cont_estoque);
            break;
            case 2:
                localizar_estoque(estoque,cont_estoque);
            break;
            case 3:
                listar_estoque(estoque,cont_estoque);
            break;
            case 4:
                alterar_quantidade(estoque,cont_estoque);
            break;
            case 5:
                alterar_valor(estoque,cont_estoque);
            break;
            case 6:
                excluir_estoque(&estoque,&cont_estoque);
            break;
            case 7: //A partir deste ponto, os clientes que utilizarão o programa para listar os produtos que irão comprar
                do{
                    op2 = menu_cliente();

                    if(op2 != 1538){ //"Senha" para apenas o adiministrador ter acesso ao estoque
                        lista_compras(op2,&caixa,&cont_caixa,&estoque,cont_estoque);
                    }
                }while(op2 != 1538);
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

    free(estoque);
    free(caixa);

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

//localiza o por meio do código se o produto está ou não no estoque
int localiza(produto_estoque *estoque,int aux,int cont_estoque){
    int i;

    for(i = 0;i < cont_estoque;i++){
        if(*estoque[i].cod == aux){
            return i;
        }
    }

    return -1;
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

//espande o estoque conforme a necessidade de cadastros
void aloca(produto_estoque **estoque,int cont_estoque){
    produto_estoque *aux;
    *aux = realloc(*estoque, (size_t)cont_estoque * sizeof(produto_estoque));

    if(aux == NULL){
        printf("\n\tErro, tente novamente.\n");
        printf("\nPresse ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    *estoque = aux;
}

//Menu de interação com o usuário
int menu_client e(){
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

//Execução do comendo escolhido pelo cliente
void lista_compras(int op2,produto_caixa **caixa,int *cont_caixa,produto_estoque **estoque,int cont_estoque){
    switch(op2){
        case 1:
            adicionar(caixa,cont_caixa,*estoque,cont_estoque);
        break;
        case 2:
            listar(*caixa,*cont_caixa);
        break;
        case 3:
            remover(caixa,cont_caixa,*estoque,cont_estoque);
        break;
        case 1538:
            printf("\n\tCampo do adiministrador ativado.\n");
            printf("\nPresse ENTER para continuar\n");

            getchar();
        break;
        default:
            printf("\nOpção inválida.\n");

            printf("\nPresse ENTER para continuar\n");

            getchar();
    }
    limpa();
}

//cadastro de produto no estoque da loja
void cadastro(produto_estoque **estoque,int *cont_estoque){
    int ps = -1,aux;

    printf("\n\t\t\tCADASTRO DE PRODUTOS\n");
    printf("\n\tInforme o código do produto: ");

    scanf("%d",&aux);

    limpa_buffer();

    if(*cont_estoque != 0){ //verifica o cadastro no estoque
        ps = -1;
        ps = localiza(*estoque,aux,*cont_estoque);
    }

    if(ps != -1){ //saida caso o produto já tenha sido cadastrado
        printf("\nProduto já cadastrado.\n");
        printf("\nPresse ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    aloca(estoque,*cont_estoque);

    (*estoque)[*cont_estoque].cod = aux;

    printf("\nInforme o nome do produto: ");

    scanf(" %79[^\n]",(*estoque)[*cont_estoque].nome);

    printf("\nInforme a marca do produto: ");

    scanf(" %79[^\n]",(*estoque)[*cont_estoque].marca);

    printf("\nInforme a quantidade de produtos por fardo: ");

    scanf(" %d",&(*estoque)[*cont_estoque].qnt);

    printf("\nInforme a quantidade de fardos: ");

    scanf(" %d",&(*estoque)[*cont_estoque].fardos);

    printf("\nInforme o preço unitário do produto:");

    scanf(" %f",&(*estoque)[*cont_estoque].preco);

    (*estoque)[*cont_estoque].num_total = (*estoque)[*cont_estoque].qnt * (*estoque)[*cont_estoque].fardos;

    (*cont_estoque)++;

    limpa_buffer();
    limpa();
}

//através do código do produto, localiza um produto especifico no estoque
void localizar_estoque(produto_estoque *estoque,int cont_estoque){
    int aux, ps = -1;

    if(cont_estoque == 0){ //Saida caso o estoque esteja vázio
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPresse ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tInforme o código do produto: ");
    scanf("%d",&aux);
    limpa_buffer();

    ps = localiza(estoque,aux,cont_estoque);

    if(ps == -1){ //saida caso o código estela errado ou não pertença a um produto do estoque
        printf("\n\tProduto não localizado no estoque.\n");
        printf("\nPresse ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tPRODUTO:"); //impressão do produto desejado
    printf("\n\t%s da marca %s, sob o código de %d",estoque[ps].nome,estoque[ps].marca,estoque[ps].cod);
    printf("\n\tNúmero de fardos: %d\n\tQuantidade por fardo: %d\n\tUnidades totais no estoque: %d\n\tPreço unitário: %.2f",estoque[ps].fardos,estoque[ps].qnt,estoque[ps].num_total,estoque[ps].preco);
    printf("\nPresse ENTER para continuar\n");

    getchar();
    limpa();
}

//lista todos os produtos em estoque
void listar_estoque(produto_estoque *estoque,int cont_estoque){
    int i;

    if(cont_estoque == 0){
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPresse ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tLISTA DE PRODUTOS CADASTRADOS\n");

    for(i = 0;i < cont_estoque;i++){
        printf("\n\tNOME: %s MARCA: %S CÓDIGO: %i FARDOS: %i QUANTIDADE POR FARDO: %d QUANTIDADE TOTAL EM ESTOQUE: %i PREÇO POR UNIDADE: %.2f",estoque[i].nome,estoque[i].marca,estoque[i].cod,estoque[i].fardos,estoque[i].qnt,estoque[i].num_total,estoque[i].preco);
    }

    printf("\nPresse ENTER para continuar\n");

    getchar();
    limpa();
}
