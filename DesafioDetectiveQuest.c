/* Bibliotecas */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* Constantes */
#define MAX_VALOR 50


/* Estruturas */
typedef struct Comodo {     // Estrutura de Árvore Binária para os cômodos da mansão
    char valor[MAX_VALOR];
    char pista[MAX_VALOR];
    struct Comodo *esquerda;
    struct Comodo *direita;
} Comodo;

typedef struct Pista {      // Estrutura de Árvore Binária BST para as pistas coletadas
    char valor[MAX_VALOR];
    struct Pista *esquerda;
    struct Pista *direita;
} Pista;

/* Protótipos das Funções */
Comodo* InserirComodo(char *valor);
Pista* CriarArvoreBST(char *valor);
Pista* InserirPistaBST(Pista *pista, char *valor);
void CriarMansao(Comodo *mansao);
Pista* ExplorarMansao(Comodo *mansao, Pista *pista, int altura);
void LiberarMemoriaMansao(Comodo* raiz);
void LiberarMemoriaPista(Pista *pista);
void VisualizarEmOrdem(Pista *pista);
void limparBufferEntrada();
int AlturaArvore(Comodo *mansao);


/* Função Principal */
int main(){
    // Declaração das Variáveis
    int opcao, altura;
    Comodo *mansao = (Comodo*)malloc(sizeof(Comodo));
    Pista *pista = NULL;
   
    // Chamada do Menu Principal
    do{
        printf("======================================\n");
        printf("            DETECTIVE QUEST           \n");
        printf("======================================\n");
        
        printf("1. Criar Mapa da Mansao\n");
        printf("2. Explorar Mansao\n");
        printf("3. Apresentar as Pistas Coletadas\n");
        printf("4. Limpar Memorias\n");
        printf("0. Sair\n");
        printf("--------------------------------------\n");
        
        printf("Escolha uma Opcao: ");
        scanf("%d", &opcao);
        limparBufferEntrada();
        
        switch (opcao){
            case 1:
                // Criando o mapa da mansão     
                CriarMansao(mansao);
                altura = AlturaArvore(mansao);
                printf("Mapa criado com sucesso - Arvore Binaria com Altura de %d Niveis!\n\n", altura);
                break;
            
            case 2:
                // Explorando a Mansão 
                pista = ExplorarMansao(mansao, pista, altura);
                break;

            case 3:
                if(pista != NULL){
                    // Apresentando as Pistas Coletadas
                    printf("Pistas Coletadas: ");
                    VisualizarEmOrdem(pista);
                    printf("\n\n");
                }else{
                    printf("Sem pistas coletadas!\n\n");
                }
                break;

            case 0:
                printf("Saindo...\n");
                break;

            default:
                printf("Erro: Digite outro valor.\n");
                break;
        }
        
    }while(opcao != 0);

    // Liberando as memórias alocadas dinamicamente
    LiberarMemoriaMansao(mansao);
    LiberarMemoriaPista(pista);

    return 0;
}


/* Declaração das Funções */

// Limpar Buffer do Teclado
void limparBufferEntrada(){
    int c;
    while ((c = getchar()) != '\n' && c != EOF);    
}

