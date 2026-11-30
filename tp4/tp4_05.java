/**
 * Nome: Joao Augusto Moreira Cunha
 * Materia: AEDS II - PUC Minas
 * tp4_05
 */

import java.util.Scanner;

/**
 * Representa a data de registro de um veiculo.
 */
class Data {
    private int ano;
    private int mes;
    private int dia;

    /**
     * Constroi uma data zerada.
     */
    public Data(){
        this.ano = 0;
        this.mes = 0;
        this.dia = 0;
    }

    /**
     * Constroi uma data com os valores especificados.
     * @param ano ano com quatro digitos
     * @param mes mes de 1 a 12
     * @param dia dia do mes
     */
    public Data(int ano, int mes, int dia){
        this.ano = ano;
        this.mes = mes;
        this.dia = dia;
    }

    /**
     * Metodos de acesso aos atributos da data. Cada get devolve o valor do
     * campo correspondente e cada set o substitui. Como os atributos sao
     * privados, o acesso de fora da classe passa obrigatoriamente por eles.
     */
    public int getAno(){ return ano; }
    public void setAno(int ano){ this.ano = ano; }
    public int getMes(){ return mes; }
    public void setMes(int mes){ this.mes = mes; }
    public int getDia(){ return dia; }
    public void setDia(int dia){ this.dia = dia; }

    /**
     * Converte uma string AAAA-MM-DD em um objeto Data.
     * @param s string contendo a data
     * @return a Data correspondente
     */
    public static Data parseData(String s){
        String[] partes = s.split("-");
        int ano = Integer.parseInt(partes[0]);
        int mes = Integer.parseInt(partes[1]);
        int dia = Integer.parseInt(partes[2]);
        return new Data(ano, mes, dia);
    }

    /**
     * Formata a data no padrao DD/MM/AAAA.
     * @return a string formatada
     */
    public String format(){
        String textoDia = "" + dia;
        String textoMes = "" + mes;
        String textoAno = "" + ano;

        while(textoDia.length() < 2){
            textoDia = "0" + textoDia;
        }

        while(textoMes.length() < 2){
            textoMes = "0" + textoMes;
        }

        while(textoAno.length() < 4){
            textoAno = "0" + textoAno;
        }

        return textoDia + "/" + textoMes + "/" + textoAno;
    }
}

/**
 * Representa um veiculo com os atributos do dataset.
 */

class Veiculo {
    private int id;
    private String marca;
    private String modelo;
    private int ano;
    private String categoria;
    private String[] combustivel;
    private int cilindros;
    private double cilindrada;
    private String transmissao;
    private String tracao;
    private double consumoCidade;
    private double consumoEstrada;
    private double co2;
    private boolean turbo;
    private Data dataRegistro;

    /**
     * Constroi um veiculo vazio.
     */
    public Veiculo(){
        this.id = 0;
        this.marca = "";
        this.modelo = "";
        this.ano = 0;
        this.categoria = "";
        this.combustivel = new String[0];
        this.cilindros = 0;
        this.cilindrada = 0.0;
        this.transmissao = "";
        this.tracao = "";
        this.consumoCidade = 0.0;
        this.consumoEstrada = 0.0;
        this.co2 = 0.0;
        this.turbo = false;
        this.dataRegistro = new Data();
    }

    /**
     * Metodos de acesso aos quinze atributos do veiculo. Cada get devolve o
     * valor do campo correspondente e cada set o substitui. Como os atributos
     * sao privados, o acesso de fora da classe passa obrigatoriamente por eles.
     * Tres convencoes do dataset valem para os campos numericos: cilindros,
     * cilindrada e co2 valem zero nos eletricos puros. E dataRegistro guarda a
     * data do registro na fonte de dados, que nao e a data de fabricacao.
     */
    public int getId(){ return id; }
    public void setId(int id){ this.id = id; }
    public String getMarca(){ return marca; }
    public void setMarca(String marca){ this.marca = marca; }
    public String getModelo(){ return modelo; }
    public void setModelo(String modelo){ this.modelo = modelo; }
    public int getAno(){ return ano; }
    public void setAno(int ano){ this.ano = ano; }
    public String getCategoria(){ return categoria; }
    public void setCategoria(String categoria){ this.categoria = categoria; }
    public String[] getCombustivel(){ return combustivel; }
    public void setCombustivel(String[] combustivel){ this.combustivel = combustivel; }
    public int getCilindros(){ return cilindros; }
    public void setCilindros(int cilindros){ this.cilindros = cilindros; }
    public double getCilindrada(){ return cilindrada; }
    public void setCilindrada(double cilindrada){ this.cilindrada = cilindrada; }
    public String getTransmissao(){ return transmissao; }
    public void setTransmissao(String transmissao){ this.transmissao = transmissao; }
    public String getTracao(){ return tracao; }
    public void setTracao(String tracao){ this.tracao = tracao; }
    public double getConsumoCidade(){ return consumoCidade; }
    public void setConsumoCidade(double consumoCidade){ this.consumoCidade = consumoCidade; }
    public double getConsumoEstrada(){ return consumoEstrada; }
    public void setConsumoEstrada(double consumoEstrada){ this.consumoEstrada = consumoEstrada; }
    public double getCo2(){ return co2; }
    public void setCo2(double co2){ this.co2 = co2; }
    public boolean isTurbo(){ return turbo; }
    public void setTurbo(boolean turbo){ this.turbo = turbo; }
    public Data getDataRegistro(){ return dataRegistro; }
    public void setDataRegistro(Data dataRegistro){ this.dataRegistro = dataRegistro; }

