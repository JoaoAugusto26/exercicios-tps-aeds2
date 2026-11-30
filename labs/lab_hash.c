/**
 * Nome: Joao Augusto Moreira Cunha
 * Materia: AEDS II - PUC Minas
 * lab_hash - C
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Tabela hash com area de reserva: as posicoes de 0 a m-1 sao a tabela e as
// de m a m+r-1 sao a reserva, usada nas colisoes
typedef struct {
    char** tabela;
    int m;
    int r;
    int nr;
} TabelaHashComReserva;

/**
 * Retorna o tamanho da string
 * @param s string terminada em '\0'
 * @return quantidade de caracteres antes do terminador
 */
int taman(char* s){
    int resp = 0;
    while(s[resp] != '\0'){
        resp++;
    }
    return resp;
}

/**
 * Cria uma copia da string numa area nova de memoria
 * @param s string a copiar
 * @return ponteiro para a copia
 */
char* copiarStr(char* s){
    int n = taman(s);
    char* resp = (char*) malloc((n + 1) * sizeof(char));

    for(int i = 0; i <= n; i++){
        resp[i] = s[i];
    }

    return resp;
}

/**
 * Cria a tabela vazia, com a tabela e a reserva no mesmo arranjo
 * @param m tamanho da tabela
 * @param r tamanho da area de reserva
 * @return ponteiro para a tabela criada
 */
TabelaHashComReserva* criarTabela(int m, int r){
    TabelaHashComReserva* t = (TabelaHashComReserva*) malloc(sizeof(TabelaHashComReserva));
    t->m = m;
    t->r = r;
    t->nr = 0;
    t->tabela = (char**) malloc((m + r) * sizeof(char*));

    for(int i = 0; i < m + r; i++){
        t->tabela[i] = NULL;
    }

    return t;
}

/**
 * Funcao hash: soma dos codigos ASCII da chave mod m
 * @param t tabela
 * @param chave nome do pais
 * @return posicao da chave na tabela
 */
int hash(TabelaHashComReserva* t, char* chave){
    int soma = 0;

    for(int i = 0; chave[i] != '\0'; i++){
        soma = soma + (unsigned char) chave[i];
    }

    return soma % t->m;
}

/**
 * Diz se a posicao esta livre
 * @param t tabela
 * @param pos posicao consultada
 * @return 1 se esta livre, 0 se esta ocupada
 */
int isPosicaoLivre(TabelaHashComReserva* t, int pos){
    int resp = 0;

    if(t->tabela[pos] == NULL){
        resp = 1;
    }

    return resp;
}

/**
 * Procura a chave na posicao do hash e, se nao estiver la, na reserva
 * @param t tabela
 * @param chave nome do pais
 * @return ponteiro para a chave achada, ou NULL
 */
char* pesquisar(TabelaHashComReserva* t, char* chave){
    char* resp = NULL;
    int pos = hash(t, chave);

    if(isPosicaoLivre(t, pos) == 0 && strcmp(t->tabela[pos], chave) == 0){
        resp = t->tabela[pos];
    } else {
        for(int i = 0; i < t->nr && resp == NULL; i++){
            if(strcmp(t->tabela[t->m + i], chave) == 0){
                resp = t->tabela[t->m + i];
            }
        }
    }

    return resp;
}

/**
 * Insere a chave na posicao do hash ou, se ela estiver ocupada, na proxima
 * posicao livre da reserva
 * @param t tabela
 * @param chave nome do pais
 * @return 1 se inseriu, 0 se a chave ja existia ou se a reserva estava cheia
 */
int inserir(TabelaHashComReserva* t, char* chave){
    int resp = 0;
    int pos = hash(t, chave);

    if(pesquisar(t, chave) == NULL){
        if(isPosicaoLivre(t, pos) == 1){
            t->tabela[pos] = copiarStr(chave);
            resp = 1;
        } else if(t->nr < t->r){
            t->tabela[t->m + t->nr] = copiarStr(chave);
            t->nr++;
            resp = 1;
        }
    }

    return resp;
}