// Explora a mansão e coleta as pistas encontradas
Pista* ExplorarMansao(Comodo *mansao, Pista *pista, int altura){
     int aux = -1;
     int fim = 0;
    char palavra[MAX_VALOR];
    Comodo *comodo = mansao;
    
    while((fim < altura) && (aux != 0)){
        
        printf("\n\n");
        printf("--------------------------------------\n");
        printf("Comodo Atual: { %s }\n", comodo->valor);
        printf("       Pista: { %s }\n", comodo->pista);
        printf("1. Esquerda\n");
        printf("2. Direita\n");
        printf("3. Coletar Pista\n");
        printf("0. Sair...\n");
        printf("Escolha uma Opcao: ");
        scanf("%d", &aux);
        limparBufferEntrada();

        switch (aux){
            case 1:
                // Visitando o cômodo da esquerda    
                comodo = comodo->esquerda;
                fim++;
                break;
            case 2:
                // Visitando o cômodo da direita
                comodo = comodo->direita;
                fim++;
                break;
            case 3:
                if (strcmp(comodo->pista, "") == 0){
                    printf("\nSem pista\n");
                }else{
                    // Coleta as pistas inserindo na Arvore Binaria de Busca
                    pista = InserirPistaBST(pista, comodo->pista);
                    printf("\nPista Coletada\n");
                    printf("Digite algo para voltar...");
                    getchar();
                    printf("\n");
                }  
                break;
            case 0:
                printf("Saindo...\n");
                printf("Digite algo...");
                getchar();
                printf("\n\n");
                break;

            default:
                printf("\nDigite uma opcao valida!\n");
                printf("Digite algo para voltar...");
                getchar();
                printf("\n\n");
                break;
        }
    }
    
    // Verificado se o número de iterações (visitas) atingiu o número total de niveis da arvore (altura)
    if(fim == altura){
        printf("\nFim da Masao!\n");
        printf("Digite algo para voltar...");
        getchar();
        printf("\n\n");     
    }

    return pista; 
}

// Cria a Mansao Pre Configurada
void CriarMansao(Comodo *mansao){
    // Verificando a memória alocada
    if(mansao == NULL){
        printf("Erro ao alocar memoria para a mansao");
        exit(1);
    }

    // Declaração dos cômodos da Mansão por meio de uma Árvore Binária

    // Nó Raiz: Profundidade 0
    strcpy(mansao->valor, "Hall de Entrada");
        strcpy(mansao->pista, "Marca de Sapato");

    // Nós Filhos: Profundidade 1
    mansao->esquerda = InserirComodo("Biblioteca");
        strcpy(mansao->esquerda->pista, "");
    mansao->direita = InserirComodo("Sala de Estar");
        strcpy(mansao->direita->pista, "Carta Rasgada");

    // Nós Filhos: Profundidade 2
    mansao->esquerda->esquerda = InserirComodo("Escritorio");
        strcpy(mansao->esquerda->esquerda->pista, "");
    mansao->esquerda->direita = InserirComodo("Sala de Filmes");
        strcpy(mansao->esquerda->direita->pista, "Mapa com Marcacoes");
    mansao->direita->esquerda = InserirComodo("Sala de Jantar");
        strcpy(mansao->direita->esquerda->pista, "Calice Envenenado");
    mansao->direita->direita = InserirComodo("Cozinha");
        strcpy(mansao->direita->direita->pista, "");

    // Folhas: Profundidade 3
    mansao->esquerda->esquerda->esquerda = InserirComodo("Corredor A");
        strcpy(mansao->esquerda->esquerda->esquerda->pista, "Mancha de Lama");
    mansao->esquerda->esquerda->direita = InserirComodo("Varanda");
        strcpy(mansao->esquerda->esquerda->direita->pista, "");
    mansao->esquerda->direita->esquerda = InserirComodo("Banheiro Comum");
        strcpy(mansao->esquerda->direita->esquerda->pista, "Joia Caida");
    mansao->esquerda->direita->direita = InserirComodo("Corredor B");
        strcpy(mansao->esquerda->direita->direita->pista, "");
    mansao->direita->esquerda->esquerda = InserirComodo("Quarto Casal");
        strcpy(mansao->direita->esquerda->esquerda->pista, "Manchas de Sangue");
    mansao->direita->esquerda->direita = InserirComodo("Quarto Hospede");
        strcpy(mansao->direita->esquerda->direita->pista, "Vestido Rasgado");
    mansao->direita->direita->esquerda = InserirComodo("Dispensa");
        strcpy(mansao->direita->direita->esquerda->pista, "");
    mansao->direita->direita->direita = InserirComodo("Caragem");
        strcpy(mansao->direita->direita->direita->pista, "Faca no Chao");
}