    /**
     * Extrai os dados de uma linha CSV para montar o veiculo.
     * @param s linha completa do arquivo
     * @return veiculo preenchido
     */
    public static Veiculo parseVeic(String s){
        Veiculo v = new Veiculo();
        
        String[] colunas = s.split(",");

        v.setId(Integer.parseInt(colunas[0]));
        v.setMarca(colunas[1]);
        v.setModelo(colunas[2]);
        v.setAno(Integer.parseInt(colunas[3]));
        v.setCategoria(colunas[4]);
        
        v.setCombustivel(colunas[5].split(";"));
        
        if(colunas[6].length() == 0){
            v.setCilindros(0);
        } else {
            v.setCilindros(Integer.parseInt(colunas[6]));
        }

        if(colunas[7].length() == 0){
            v.setCilindrada(0.0);
        } else {
            v.setCilindrada(Double.parseDouble(colunas[7]));
        }

        v.setTransmissao(colunas[8]);
        v.setTracao(colunas[9]);

        if(colunas[10].length() == 0){
            v.setConsumoCidade(0.0);
        } else {
            v.setConsumoCidade(Double.parseDouble(colunas[10]));
        }

        if(colunas[11].length() == 0){
            v.setConsumoEstrada(0.0);
        } else {
            v.setConsumoEstrada(Double.parseDouble(colunas[11]));
        }

        if(colunas[12].length() == 0){
            v.setCo2(0.0);
        } else {
            v.setCo2(Double.parseDouble(colunas[12]));
        }

        v.setTurbo(Boolean.parseBoolean(colunas[13]));
        v.setDataRegistro(Data.parseData(colunas[14]));

        return v;
    }

    /**
     * Formata manualmente um numero decimal com ponto como separador.
     * @param valor numero a ser formatado
     * @param casas numero de casas decimais
     * @return string formatada
     */
    public static String decimal(double valor, int casas){
        long fator = 1;

        for(int i = 0; i < casas; i++){
            fator = fator * 10;
        }

        long total = (long) (valor * fator + 0.5);
        long parteInteira = total / fator;
        long parteDecimal = total % fator;

        String texto = "" + parteDecimal;

        while(texto.length() < casas){
            texto = "0" + texto;
        }

        return parteInteira + "." + texto;
    }

    /**
     * Gera a representacao em string do veiculo para impressao.
     * @return string formatada com todas as informacoes
     */
    public String format(){
        String listaComb = "";
        for(int i = 0; i < combustivel.length; i++){
            listaComb += combustivel[i];
            if(i < combustivel.length - 1){
                listaComb += ",";
            }
        }
        
        return "[" + id + " ## " + marca + " ## " + modelo + " ## " + ano +
               " ## " + categoria + " ## [" + listaComb + "] ## " + cilindros +
               " ## " + decimal(cilindrada, 1) + " ## " + transmissao +
               " ## " + tracao + " ## " + decimal(consumoCidade, 2) +
               " ## " + decimal(consumoEstrada, 2) + " ## " + decimal(co2, 1) +
               " ## " + turbo + " ## " + dataRegistro.format() + "]";
    }
}

/**
 * Classe utilitaria para ler e processar o arquivo CSV.
 */

class LeitorCsv {
    /**
     * Le o arquivo e devolve um vetor com os veiculos instanciados.
     * @param caminho localizacao do CSV
     * @return vetor contendo os objetos Veiculo
     */
    public static Veiculo[] ler(String caminho) throws Exception {
        Veiculo[] veics = new Veiculo[50000]; 
        int n = 0;
        
        Scanner leitor = new Scanner(new java.io.File(caminho));
        
        if(leitor.hasNextLine()){
            leitor.nextLine(); 
        }
        
        while(leitor.hasNextLine()){
            String l = leitor.nextLine();
            if(l.length() > 0){
                veics[n] = Veiculo.parseVeic(l);
                n = n + 1;
            }
        }
        leitor.close();
        
        Veiculo[] resp = new Veiculo[n];
        for(int i = 0; i < n; i++){
            resp[i] = veics[i];
        }
        
        return resp;
    }
}

/**
 * No de uma arvore binaria: guarda um registro e os filhos da esquerda e da
 * direita.
 */
