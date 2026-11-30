/**
 * Nome: Joao Augusto Moreira Cunha
 * Materia: AEDS II - PUC Minas
 * tp4_08 - C
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Struct para a data de registro
typedef struct {
    int ano;
    int mes;
    int dia;
} Data;

// Struct principal do veiculo
typedef struct {
    int id;
    char marca[100];
    char modelo[100];
    int ano;
    char categoria[100];
    char combustivel[10][50]; 
    int numCombustiveis;     
    int cilindros;
    double cilindrada;
    char transmissao[100];
    char tracao[100];
    double consumoCidade;
    double consumoEstrada;
    double co2;
    int turbo;
    Data dataRegistro;
} Veiculo;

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
 * Copia a string de origem para o destino 
 * @param destino vetor que recebe a copia, com espaco suficiente
 * @param origem string a ser copiada
 */
void copiar(char* destino, char* origem){
    int i = 0;
    while(origem[i] != '\0'){
        destino[i] = origem[i];
        i++;
    }
    destino[i] = '\0';
}

/**
 * Concatena duas strings
 * @param destino string que sera estendida, com espaco suficiente
 * @param origem string a ser acrescentada
 */
void concatenar(char* destino, char* origem){
    int i = taman(destino);
    int j = 0;
    while(origem[j] != '\0'){
        destino[i] = origem[j];
        i++;
        j++;
    }
    destino[i] = '\0';
}

/**
 * Converte uma string no formato AAAA-MM-DD em uma Data.
 * @param s trecho da linha do arquivo com a data
 * @return a Data correspondente
 */
Data parseData(char* s){
    Data d;
    sscanf(s, "%d-%d-%d", &d.ano, &d.mes, &d.dia);
    return d;
}

/**
 * Formata a data para o padrao DD/MM/AAAA
 * @param d data a ser formatada
 * @param buffer vetor que recebe o texto, com espaco suficiente
 */
void formatData(Data d, char* buffer){
    sprintf(buffer, "%02d/%02d/%04d", d.dia, d.mes, d.ano);
}

/**
 * Separa a linha do CSV pelas virgulas
 * @param l linha lida do arquivo
 * @param colunas matriz que recebe os campos separados
 * @param numColunas recebe a quantidade de campos encontrados
 */
void splitCsvLine(char* l, char colunas[][200], int* numColunas){
    int col = 0;
    int pos = 0;
    for(int i = 0; l[i] != '\0' && l[i] != '\n' && l[i] != '\r'; i++){
        if(l[i] == ','){
            colunas[col][pos] = '\0';
            col++;
            pos = 0;
        } else {
            colunas[col][pos++] = l[i];
        }
    }
    colunas[col][pos] = '\0';
    *numColunas = col + 1;
}

/**
 * Formata double com casas decimais e ponto
 * @param valor numero a ser formatado
 * @param casas quantidade de casas decimais, 1 ou 2
 * @param buffer vetor que recebe o texto, com espaco suficiente
 */
void formatDouble(double valor, int casas, char* buffer){
    long fator = 1;
    for(int i = 0; i < casas; i++){
        fator *= 10;
    }
    
    long total = (long)(valor * fator + 0.5);
    long parteInteira = total / fator;
    long parteDecimal = total % fator;
    
    if(casas == 1){
        sprintf(buffer, "%ld.%01ld", parteInteira, parteDecimal);
    } else if(casas == 2){
        sprintf(buffer, "%ld.%02ld", parteInteira, parteDecimal);
    }
}

/**
 * Monta a struct Veiculo lendo os campos da linha do CSV
 * @param s linha lida do arquivo
 * @return o veiculo com os campos preenchidos
 */
Veiculo parseVeic(char* s){
    Veiculo v;
    char colunas[20][200];
    int numColunas;
    
    splitCsvLine(s, colunas, &numColunas);

    v.id = atoi(colunas[0]);
    copiar(v.marca, colunas[1]);
    copiar(v.modelo, colunas[2]);
    v.ano = atoi(colunas[3]);
    copiar(v.categoria, colunas[4]);

    // Separa os combustiveis por ponto e virgula
    v.numCombustiveis = 0;
    char* pt = strtok(colunas[5], ";");
    while(pt != NULL){
        copiar(v.combustivel[v.numCombustiveis++], pt);
        pt = strtok(NULL, ";");
    }

    if(taman(colunas[6]) > 0){
        v.cilindros = atoi(colunas[6]);
    } else {
        v.cilindros = 0;
    }

    if(taman(colunas[7]) > 0){
        v.cilindrada = atof(colunas[7]);
    } else {
        v.cilindrada = 0.0;
    }

    copiar(v.transmissao, colunas[8]);
    copiar(v.tracao, colunas[9]);

    if(taman(colunas[10]) > 0){
        v.consumoCidade = atof(colunas[10]);
    } else {
        v.consumoCidade = 0.0;
    }

    if(taman(colunas[11]) > 0){
        v.consumoEstrada = atof(colunas[11]);
    } else {
        v.consumoEstrada = 0.0;
    }

    if(taman(colunas[12]) > 0){
        v.co2 = atof(colunas[12]);
    } else {
        v.co2 = 0.0;
    }

    if(strcmp(colunas[13], "true") == 0 || strcmp(colunas[13], "TRUE") == 0){
        v.turbo = 1;
    } else {
        v.turbo = 0;
    }

    v.dataRegistro = parseData(colunas[14]);

    return v;
}

