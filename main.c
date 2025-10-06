#include <stdio.h>

#include <stdio.h>

#define TAM 10
#define TAM_HABILIDADE 5
#define NAVIO 3
#define HABILIDADE 5

int main() {
    int tabuleiro[TAM][TAM] = {0};

    // ===== POSICIONAR 4 NAVIOS (2 normais + 2 diagonais) =====
    // Horizontal
    for (int i = 0; i < 3; i++)
        tabuleiro[1][2 + i] = NAVIO;

    // Vertical
    for (int i = 0; i < 3; i++)
        tabuleiro[5 + i][7] = NAVIO;

    // Diagonal ↘
    for (int i = 0; i < 3; i++)
        tabuleiro[i][i] = NAVIO;

    // Diagonal ↙
    for (int i = 0; i < 3; i++)
        tabuleiro[7 + i][9 - i] = NAVIO;


    int cone[TAM_HABILIDADE][TAM_HABILIDADE];
    int cruz[TAM_HABILIDADE][TAM_HABILIDADE];
    int octaedro[TAM_HABILIDADE][TAM_HABILIDADE];

   
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            
            if (j >= 2 - i && j <= 2 + i)
                cone[i][j] = 1;
            else
                cone[i][j] = 0;
        }
    }


    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            if (i == 2 || j == 2)
                cruz[i][j] = 1;
            else
                cruz[i][j] = 0;
        }
    }

    
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
            int dist = (i > 2 ? i - 2 : 2 - i);
            if (j >= dist && j < TAM_HABILIDADE - dist)
                octaedro[i][j] = 1;
            else
                octaedro[i][j] = 0;
        }
    }

 
    int origemConeLinha = 0, origemConeColuna = 4;       // topo
    int origemCruzLinha = 5, origemCruzColuna = 2;       // meio do tabuleiro
    int origemOctaLinha = 4, origemOctaColuna = 7;       // canto direito


  
    for (int i = 0; i < TAM_HABILIDADE; i++) {
        for (int j = 0; j < TAM_HABILIDADE; j++) {
          
            int l = origemConeLinha + i;
            int c = origemConeColuna - 2 + j;
            if (l >= 0 && l < TAM && c >= 0 && c < TAM)
                if (cone[i][j] == 1 && tabuleiro[l][c] == 0)
                    tabuleiro[l][c] = HABILIDADE;

           
            l = origemCruzLinha - 2 + i;
            c = origemCruzColuna - 2 + j;
            if (l >= 0 && l < TAM && c >= 0 && c < TAM)
                if (cruz[i][j] == 1 && tabuleiro[l][c] == 0)
                    tabuleiro[l][c] = HABILIDADE;

           
            l = origemOctaLinha - 2 + i;
            c = origemOctaColuna - 2 + j;
            if (l >= 0 && l < TAM && c >= 0 && c < TAM)
                if (octaedro[i][j] == 1 && tabuleiro[l][c] == 0)
                    tabuleiro[l][c] = HABILIDADE;
        }
    }

   
    printf("=== TABULEIRO COM HABILIDADES ===\n\n");
    for (int i = 0; i < TAM; i++) {
        for (int j = 0; j < TAM; j++) {
            if (tabuleiro[i][j] == 0)
                printf("~ ");   // Água
            else if (tabuleiro[i][j] == NAVIO)
                printf("N ");   // Navio
            else if (tabuleiro[i][j] == HABILIDADE)
                printf("* ");   // Habilidade
        }
        printf("\n");
    }

    return 0;
}
