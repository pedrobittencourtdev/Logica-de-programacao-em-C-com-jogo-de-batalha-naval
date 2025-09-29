#include <stdio.h>
#include <stdlib.h>


// Define as dimensões do tabuleiro principal
#define LINHAS 10
#define COLUNAS 10

void inicializar_tabuleiro(int tabuleiro[LINHAS][COLUNAS]);
void exibir_tabuleiro(int tabuleiro[LINHAS][COLUNAS]);
void habilidade_cone (int tabuleiro[LINHAS][COLUNAS]);
void habilidade_cruz (int tabuleiro[LINHAS][COLUNAS]);
void habilidade_octaedro (int tabuleiro[LINHAS][COLUNAS]);

int main(){


    int tabuleiro[LINHAS][COLUNAS];

    inicializar_tabuleiro(tabuleiro); //EXIBIR ÁGUA (0)
    
     // Posiciona um navio de tamanho 3 na linha 0, coluna 2,3 e 4
   int linha_horizontal = 1;
   int coluna_horizontal = 2;
   int tamanho_navio_horizontal = 3;
  
   for (int i = 0; i < tamanho_navio_horizontal; i++) 
   {
    tabuleiro[linha_horizontal][coluna_horizontal + i] = 3;
   }
   // Posiciona um outro navio de tamanho 3 na linha 4,5 e 6, coluna 5
   int linha_vertical = 6;
   int coluna_vertical = 7;
   int tamanho_navio_vertical = 3;

   for (int i = 0; i < tamanho_navio_vertical; i++) 
   {
    tabuleiro[linha_vertical + i][coluna_vertical] = 3;
   }

   // Posiciona outro navio na diagonal
   int linha_diagonal = 7; // Começa na linha 7
   int coluna_diagonal = 1;// Começa na coluna 1
   int tamanho_navio_diagonal = 3;// Tamanho do navio diagonal

   for (int i = 0; i < tamanho_navio_diagonal; i++) // Loop para posicionar o navio diagonalmente
   {
    tabuleiro[linha_diagonal + i][coluna_diagonal + i] = 3;//incrementa tanto a linha quanto a coluna
   }

   int linha_diagonal_i = 1; // Começa na linha 7
   int coluna_diagonal_i = 9;// Começa na coluna 1
   int tamanho_navio_diagonal_i = 3;// Tamanho do navio diagonal

   for (int i = 0; i < tamanho_navio_diagonal_i; i++) // Loop para posicionar o navio diagonalmente
   {
    tabuleiro[linha_diagonal_i + i][coluna_diagonal_i - i] = 3;//incrementa tanto a linha quanto a coluna
   }
    

    habilidade_cone(tabuleiro);
    habilidade_cone(tabuleiro);
    habilidade_cruz(tabuleiro);
    habilidade_octaedro(tabuleiro);
    

    exibir_tabuleiro(tabuleiro); //EXIBIR TABULEIRO



return 0;

}

// Funções:

// Função para inicializar o tabuleiro com água (0)

void inicializar_tabuleiro(int tabuleiro[LINHAS][COLUNAS]){
    // Inicializa o tabuleiro com 0 (água)
    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            tabuleiro[i][j] = 0;
        }
    }
}

// Função para exibir o tabuleiro na tela
void exibir_tabuleiro(int tabuleiro[LINHAS][COLUNAS]){
    int i, j;
    // Exibe o tabuleiro na tela
    printf("=============================================\n");
    printf("\n       Tabuleiro Batalha Naval\n\n");
    printf("=============================================\n");
    
    printf("Legenda: [~] Agua  [N] Navio  [*] Efeito\n\n");
    printf("\n    A B C D E F G H I J\n"); // Cabeçalho das colunas

    for (int i = 0; i < LINHAS; i++){ 
        printf("%2d ", i + 1); 
        // Números das linhas (1-10)
        for (int j = 0; j < COLUNAS; j++){
            // Exibe o conteúdo do tabuleiro com base no valor
             switch (tabuleiro[i][j]){
                case 0:
                    printf(" ~"); //Alterado para exibir água como ~
                    break;
                case 3:
                    printf(" N"); //Alterado para exibir navio como N
                    break;
                case 5:
                    printf(" *"); //Alterado para exibir área de efeito como *
                    break;
                default:
                    printf(""); // Caractere para valores inesperados     
            }     
        }
        printf(" \n");
    }
}

// Função para aplicar a habilidade cone no tabuleiro

void habilidade_cone(int tabuleiro[LINHAS][COLUNAS]){
    int cone_linha_inicial = 0;
    int cone_coluna_central = 4;

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {
            if (i == cone_linha_inicial && j == cone_coluna_central) {
                tabuleiro[i][j] = 3; // Centro do cone (navio)
            }else if (i == cone_linha_inicial + 1  && (j >= cone_coluna_central -1  && j <= cone_coluna_central + 1 )) {
                tabuleiro[i][j] = 5;
            }
            else if (i == cone_linha_inicial + 2 && (j >= cone_coluna_central - 2 && j <= cone_coluna_central + 2)) {
                tabuleiro[i][j] = 5; 
            }
        }
    }
}

//Função para aplicar a habilidade cruz no tabuleiro

void habilidade_cruz(int tabuleiro[LINHAS][COLUNAS]){
    int linha_central = 7;
    int coluna_central = 5;
    int tamanho_braco = 2; // A cruz terá 2 células para cada lado do centro

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {

            
            int na_horizontal = (i == linha_central && (j >= coluna_central - tamanho_braco && j <= coluna_central + tamanho_braco));

            int na_vertical = (j == coluna_central && (i >= linha_central - tamanho_braco && i <= linha_central + tamanho_braco));

            
            if (na_horizontal || na_vertical) {
                tabuleiro[i][j] = 5; 
            }
        }
    }
}

//Função para aplicar a habilidade octaedro

void habilidade_octaedro (int tabuleiro[LINHAS][COLUNAS]) {
    // Definimos o centro e o raio
    int linha_central = 5;
    int coluna_central = 2;
    int raio = 1; 

    for (int i = 0; i < LINHAS; i++) {
        for (int j = 0; j < COLUNAS; j++) {

            int distancia_vertical = abs(i - linha_central);
            int distancia_horizontal = abs(j - coluna_central);

            
            if (distancia_vertical + distancia_horizontal <= raio) {
                tabuleiro[i][j] = 5; 
            }
        }
    }
}