/**
 * Prepara a string formatada do veiculo para printar
 * @param v veiculo a ser formatado
 * @param buffer vetor que recebe o texto, com espaco suficiente
 */
void formatVeic(Veiculo v, char* buffer){
    char dataStr[30];
    formatData(v.dataRegistro, dataStr);

    char listaComb[250] = "";
    for(int i = 0; i < v.numCombustiveis; i++){
        concatenar(listaComb, v.combustivel[i]);
        if(i < v.numCombustiveis - 1){
            concatenar(listaComb, ",");
        }
    }

    char* turboStr;
    if(v.turbo == 1){
        turboStr = "true";
    } else {
        turboStr = "false";
    }

    char ciliStr[30], cidStr[30], estStr[30], co2Str[30];
    formatDouble(v.cilindrada, 1, ciliStr);
    formatDouble(v.consumoCidade, 2, cidStr);
    formatDouble(v.consumoEstrada, 2, estStr);
    formatDouble(v.co2, 1, co2Str);

    sprintf(buffer, "[%d ## %s ## %s ## %d ## %s ## [%s] ## %d ## %s ## %s ## %s ## %s ## %s ## %s ## %s ## %s]",
            v.id, v.marca, v.modelo, v.ano, v.categoria, listaComb,
            v.cilindros, ciliStr, v.transmissao, v.tracao, cidStr, estStr, co2Str,
            turboStr, dataStr);
}

/**
 * Le o arquivo CSV inteiro e carrega o vetor
 * @param caminho caminho do arquivo do dataset
 * @param n recebe a quantidade de veiculos lidos
 * @return ponteiro para o vetor alocado, ou NULL se o arquivo nao abrir
 */
Veiculo* lerCsv(char* caminho, int* n){
    FILE* file = fopen(caminho, "r");
    if(file == NULL){
        *n = 0;
        return NULL;
    }

    Veiculo* vetor = (Veiculo*) malloc(50000 * sizeof(Veiculo));
    *n = 0;
    char l[1024];

    fgets(l, 1024, file);

    while(fgets(l, 1024, file)){
        if(taman(l) > 2){ 
            vetor[*n] = parseVeic(l);
            (*n)++;
        }
    }
    
    fclose(file);
    return vetor;
}

/**
 * No de uma arvore bicolor: guarda um registro, a cor e os filhos da
 * esquerda e da direita. Cor 1 e vermelho (o no faz parte do mesmo no 2-3-4
 * do pai) e cor 0 e preto.
 */
typedef struct NoAN {
    Veiculo* veic;
    int cor;
    struct NoAN* esq;
    struct NoAN* dir;
} NoAN;

// Arvore bicolor com o modelo como chave
typedef struct {
    NoAN* raiz;
} Arvore;

/**
 * Cria um no folha com o registro e a cor informados.
 * @param veic registro guardado no no
 * @param cor 1 para vermelho, 0 para preto
 * @return ponteiro para o no alocado
 */
