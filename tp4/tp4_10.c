/**
 * Nome: Joao Augusto Moreira Cunha
 * Materia: AEDS II - PUC Minas
 * tp4_10 - C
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

// Tamanho da tabela hash
#define TAM_TAB 83

// Tabela hash direta com rehash, com o modelo como chave
typedef struct {
    Veiculo* tabela[TAM_TAB];
} Hash;

/**
 * Deixa todas as posicoes da tabela vazias.
 * @param t tabela
 */
void iniciarHash(Hash* t){
    for(int i = 0; i < TAM_TAB; i++){
        t->tabela[i] = NULL;
    }
}

/**
 * Soma os codigos ASCII do modelo.
 * @param modelo chave
 * @return soma dos codigos
 */
int somaAscii(char* modelo){
    int soma = 0;

    for(int i = 0; modelo[i] != '\0'; i++){
        soma = soma + (unsigned char) modelo[i];
    }

    return soma;
}

/**
 * Primeira funcao de transformacao: soma ASCII mod TAM_TAB.
 * @param modelo chave
 * @return posicao na tabela
 */
int h(char* modelo){
    return somaAscii(modelo) % TAM_TAB;
}

/**
 * Segunda funcao de transformacao (rehash): (soma ASCII + 1) mod TAM_TAB.
 * @param modelo chave
 * @return posicao na tabela
 */
int reh(char* modelo){
    return (somaAscii(modelo) + 1) % TAM_TAB;
}

/**
 * Insere na posicao de h. Se ela estiver ocupada, tenta a posicao do rehash.
 * @param t tabela
 * @param veic registro a ser inserido
 * @return 1 se inseriu, 0 se as duas posicoes estavam ocupadas
 */
int inserir(Hash* t, Veiculo* veic){
    int resp = 0;
    int pos = h(veic->modelo);

    if(t->tabela[pos] == NULL){
        t->tabela[pos] = veic;
        resp = 1;
    } else {
        pos = reh(veic->modelo);

        if(t->tabela[pos] == NULL){
            t->tabela[pos] = veic;
            resp = 1;
        }
    }

    return resp;
}

/**
 * Procura o modelo na posicao de h e, se ela estiver ocupada por outro, na
 * posicao do rehash.
 * @param t tabela
 * @param modelo modelo procurado
 * @return posicao do registro ou -1
 */
int pesquisar(Hash* t, char* modelo){
    int resp = -1;
    int pos = h(modelo);

    if(t->tabela[pos] != NULL){
        if(strcmp(t->tabela[pos]->modelo, modelo) == 0){
            resp = pos;
        } else {
            pos = reh(modelo);

            if(t->tabela[pos] != NULL && strcmp(t->tabela[pos]->modelo, modelo) == 0){
                resp = pos;
            }
        }
    }

    return resp;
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
 * Le os ids ate o -1 e insere os veiculos na tabela, mostrando o modelo dos
 * que nao couberam. Depois le os modelos ate o FIM e mostra a posicao e o
 * registro de cada um, ou -1 se nao estiver na tabela.
 * @return 0 ao termino normal do programa
 */
int main(){
    int numVeic = 0;
    Veiculo* frota = lerCsv("/tmp/veiculos.csv", &numVeic);

    Hash tabela;
    iniciarHash(&tabela);

    char l[1024];

    while(fgets(l, 1024, stdin) != NULL){
        tirarFimLinha(l);

        if(strcmp(l, "-1") == 0){
            break;
        }

        int idPesq = atoi(l);

        for(int i = 0; i < numVeic; i++){
            if(frota[i].id == idPesq){
                if(inserir(&tabela, &frota[i]) == 0){
                    printf("%s\n", frota[i].modelo);
                }
                break;
            }
        }
    }

    while(fgets(l, 1024, stdin) != NULL){
        tirarFimLinha(l);

        if(strcmp(l, "FIM") == 0){
            break;
        }

        int pos = pesquisar(&tabela, l);

        if(pos == -1){
            printf("-1\n");
        } else {
            char saida[1024];
            formatVeic(*(tabela.tabela[pos]), saida);
            printf("%d %s\n", pos, saida);
        }
    }

    free(frota);
    return 0;
}