// Inserido os c}omodos
Comodo* InserirComodo(char *valor){
    // Aloca dinamicamente a memória para o novo cômodo da mansão
    Comodo *novo_comodo = (Comodo*) malloc(sizeof(Comodo));

    // Verificando a memória alocada
    if(novo_comodo == NULL){
        printf("Erro ao alocar memoria para o comodo");
        exit(1);
    }
    
    // Copia o valor passado
    strcpy(novo_comodo->valor, valor);

    // Inicializa os ponteiros dos filhos como NULL (sem filhos)
    novo_comodo->esquerda = NULL;
    novo_comodo->direita = NULL;

    return novo_comodo;
}

// Limpa memória alocada
void LiberarMemoriaMansao(Comodo* mansao){
    if(mansao != NULL){
        LiberarMemoriaMansao(mansao->esquerda);
        LiberarMemoriaMansao(mansao->direita);
        free(mansao);
    }
}

// Limpa memória alocada
void LiberarMemoriaPista(Pista *pista){
    if(pista != NULL){
        LiberarMemoriaPista(pista->esquerda);
        LiberarMemoriaPista(pista->direita);
        free(pista);
    }
}

// Cria a arvore para armazenar as pistas coletadas
Pista* CriarArvoreBST(char *valor){
    // Aloca dinamicamente a memória para o novo cômodo da mansão
    Pista *nova_pista = (Pista*) malloc(sizeof(Pista));

    // Verificando a memória alocada
    if(nova_pista == NULL){
        printf("Erro ao alocar memoria para a pista!");
        exit(1);
    }
    
    // Copia o valor passado
    strcpy(nova_pista->valor, valor);

    // Inicializa os ponteiros dos filhos como NULL (sem filhos)
    nova_pista->esquerda = NULL;
    nova_pista->direita = NULL;

    return nova_pista;
}

// Inseri as pistas coletadas na arvore
Pista* InserirPistaBST(Pista *pista, char *valor){
    if(pista == NULL){
        // Se a árvore ou subárvore está vazia, cria um novo nó
        return CriarArvoreBST(valor);
    }

    // Se valor < nó atual: vai para a subárvore esquerda
    // Se valor > nó atual: vai para a subárvore direita
    if(strcmp(valor, pista->valor) < 0){
        pista->esquerda = InserirPistaBST(pista->esquerda, valor); // Inseri de forma recursiva até chegar no último elemento
    }else{
        pista->direita = InserirPistaBST(pista->esquerda, valor);
    }

    return pista;
}

// Calcula o nivel total da arvore
int AlturaArvore(Comodo *mansao){
    // Declaração das variáveis locais da função
    int alt_esq;
    int alt_dir;
    
    // Verifica se a árvora está nula: sai da função e retorna 0 (nível do nó raiz)
    if (mansao == NULL){
        return 0;
    }

    // Verifica de forma recursiva a subarvore esquerda
    alt_esq = AlturaArvore(mansao->esquerda);

    // Verifica de forma recursiva a subarvore direita
    alt_dir = AlturaArvore(mansao->direita);

    // Soma 1 para o nó atual e direciona o cálculo para o ramo com a altura maior
    return 1 + (alt_esq > alt_dir ? alt_esq : alt_dir);
}

// Visualiza a arvore binaria das pistas coletadas
void VisualizarEmOrdem(Pista *pista){
    // Verifica se o Nó atual existe
    if(pista != NULL){
        // Visita recursivamente o nó (filho) esquerdo
        VisualizarEmOrdem(pista->esquerda);
        // Visita a Raíz: Nó Central
        printf("- %s -", pista->valor);
        // Visista recursivamente o nó (filho) direito
        VisualizarEmOrdem(pista->direita);
    }
}