class No {
    public Veiculo veic;
    public No esq;
    public No dir;

    /**
     * Constroi um no folha com o registro informado.
     * @param veic registro guardado no no
     */
    public No(Veiculo veic){
        this.veic = veic;
        this.esq = null;
        this.dir = null;
    }
}

/**
 * Arvore binaria de pesquisa com o modelo como chave.
 */
class Arvore {
    private No raiz;

    /**
     * Cria uma arvore vazia.
     */
    public Arvore(){
        raiz = null;
    }

    /**
     * Insere um registro na arvore. Se o modelo ja estiver nela, nao insere.
     * @param veic registro a ser inserido
     */
    public void inserir(Veiculo veic){
        raiz = inserir(veic, raiz);
    }

    /**
     * Desce pela arvore ate achar o lugar vazio do registro e cria o no ali.
     * @param veic registro a ser inserido
     * @param i no atual
     * @return o no atual, ja com o registro abaixo dele
     */
    private No inserir(Veiculo veic, No i){
        if(i == null){
            i = new No(veic);
        } else if(veic.getModelo().compareTo(i.veic.getModelo()) < 0){
            i.esq = inserir(veic, i.esq);
        } else if(veic.getModelo().compareTo(i.veic.getModelo()) > 0){
            i.dir = inserir(veic, i.dir);
        }

        return i;
    }

    /**
     * Procura um modelo e escreve o caminho feito, comecando pela raiz.
     * @param modelo modelo procurado
     * @return true se achou, false caso contrario
     */
    public boolean pesquisar(String modelo){
        System.out.print("raiz ");
        return pesquisar(modelo, raiz);
    }

    /**
     * Compara o modelo com o no atual e desce para a esquerda ou a direita,
     * escrevendo esq ou dir a cada passo.
     * @param modelo modelo procurado
     * @param i no atual
     * @return true se achou, false caso contrario
     */
    private boolean pesquisar(String modelo, No i){
        boolean resp = false;

        if(i == null){
            resp = false;
        } else if(modelo.compareTo(i.veic.getModelo()) == 0){
            resp = true;
        } else if(modelo.compareTo(i.veic.getModelo()) < 0){
            System.out.print("esq ");
            resp = pesquisar(modelo, i.esq);
        } else {
            System.out.print("dir ");
            resp = pesquisar(modelo, i.dir);
        }

        return resp;
    }

    /**
     * Mostra os registros em ordem: esquerda, no e direita.
     */
    public void caminharCentral(){
        caminharCentral(raiz);
    }

    /**
     * Caminhamento central a partir do no informado.
     * @param i no atual
     */
    private void caminharCentral(No i){
        if(i != null){
            caminharCentral(i.esq);
            System.out.println(i.veic.format());
            caminharCentral(i.dir);
        }
    }
}

/**
 * Questao 5 do TP4: arvore binaria.
 */
public class tp4_05 {

    /**
     * Converte o texto lido em inteiro. Texto vazio ou que nao e numero vale
     * zero (regra 8 do TP1).
     * @param s texto lido
     * @return o numero, ou 0 se o texto for vazio ou nao for numero
     */
    public static int lerInt(String s){
        int resp = 0;
        boolean numero = s.length() > 0;
        int inicio = 0;

        if(numero == true && s.charAt(0) == '-'){
            inicio = 1;

            if(s.length() == 1){
                numero = false;
            }
        }

        for(int i = inicio; i < s.length() && numero == true; i++){
            if(s.charAt(i) < '0' || s.charAt(i) > '9'){
                numero = false;
            }
        }

        if(numero == true){
            resp = Integer.parseInt(s);
        }

        return resp;
    }

    /**
     * Le os ids ate o -1 e insere os veiculos na arvore. Depois le os modelos
     * ate o FIM, pesquisa cada um mostrando o caminho, e no fim mostra a
     * arvore em ordem.
     * @param args argumentos da linha de comando
     */
    public static void main(String[] args) throws Exception {

        Veiculo[] frota = LeitorCsv.ler("/tmp/veiculos.csv");
        Arvore arvore = new Arvore();

        Scanner leitor = new Scanner(System.in);

        while(leitor.hasNextLine() == true){
            String entrada = leitor.nextLine();

            if(entrada.equals("-1") == true){
                break;
            }

            int idPesq = lerInt(entrada);

            for(int i = 0; i < frota.length; i++){
                if(frota[i].getId() == idPesq){
                    arvore.inserir(frota[i]);
                    break;
                }
            }
        }

        while(leitor.hasNextLine() == true){
            String modelo = leitor.nextLine();

            if(modelo.equals("FIM") == true){
                break;
            }

            if(arvore.pesquisar(modelo) == true){
                System.out.println("SIM");
            } else {
                System.out.println("NAO");
            }
        }

        arvore.caminharCentral();

        leitor.close();
    }
}