/**
 * Tira o elemento de indice i da reserva e puxa os seguintes uma posicao
 * @param t tabela
 * @param i indice dentro da reserva (de 0 a nr-1)
 */
void tirarDaReserva(TabelaHashComReserva* t, int i){
    for(int j = i; j < t->nr - 1; j++){
        t->tabela[t->m + j] = t->tabela[t->m + j + 1];
    }

    t->nr--;
    t->tabela[t->m + t->nr] = NULL;
}

/**
 * Remove a chave. Se ela estava na tabela, o primeiro da reserva com o mesmo
 * hash sobe para a posicao liberada
 * @param t tabela
 * @param chave nome do pais
 * @return ponteiro para a chave removida (quem chama libera), ou NULL
 */
char* remover(TabelaHashComReserva* t, char* chave){
    char* resp = NULL;
    int pos = hash(t, chave);

    if(isPosicaoLivre(t, pos) == 0 && strcmp(t->tabela[pos], chave) == 0){
        resp = t->tabela[pos];
        t->tabela[pos] = NULL;

        // procura na reserva alguem que tenha caido nessa posicao
        int achou = -1;
        for(int i = 0; i < t->nr && achou == -1; i++){
            if(hash(t, t->tabela[t->m + i]) == pos){
                achou = i;
            }
        }

        if(achou != -1){
            t->tabela[pos] = t->tabela[t->m + achou];
            tirarDaReserva(t, achou);
        }
    } else {
        for(int i = 0; i < t->nr && resp == NULL; i++){
            if(strcmp(t->tabela[t->m + i], chave) == 0){
                resp = t->tabela[t->m + i];
                tirarDaReserva(t, i);
            }
        }
    }

    return resp;
}

/**
 * Mostra cada posicao com o indice, a area e o pais (— se estiver vazia)
 * @param t tabela
 */
void mostrar(TabelaHashComReserva* t){
    for(int i = 0; i < t->m + t->r; i++){
        char* area = "Principal";
        char* conteudo = "—";

        if(i >= t->m){
            area = "Reserva";
        }

        if(isPosicaoLivre(t, i) == 0){
            conteudo = t->tabela[i];
        }

        printf("%d %s %s\n", i, area, conteudo);
    }
}

/**
 * Libera os paises guardados e a tabela
 * @param t tabela
 */
void liberarTabela(TabelaHashComReserva* t){
    for(int i = 0; i < t->m + t->r; i++){
        free(t->tabela[i]);
    }

    free(t->tabela);
    free(t);
}

/**
 * Tira o \n e o \r que o fgets deixa no fim da linha
 * @param l linha lida
 */
void tirarFimLinha(char* l){
    int n = taman(l);

    while(n > 0 && (l[n - 1] == '\n' || l[n - 1] == '\r')){
        l[n - 1] = '\0';
        n--;
    }
}

/**
 * Le os comandos ate o fim da entrada: I insere, P pesquisa, R remove e M
 * mostra a tabela. O nome do pais vem depois do comando e pode ter espaco
 * @return 0 ao termino normal do programa
 */
int main(){
    TabelaHashComReserva* t = criarTabela(11, 3);
    char l[1024];

    while(fgets(l, 1024, stdin) != NULL){
        tirarFimLinha(l);

        if(l[0] != '\0'){
            char comando = l[0];
            char* nome = l + 1;

            while(nome[0] == ' '){
                nome++;
            }

            if(comando == 'I'){
                if(inserir(t, nome) == 0){
                    printf("Erro\n");
                }
            } else if(comando == 'P'){
                if(pesquisar(t, nome) != NULL){
                    printf("Sim\n");
                } else {
                    printf("Nao\n");
                }
            } else if(comando == 'R'){
                char* rem = remover(t, nome);

                if(rem == NULL){
                    printf("Erro\n");
                } else {
                    free(rem);
                }
            } else if(comando == 'M'){
                mostrar(t);
            }
        }
    }

    liberarTabela(t);
    return 0;
}
