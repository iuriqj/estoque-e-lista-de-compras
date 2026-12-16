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

int aloca_estoque(produto_estoque **estoque,int cont_estoque);

int localiza(produto_estoque *estoque,int aux,int cont_estoque);

int menu_adm();

void cadastro(produto_estoque **estoque,int *cont_estoque);

void localizar_estoque(produto_estoque *estoque,int cont_estoque);

void listar_estoque(produto_estoque *estoque,int cont_estoque);

void excluir_estoque(produto_estoque **estoque,int *cont_estoque);

int menu_qnt();

void alterar_quantidade(produto_estoque *estoque,int cont_estoque);

void alterar_valor(produto_estoque *estoque,int cont_estoque);

int menu_cliente();

int aloca_caixa(produto_caixa **caixa,int cont_caixa);

void lista_compras(int op2,produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque);

void adicionar(produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque);

void listar(produto_caixa *caixa,int cont_caixa);

void altera_qnt_caixa(produto_caixa *caixa,int cont_caixa,produto_estoque *estoque,int cont_estoque);

void remover(produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque);

void nota_fiscal(produto_caixa **caixa,int *cont_caixa);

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
                        lista_compras(op2,&caixa,&cont_caixa,estoque,cont_estoque);
                    }
                }while(op2 != 1538);
            break;
            case 0:
                printf("\nEncerrando programa...\n");
                printf("\nPressione ENTER para continuar\n");

                getchar();
            break;
            default:
                printf("\n\tAlternativa inválida.\n");
                printf("\nPressione ENTER para continuar\n");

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
        if(estoque[i].cod == aux){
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
    printf("\n\t0 - SAIR");
    printf("\n\tAlternativa: ");

    scanf("%d",&alt);

    limpa_buffer();
    limpa();

    return alt;
}

