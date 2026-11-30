/**
 * Nome: Joao Augusto Moreira Cunha
 * Materia: AEDS II - PUC Minas
 * lab_hash
 */

import java.util.Scanner;

/**
 * Tabela hash com area de reserva. As posicoes de 0 a m-1 sao a tabela e as
 * de m a m+r-1 sao a reserva, usada nas colisoes.
 */
class TabelaHashComReserva {
    private String[] tabela;
    private int m;
    private int r;
    private int nr;

    /**
     * Cria a tabela vazia, com a tabela e a reserva no mesmo arranjo.
     * @param m tamanho da tabela
     * @param r tamanho da area de reserva
     */
    public TabelaHashComReserva(int m, int r){
        this.m = m;
        this.r = r;
        this.nr = 0;
        this.tabela = new String[m + r];

        for(int i = 0; i < m + r; i++){
            tabela[i] = null;
        }
    }

    /**
     * Funcao hash: soma dos codigos ASCII da chave mod m.
     * @param chave nome do pais
     * @return posicao da chave na tabela
     */
    private int hash(String chave){
        int soma = 0;

        for(int i = 0; i < chave.length(); i++){
            soma = soma + chave.charAt(i);
        }

        return soma % m;
    }

    /**
     * Diz se a posicao esta livre.
     * @param pos posicao consultada
     * @return true se esta livre, false se esta ocupada
     */
    private boolean isPosicaoLivre(int pos){
        boolean resp = false;

        if(tabela[pos] == null){
            resp = true;
        }

        return resp;
    }

    /**
     * Insere a chave na posicao do hash ou, se ela estiver ocupada, na
     * proxima posicao livre da reserva.
     * @param chave nome do pais
     * @throws Exception se a chave ja existir ou se a reserva estiver cheia
     */
    public void inserir(String chave) throws Exception {
        if(pesquisar(chave) != null){
            throw new Exception("Erro: insercao duplicada");
        }

        int pos = hash(chave);

        if(isPosicaoLivre(pos) == true){
            tabela[pos] = chave;
        } else if(nr < r){
            tabela[m + nr] = chave;
            nr++;
        } else {
            throw new Exception("Erro: overflow da area de reserva");
        }
    }

    /**
     * Procura a chave na posicao do hash e, se nao estiver la, na reserva.
     * @param chave nome do pais
     * @return a chave achada, ou null
     */
    public String pesquisar(String chave){
        String resp = null;
        int pos = hash(chave);

        if(isPosicaoLivre(pos) == false && tabela[pos].equals(chave) == true){
            resp = tabela[pos];
        } else {
            for(int i = 0; i < nr && resp == null; i++){
                if(tabela[m + i].equals(chave) == true){
                    resp = tabela[m + i];
                }
            }
        }

        return resp;
    }

    /**
     * Tira o elemento de indice i da reserva e puxa os seguintes uma posicao.
     * @param i indice dentro da reserva (de 0 a nr-1)
     */
    private void tirarDaReserva(int i){
        for(int j = i; j < nr - 1; j++){
            tabela[m + j] = tabela[m + j + 1];
        }

        nr--;
        tabela[m + nr] = null;
    }

    /**
     * Remove a chave. Se ela estava na tabela, o primeiro da reserva com o
     * mesmo hash sobe para a posicao liberada.
     * @param chave nome do pais
     * @return a chave removida, ou null se ela nao existir
     */
    public String remover(String chave){
        String resp = null;
        int pos = hash(chave);

        if(isPosicaoLivre(pos) == false && tabela[pos].equals(chave) == true){
            resp = tabela[pos];
            tabela[pos] = null;

            // procura na reserva alguem que tenha caido nessa posicao
            int achou = -1;
            for(int i = 0; i < nr && achou == -1; i++){
                if(hash(tabela[m + i]) == pos){
                    achou = i;
                }
            }

            if(achou != -1){
                tabela[pos] = tabela[m + achou];
                tirarDaReserva(achou);
            }
        } else {
            for(int i = 0; i < nr && resp == null; i++){
                if(tabela[m + i].equals(chave) == true){
                    resp = tabela[m + i];
                    tirarDaReserva(i);
                }
            }
        }

        return resp;
    }

    /**
     * Mostra cada posicao com o indice, a area e o pais (— se estiver vazia).
     */
    public void mostrar(){
        for(int i = 0; i < m + r; i++){
            String area = "Principal";
            String conteudo = "—";

            if(i >= m){
                area = "Reserva";
            }

            if(isPosicaoLivre(i) == false){
                conteudo = tabela[i];
            }

            System.out.println(i + " " + area + " " + conteudo);
        }
    }
}

/**
 * Lab Hash: tabela hash com area de reserva.
 */
public class lab_hash {

    /**
     * Pega o nome do pais: tudo o que vem depois do comando, sem os espacos
     * do comeco. O nome pode ter espaco (Estados Unidos).
     * @param l linha lida
     * @return nome do pais
     */
    public static String lerNome(String l){
        String resp = "";
        int i = 1;

        while(i < l.length() && l.charAt(i) == ' '){
            i++;
        }

        while(i < l.length()){
            resp = resp + l.charAt(i);
            i++;
        }

        return resp;
    }

    /**
     * Le os comandos ate o fim da entrada: I insere, P pesquisa, R remove e
     * M mostra a tabela.
     * @param args argumentos da linha de comando
     */
    public static void main(String[] args){
        TabelaHashComReserva t = new TabelaHashComReserva(11, 3);
        Scanner leitor = new Scanner(System.in);

        while(leitor.hasNextLine() == true){
            String l = leitor.nextLine();

            if(l.length() > 0){
                char comando = l.charAt(0);
                String nome = lerNome(l);

                if(comando == 'I'){
                    try {
                        t.inserir(nome);
                    } catch(Exception e){
                        System.out.println("Erro");
                    }
                } else if(comando == 'P'){
                    if(t.pesquisar(nome) != null){
                        System.out.println("Sim");
                    } else {
                        System.out.println("Nao");
                    }
                } else if(comando == 'R'){
                    if(t.remover(nome) == null){
                        System.out.println("Erro");
                    }
                } else if(comando == 'M'){
                    t.mostrar();
                }
            }
        }

        leitor.close();
    }
}
