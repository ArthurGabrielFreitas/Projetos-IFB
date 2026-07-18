public class ExercícioGramática {
    public static boolean VerificaPalavra(String palavra) {
        int length = palavra.length();
        int i = 0;
        if (length % 2 == 1) { // Se o tamanho da palavra for ímpar, retorna falso
            return false;
        } else {
            for (; i < length / 2; i++) {
                if (palavra.charAt(i) != 'a' && palavra.charAt(i) != 'b') { // Se a palavra tiver símbolos além do
                                                                            // alfabeto definido, retorna falso

                    return false;
                } else if (palavra.charAt(i) != palavra.charAt(length / 2 + i)) { // Compara os símbolos da primeira
                                                                                  // metade da palavra com os da segunda
                                                                                  // metade
                    return false;
                }
            }
        }
        return true;
    }

    public static void main(String[] args) {
        String palavra = "baba";
        if (VerificaPalavra(palavra)) {
            System.out.println("A palavra pertence à linguagem {ww | w é palavra de {a,b}*}.");
        } else {
            System.out.println("A palavra não pertence à linguagem {ww | w é palavra de {a, b}*}.");
        }
    }

}