NoAN* novoNo(Veiculo* veic, int cor){
    NoAN* novo = (NoAN*) malloc(sizeof(NoAN));
    novo->veic = veic;
    novo->cor = cor;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

/**
 * Compara os modelos de dois nos.
 * @param a primeiro no
 * @param b segundo no
 * @return negativo se a vem antes, positivo se vem depois, zero se iguais
 */
int comp(NoAN* a, NoAN* b){
    return strcmp(a->veic->modelo, b->veic->modelo);
}

/**
 * Rotacao simples para a direita: o filho da esquerda sobe.
 * @param no no a rotacionar
 * @return a nova raiz da subarvore
 */
NoAN* rotacaoDir(NoAN* no){
    NoAN* noEsq = no->esq;
    NoAN* noEsqDir = noEsq->dir;

    noEsq->dir = no;
    no->esq = noEsqDir;

    return noEsq;
}

/**
 * Rotacao simples para a esquerda: o filho da direita sobe.
 * @param no no a rotacionar
 * @return a nova raiz da subarvore
 */
NoAN* rotacaoEsq(NoAN* no){
    NoAN* noDir = no->dir;
    NoAN* noDirEsq = noDir->esq;

    noDir->esq = no;
    no->dir = noDirEsq;

    return noDir;
}

/**
 * Rotacao dupla direita-esquerda.
 * @param no no a rotacionar
 * @return a nova raiz da subarvore
 */
NoAN* rotacaoDirEsq(NoAN* no){
    no->dir = rotacaoDir(no->dir);
    return rotacaoEsq(no);
}

/**
 * Rotacao dupla esquerda-direita.
 * @param no no a rotacionar
 * @return a nova raiz da subarvore
 */
NoAN* rotacaoEsqDir(NoAN* no){
    no->esq = rotacaoEsq(no->esq);
    return rotacaoDir(no);
}

/**
 * Se o pai tambem for vermelho (dois vermelhos seguidos), rotaciona o avo,
 * religa a subarvore no bisavo e acerta as cores.
 * @param a arvore
 * @param bisavo pai do avo, ou NULL se o avo for a raiz
 * @param avo avo do no i
 * @param pai pai do no i
 * @param i no vermelho que acabou de entrar ou de ser fragmentado
 */
void balancear(Arvore* a, NoAN* bisavo, NoAN* avo, NoAN* pai, NoAN* i){
    if(pai->cor == 1){
        if(comp(pai, avo) > 0){
            // rotacao a esquerda ou direita-esquerda
            if(comp(i, pai) > 0){
                avo = rotacaoEsq(avo);
            } else {
                avo = rotacaoDirEsq(avo);
            }
        } else {
            // rotacao a direita ou esquerda-direita
            if(comp(i, pai) < 0){
                avo = rotacaoDir(avo);
            } else {
                avo = rotacaoEsqDir(avo);
            }
        }

        if(bisavo == NULL){
            a->raiz = avo;
        } else if(comp(avo, bisavo) < 0){
            bisavo->esq = avo;
        } else {
            bisavo->dir = avo;
        }

        // a nova raiz da subarvore fica preta e os filhos vermelhos
        avo->cor = 0;
        avo->esq->cor = 1;
        avo->dir->cor = 1;
    }
}

/**
 * Desce pela arvore guardando o pai, o avo e o bisavo. No caminho, todo
 * 4-no (dois filhos vermelhos) e fragmentado. Se o modelo ja estiver na
 * arvore, nao insere.
 * @param a arvore
 * @param veic registro a ser inserido
 * @param bisavo bisavo do no i
 * @param avo avo do no i
 * @param pai pai do no i
 * @param i no atual
 */
void inserirRec(Arvore* a, Veiculo* veic, NoAN* bisavo, NoAN* avo, NoAN* pai, NoAN* i){
    if(i == NULL){
        i = novoNo(veic, 1);

        if(strcmp(veic->modelo, pai->veic->modelo) < 0){
            pai->esq = i;
        } else {
            pai->dir = i;
        }

        if(pai->cor == 1){
            balancear(a, bisavo, avo, pai, i);
        }
    } else {
        // achou um 4-no: fragmenta e reequilibra
        if(i->esq != NULL && i->dir != NULL && i->esq->cor == 1 && i->dir->cor == 1){
            i->cor = 1;
            i->esq->cor = 0;
            i->dir->cor = 0;

            if(i == a->raiz){
                i->cor = 0;
            } else if(pai->cor == 1){
                balancear(a, bisavo, avo, pai, i);
            }
        }

        if(strcmp(veic->modelo, i->veic->modelo) < 0){
            inserirRec(a, veic, avo, pai, i, i->esq);
        } else if(strcmp(veic->modelo, i->veic->modelo) > 0){
            inserirRec(a, veic, avo, pai, i, i->dir);
        }
    }
}

/**
 * Insere um registro na arvore. Ate 3 elementos a arvore e montada a mao,
 * com a raiz e os filhos pretos. Dai em diante usa a insercao recursiva.
 * Se o modelo ja estiver na arvore, nao insere.
 * @param a arvore
 * @param veic registro a ser inserido
 */
void inserir(Arvore* a, Veiculo* veic){
    NoAN* r = a->raiz;

    if(r == NULL){
        a->raiz = novoNo(veic, 0);
    } else if(r->esq == NULL && r->dir == NULL){
        // so a raiz
        if(strcmp(veic->modelo, r->veic->modelo) < 0){
            r->esq = novoNo(veic, 0);
        } else if(strcmp(veic->modelo, r->veic->modelo) > 0){
            r->dir = novoNo(veic, 0);
        }
    } else if(r->esq == NULL){
        // raiz e filho da direita
        if(strcmp(veic->modelo, r->veic->modelo) < 0){
            r->esq = novoNo(veic, 0);
        } else if(strcmp(veic->modelo, r->veic->modelo) > 0 && strcmp(veic->modelo, r->dir->veic->modelo) < 0){
            r->esq = novoNo(r->veic, 0);
            r->veic = veic;
        } else if(strcmp(veic->modelo, r->dir->veic->modelo) > 0){
            r->esq = novoNo(r->veic, 0);
            r->veic = r->dir->veic;
            r->dir->veic = veic;
        }
    } else if(r->dir == NULL){
        // raiz e filho da esquerda
        if(strcmp(veic->modelo, r->veic->modelo) > 0){
            r->dir = novoNo(veic, 0);
        } else if(strcmp(veic->modelo, r->veic->modelo) < 0 && strcmp(veic->modelo, r->esq->veic->modelo) > 0){
            r->dir = novoNo(r->veic, 0);
            r->veic = veic;
        } else if(strcmp(veic->modelo, r->esq->veic->modelo) < 0){
            r->dir = novoNo(r->veic, 0);
            r->veic = r->esq->veic;
            r->esq->veic = veic;
        }
    } else {
        // tres ou mais elementos
        inserirRec(a, veic, NULL, NULL, NULL, r);
    }

    a->raiz->cor = 0;
}

/**
 * Compara o modelo com o no atual e desce para a esquerda ou a direita,
 * escrevendo esq ou dir a cada passo.
 * @param modelo modelo procurado
 * @param i no atual
 * @return 1 se achou, 0 caso contrario
 */
int pesquisarRec(char* modelo, NoAN* i){
    int resp = 0;

    if(i == NULL){
        resp = 0;
    } else if(strcmp(modelo, i->veic->modelo) == 0){
        resp = 1;
    } else if(strcmp(modelo, i->veic->modelo) < 0){
        printf("esq ");
        resp = pesquisarRec(modelo, i->esq);
    } else {
        printf("dir ");
        resp = pesquisarRec(modelo, i->dir);
    }

    return resp;
}

/**
 * Procura um modelo e escreve o caminho feito, comecando pela raiz.
 * @param a arvore
 * @param modelo modelo procurado
 * @return 1 se achou, 0 caso contrario
 */
int pesquisar(Arvore* a, char* modelo){
    printf("raiz ");
    return pesquisarRec(modelo, a->raiz);
}

/**
 * Mostra os registros em ordem: esquerda, no e direita.
 * @param i no atual
 */
void caminharCentral(NoAN* i){
    if(i != NULL){
        caminharCentral(i->esq);

        char saida[1024];
        formatVeic(*(i->veic), saida);
        printf("%s\n", saida);

        caminharCentral(i->dir);
    }
}

/**
 * Libera todos os nos da arvore.
 * @param i no atual
 */
void liberarArvore(NoAN* i){
    if(i != NULL){
        liberarArvore(i->esq);
        liberarArvore(i->dir);
        free(i);
    }
}

/**
 * Tira o \n e o \r que o fgets deixa no fim da linha.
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
 * Le os ids ate o -1 e insere os veiculos na arvore. Depois le os modelos
 * ate o FIM, pesquisa cada um mostrando o caminho, e no fim mostra a arvore
 * em ordem.
 * @return 0 ao termino normal do programa
 */
int main(){
    int numVeic = 0;
    Veiculo* frota = lerCsv("/tmp/veiculos.csv", &numVeic);

    Arvore arvore;
    arvore.raiz = NULL;

    char l[1024];

    while(fgets(l, 1024, stdin) != NULL){
        tirarFimLinha(l);

        if(strcmp(l, "-1") == 0){
            break;
        }

        int idPesq = atoi(l);

        for(int i = 0; i < numVeic; i++){
            if(frota[i].id == idPesq){
                inserir(&arvore, &frota[i]);
                break;
            }
        }
    }

    while(fgets(l, 1024, stdin) != NULL){
        tirarFimLinha(l);

        if(strcmp(l, "FIM") == 0){
            break;
        }

        if(pesquisar(&arvore, l) == 1){
            printf("SIM\n");
        } else {
            printf("NAO\n");
        }
    }

    caminharCentral(arvore.raiz);

    liberarArvore(arvore.raiz);
    free(frota);
    return 0;
}