//espande o estoque conforme a necessidade de cadastros
//Retorna 0 se falhar e 1 para validação no cadastro
int aloca_estoque(produto_estoque **estoque,int cont_estoque){
    produto_estoque *aux = realloc(*estoque, (size_t)(cont_estoque + 1) * sizeof(produto_estoque));

    if(aux == NULL){
        printf("\n\tErro, tente novamente.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return 0;
    }

    *estoque = aux;

    return 1;
}

//espande o caixa conforme a quantidade de produtos adicionados no caixa
//Retorna 0 se falhar e 1 para validação na adicionar
int aloca_caixa(produto_caixa **caixa,int cont_caixa){
    produto_caixa *aux = realloc(*caixa, (size_t)(cont_caixa + 1) * sizeof(produto_caixa));

    if(aux == NULL){
        printf("\n\tErro, tente novamente.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return 0;
    }

    *caixa = aux;

    return 1;
}


//Menu de interação com o usuário
int menu_cliente(){
    int alt;

    printf("\n\t\t\tCAIXA");
    printf("\n\t1 - ADICIONAR AO CARRINHO");
    printf("\n\t2 - LISTAR PRODUTOS DO CARRINHO");
    printf("\n\t3 - REMOVER DO CARRINHO");
    printf("\n\t4 - ALTERAR QUANTIDADE");
    printf("\n\t5 - FINALIZAR COMPRA");
    printf("\n\n\tAlternativa: ");

    scanf("%d",&alt);

    limpa_buffer();
    limpa();

    return alt;
}

//Execução do comando escolhido pelo cliente no menu do cliente
void lista_compras(int op2,produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque){
    switch(op2){
        case 1:
            adicionar(caixa,cont_caixa,estoque,cont_estoque);
        break;
        case 2:
            listar(*caixa,*cont_caixa);
        break;
        case 3:
            remover(caixa,cont_caixa,estoque,cont_estoque);
        break;
        case 4:
            altera_qnt_caixa(*caixa,*cont_caixa,estoque,cont_estoque);
        break;
        case 5:
            nota_fiscal(caixa,cont_caixa);
        break;
        case 1538:
            printf("\n\tCampo do administrador ativado.\n");
            printf("\nPressione ENTER para continuar\n");

            getchar();
        break;
        default:
            printf("\nOpção inválida.\n");
            printf("\nPressione ENTER para continuar\n");

            getchar();
    }
    limpa();
}

//cadastro de produto no estoque da loja
void cadastro(produto_estoque **estoque,int *cont_estoque){
    int ps = -1, aux;

    printf("\n\t\t\tCADASTRO DE PRODUTOS\n");
    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    if(*cont_estoque != 0){ //verifica o cadastro no estoque
        ps = -1;
        ps = localiza(*estoque,aux,*cont_estoque);
    }

    if(ps != -1){ //saida caso o produto já tenha sido cadastrado
        printf("\n\tProduto já cadastrado.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    if (!aloca_estoque(estoque, *cont_estoque)) {
        printf("\n\tERRO, TENTE NOVAMENTE.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    (*estoque)[*cont_estoque].cod = aux;

    printf("\n\tInforme o nome do produto: ");

    scanf(" %79[^\n]",(*estoque)[*cont_estoque].nome);

    printf("\n\tInforme a marca do produto: ");

    scanf(" %79[^\n]",(*estoque)[*cont_estoque].marca);

    limpa_buffer();

    do{
        limpa();

        printf("\n\tInforme a quantidade por fardo: ");

        if(scanf("%i", &(*estoque)[*cont_estoque].qnt) != 1){ //garante que valores não numericos sejam ignorados para evitar lixo de memória
            (*estoque)[*cont_estoque].qnt = 0;
            limpa_buffer();

            printf("\n\tA quantidade deve ser numérica e acima de zero.\n");
            printf("\nPressione ENTER para continuar");

            getchar();
        }

        limpa_buffer();
    }while((*estoque)[*cont_estoque].qnt <= 0);

    do{
        limpa();

        printf("\n\tInforme a quantidade de fardos: ");

        if(scanf("%i", &(*estoque)[*cont_estoque].fardos) != 1){ //garante que valores não numericos sejam ignorados para evitar lixo de memória
            (*estoque)[*cont_estoque].fardos = 0;
            limpa_buffer();

            printf("\n\tA quantidade deve ser numérica e acima de zero.\n");
            printf("\nPressione ENTER para continuar");

            getchar();
        }

        limpa_buffer();
    }while((*estoque)[*cont_estoque].fardos <= 0);


    do{
        limpa();

        printf("\n\tInforme o preço da unidade: ");

        if(scanf("%f", &(*estoque)[*cont_estoque].preco) != 1){ //garante que valores não numericos sejam ignorados para evitar lixo de memória
            (*estoque)[*cont_estoque].preco = 0.0;
            limpa_buffer();

            printf("\n\tO preço deve ser numérico e acima de zero.\n");
            printf("\nPressione ENTER para continuar");

            getchar();
        }

        limpa_buffer();
    }while((*estoque)[*cont_estoque].preco <= 0.0);

    (*estoque)[*cont_estoque].num_total = (*estoque)[*cont_estoque].qnt * (*estoque)[*cont_estoque].fardos;

    (*cont_estoque)++;

    limpa();
}

//através do código do produto, localiza um produto especifico no estoque
void localizar_estoque(produto_estoque *estoque,int cont_estoque){
    int aux, ps = -1;

    if(cont_estoque == 0){ //Saida caso o estoque esteja vázio
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo inválido.\n");
        printf("\nPressionione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    ps = localiza(estoque,aux,cont_estoque);

    if(ps == -1){ //saida caso o código esteja errado ou não pertença a um produto do estoque
        printf("\n\tProduto não localizado no estoque.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tPRODUTO:"); //impressão do produto desejado
    printf("\n\t%s da marca %s, sob o código de %d",estoque[ps].nome,estoque[ps].marca,estoque[ps].cod);
    printf("\n\tNúmero de fardos: %d\n\tQuantidade por fardo: %d\n\tUnidades totais no estoque: %d\n\tPreço unitário: R$ %.2f",estoque[ps].fardos,estoque[ps].qnt,estoque[ps].num_total,estoque[ps].preco);
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

//lista todos os produtos em estoque
void listar_estoque(produto_estoque *estoque,int cont_estoque){
    int i;

    if(cont_estoque == 0){
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tLISTA DE PRODUTOS CADASTRADOS\n");

    for(i = 0;i < cont_estoque;i++){
        printf("\n\tNOME: %s; MARCA: %s; CÓDIGO: %i; FARDOS: %i; QUANTIDADE POR FARDO: %d; QUANTIDADE TOTAL EM ESTOQUE: %i; PREÇO POR UNIDADE: R$ %.2f",estoque[i].nome,estoque[i].marca,estoque[i].cod,estoque[i].fardos,estoque[i].qnt,estoque[i].num_total,estoque[i].preco);
    }

    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

//menu para escolher qual quantidade vai ser alterada
int menu_qnt(){
    int alt;

    printf("\n\tINFORME QUAL QUANTIDADE DESEJA ALTERAR\n");
    printf("\n\t1 - NÚMEROS DE FARDOS");
    printf("\n\t2 - NÚMERO DE PRODUTOS POR FARDO");
    printf("\n\n\tAlternativa: ");

    if(scanf("%d",&alt) != 1){
        alt = -1;
    }

    limpa_buffer();
    limpa();

    return alt;
}

//altera as quantidades por fardos ou de fardos caso necessário
void alterar_quantidade(produto_estoque *estoque,int cont_estoque){
    int aux, op, ps =1;

    if(cont_estoque == 0){ //Saida caso o estoque esteja vázio
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    ps = localiza(estoque,aux,cont_estoque);

    if(ps == -1){ //saida caso o código esteja errado ou não pertença a um produto do estoque
        printf("\n\tProduto não localizado no estoque.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    op = menu_qnt();

    switch(op){
        case 1:
            do{
                limpa();
                printf("\n\tInforme a nova quantidade de fardos: ");
                if(scanf("%i", &estoque[ps].fardos) != 1){ //garante que valores não numericos sejam ignorados para evitar lixo de memória
                    estoque[ps].fardos = 0;
                    limpa_buffer();

                    printf("\n\tA quantidade deve ser numérica e acima de zero.\n");
                    printf("\nPressione ENTER para continuar");

                    getchar();
                }

                limpa_buffer();
            }while (estoque[ps].fardos <= 0);

            estoque[ps].num_total = estoque[ps].qnt * estoque[ps].fardos;
        break;
        case 2:
            do{
                limpa();
                printf("\n\tInforme a nova quantidade por fardo: ");
                if(scanf("%i", &estoque[ps].qnt) != 1){
                    estoque[ps].qnt = 0;
                    limpa_buffer();

                    printf("\n\tA quantidade deve ser numérica e acima de zero.\n");
                    printf("\nPressione ENTER para continuar");

                    getchar();
                }

                limpa_buffer();
            }while (estoque[ps].qnt <= 0);

            estoque[ps].num_total = estoque[ps].qnt * estoque[ps].fardos;
        break;
        default:
            printf("\n\tAlternativa inválida.\n");

            printf("\nPressione ENTER para continuar\n");

            getchar();

            return;
    }

    printf("\n\tQuantidade alterada.\n");
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

//altera o preço de um produto no estoque
void alterar_valor(produto_estoque *estoque,int cont_estoque){
    int aux, ps = -1;

    if(cont_estoque == 0){ //Saida caso o estoque esteja vázio
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    ps = localiza(estoque,aux,cont_estoque);

    if(ps == -1){ //saida caso o código esteja errado ou não pertença a um produto do estoque
        printf("\n\tProduto não localizado no estoque.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    do {
        limpa();
        printf("\n\tInforme o novo preço do produto: "); //modifica o preço do produto
        if (scanf("%f", &estoque[ps].preco) != 1) {
            estoque[ps].preco = 0.0;
            limpa_buffer();

            printf("\n\tO preçp de venda deve ser numérico e acima de zero.\n");
            printf("\nPressione ENTER para continuar");

            getchar();
        }

        limpa_buffer();
    } while (estoque[ps].preco <= 0.0);

    printf("\n\tPreço alterado.\n");
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

//exclui um produto do estoque
void excluir_estoque(produto_estoque **estoque,int *cont_estoque){
    int aux, ps = -1, i;

    if(*cont_estoque == 0){ //Saida caso o estoque esteja vázio
        printf("\n\tSem produtos cadastrados no sistema.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    ps = localiza(*estoque,aux,*cont_estoque);

    if(ps == -1){ //saida caso o código esteja errado ou não pertença a um produto do estoque
        printf("\n\tProduto não localizado no estoque.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    for(i = ps;i < *cont_estoque - 1;i++){
        (*estoque)[i] = (*estoque)[i+1]; //excluindo o produto desejado de forma organizada sem afetar os demais produtos
    }

    (*cont_estoque)--;

    if(*cont_estoque == 0){ //libera a memória alocada
        free(*estoque);
        *estoque = NULL;
    }else{
        produto_estoque *aux2 = realloc(*estoque, (*cont_estoque) * sizeof(produto_estoque));
        if(aux2 != NULL){
            *estoque = aux2;
        }
    }

    printf("\n\tProduto removido do estoque.\n");
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
 }

//adiciona um produto a ser comprado no caixa
void adicionar(produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque){
    int aux, ps = -1, i;

    if(cont_estoque == 0){
        printf("\n\tEstoque vazio, sem produtos para por no caixa.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\t\t\tCAIXA\n");
    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo de produto inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

     //verifica o cadastro no estoque
     ps = localiza(estoque,aux,cont_estoque);

    if(ps == -1){ //saida caso o produto não tenha sido cadastrado/encontrado
        printf("\n\tProduto não encontrado no estoque.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    for(i = 0;i < (*cont_caixa);i++){ //evita a alocação desnecessária do mesmo produto
        if(aux == (*caixa)[i].cod){
            printf("\n\tProduto já adicionado ao caixa.\n");
            printf("\nPressione ENTER para continuar\n");

            getchar();
            limpa();

            return;
        }
    }

    // Impede entrar no loop e realizar a alocação se o estoque já estiver zerado
    if(estoque[ps].num_total <= 0){
        printf("\n\tProduto esgotado no estoque.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    if (!aloca_caixa(caixa, *cont_caixa)) {
        printf("\n\tERRO, TENTE NOVAMENTE.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    //as atribuições das caracteristicas do produto
    (*caixa)[*cont_caixa].cod = aux;
    strcpy((*caixa)[*cont_caixa].nome,estoque[ps].nome);
    strcpy((*caixa)[*cont_caixa].marca,estoque[ps].marca);
    (*caixa)[*cont_caixa].preco = estoque[ps].preco;

    do{
        limpa();

        printf("\n\tInforme quantas unidades irá levar: ");

        if(scanf("%i", &(*caixa)[*cont_caixa].qnt) != 1){
            (*caixa)[*cont_caixa].qnt = 0;
            limpa_buffer();

            printf("\n\tA quantidade deve ser numérica e acima de zero.\n");
            printf("\nPressione ENTER para continuar");

            getchar();
        }

        limpa_buffer();

        if(estoque[ps].num_total - (*caixa)[*cont_caixa].qnt < 0){ //evita de aceitar uma quantidade acima do que se tem em estoque do produto
            (*caixa)[*cont_caixa].qnt = 0;
            printf("\n\tQuantidade acima do estoque, limite de compra: %i",estoque[ps].num_total);
            printf("\nPressione ENTER para continuar\n");

            getchar();
        }
    }while ((*caixa)[*cont_caixa].qnt <= 0);

    //atualiza o estoque com a quantidade total de produtos e fardos em estoque
    estoque[ps].num_total -= (*caixa)[*cont_caixa].qnt;
    estoque[ps].fardos = estoque[ps].num_total / estoque [ps].qnt;

    (*cont_caixa)++;

    printf("\n\tProduto adicionado a compra!\n");
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

// Lista todos os produtos que estão no caixa
void listar(produto_caixa *caixa, int cont_caixa) {
    int i;
    float total_compra = 0.0, subtotal;

    if (cont_caixa == 0) {
        printf("\n\tSem produtos adicionados ao caixa.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\tLISTA DE PRODUTOS NO CAIXA\n");

    for(i = 0; i < cont_caixa;i++){
        subtotal = caixa[i].qnt * caixa[i].preco;
        total_compra += subtotal;

        printf("\n\tCÓDIGO: %i | NOME: %s | MARCA: %s | QTD: %i | UNIT: R$ %.2f | SUBTOTAL: R$ %.2f",caixa[i].cod, caixa[i].nome, caixa[i].marca, caixa[i].qnt, caixa[i].preco, subtotal);
    }

    printf("\n\n\tTOTAL PARCIAL: R$ %.2f", total_compra);
    printf("\n\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

//altera a quantidade de produtos a serem vendidos no caixa e recalcula o estoque
void altera_qnt_caixa(produto_caixa *caixa,int cont_caixa,produto_estoque *estoque,int cont_estoque){
    int aux, ps,  ps2, i;

    if(cont_caixa == 0){ //saida de caixa vazio
        printf("\n\tCaixa vazio, sem produtos para alterar quantidade.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\t\t\tALTERAR QUANTIDADE\n");
    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo de produto inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    //verifica o cadastro no caixa
    ps2 = -1;

    for(i = 0;i < cont_caixa;i++){
        if(aux == caixa[i].cod){
            ps2 = i;
            i = cont_caixa;
        }
    }

    if(ps2 == -1){ //saida caso o produto não tenha sido encontrado no caixa
        printf("\n\tProduto não encontrado no estoque/caixa.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    ps = localiza(estoque,aux,cont_estoque);

    //imprime o produto ao cliente
    printf("\n\tCÓDIGO: %i | NOME: %s | MARCA: %s | QTD: %i | UNIT: R$ %.2f",caixa[ps2].cod, caixa[ps2].nome, caixa[ps2].marca, caixa[ps2].qnt, caixa[ps2].preco);

    estoque[ps].num_total += caixa[ps2].qnt;

    printf("\n\tQuantidade disponível em estoque: %i",estoque[ps].num_total);
    printf("\nPressione ENTER para continuar\n");

    getchar();

    do{
        limpa();

        printf("\n\tInforme a nova quantidade: ");

        if(scanf("%i", &caixa[ps2].qnt) != 1){
            caixa[ps2].qnt = 0;
            limpa_buffer();

            printf("\n\tA quantidade deve ser numérica e acima de zero.\n");
            printf("\nPressione ENTER para continuar");

            getchar();
        }

        limpa_buffer();

        if(estoque[ps].num_total - caixa[ps2].qnt < 0){ //evita de aceitar uma quantidade acima do que se tem em estoque do produto
            caixa[ps2].qnt = 0;
            printf("\n\tQuantidade acima do estoque, limite de compra: %i",estoque[ps].num_total);
            printf("\nPressione ENTER para continuar\n");

            getchar();
        }
    }while (caixa[ps2].qnt <= 0);

    limpa();

    //atualiza o estoque com a quantidade total de produtos e fardos em estoque
    estoque[ps].num_total -= caixa[ps2].qnt;
    estoque[ps].fardos = estoque[ps].num_total / estoque [ps].qnt;

    printf("\n\tQuantidade alterada para a compra!\n");
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}

//remove um produto do caixa
void remover(produto_caixa **caixa,int *cont_caixa,produto_estoque *estoque,int cont_estoque){
    int aux, i, ps, ps2;

    if((*cont_caixa) == 0){ //saida de caixa vazio
        printf("\n\tCaixa vazio, sem produtos para remover.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    printf("\n\t\t\tALTERAR QUANTIDADE\n");
    printf("\n\tInforme o código do produto: ");

    if(scanf("%d", &aux) != 1){
        limpa_buffer();

        printf("\n\tCódigo de produto inválido.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    limpa_buffer();

    //verifica o cadastro no caixa
    ps2 = -1;

    for(i = 0;i < (*cont_caixa);i++){
        if(aux == (*caixa)[i].cod){
            ps2 = i;
            i = (*cont_caixa);
        }
    }

    if(ps2 == -1){ //saida caso o produto não tenha sido encontrado no caixa
        printf("\nProduto não encontrado no estoque/caixa.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }

    ps = localiza(estoque,aux,cont_estoque);

    //imprime o produto ao cliente
    printf("\n\tCÓDIGO: %i | NOME: %s | MARCA: %s | QTD: %i | UNIT: R$ %.2f",(*caixa)[ps2].cod, (*caixa)[ps2].nome, (*caixa)[ps2].marca, (*caixa)[ps2].qnt, (*caixa)[ps2].preco);
    printf("\nPressione ENTER para continuar\n");

    getchar();

    //atualiza o estoque
    estoque[ps].num_total += (*caixa)[ps2].qnt;
    estoque[ps].fardos = estoque[ps].num_total / estoque [ps].qnt;

    for(i = ps2;i < *cont_caixa - 1;i++){
        (*caixa)[i] = (*caixa)[i+1]; //removendo o produto desejado de forma organizada sem afetar os demais produtos
    }

    (*cont_caixa)--;

    if(*cont_caixa == 0){ //libera a memória alocada
        free(*caixa);
        *caixa = NULL;
    }else{
        produto_caixa *aux2 = realloc(*caixa, (*cont_caixa) * sizeof(produto_caixa));
        if(aux2 != NULL){
            *caixa = aux2;
        }
    }

    printf("\n\tProduto removido do caixa.\n");
    printf("\nPressione ENTER para continuar\n");

    getchar();
    limpa();

}

//mostra o valor final da venda e libera o caixa para o próximo cliente
void nota_fiscal(produto_caixa **caixa,int *cont_caixa){
    int i;
    float total = 0.0, subtotal;

    if((*cont_caixa) == 0){ //saida de caixa vazio
        printf("\n\tCaixa vazio, sem produtos para pagar.\n");
        printf("\nPressione ENTER para continuar\n");

        getchar();
        limpa();

        return;
    }
    printf("\n\tNOTA FISCAL\n");

    for(i = 0; i < (*cont_caixa);i++){
        subtotal = (*caixa)[i].qnt * (*caixa)[i].preco;
        total += subtotal;

        printf("\n\tCÓDIGO: %i | NOME: %s | MARCA: %s | QTD: %i | UNIT: R$ %.2f | SUBTOTAL: R$ %.2f",(*caixa)[i].cod, (*caixa)[i].nome, (*caixa)[i].marca, (*caixa)[i].qnt, (*caixa)[i].preco, subtotal);
    }

    printf("\n\n\tTOTAL A PAGAR: R$ %.2f", total);
    printf("\n\nPressione ENTER para continuar\n");

    getchar();
    limpa();

    free(*caixa);
    *caixa = NULL;
    (*cont_caixa) = 0;

    printf("\n\tCompra finalizada! Volte sempre!!\n");
    printf("\n\nPressione ENTER para continuar\n");

    getchar();
    limpa();
}
