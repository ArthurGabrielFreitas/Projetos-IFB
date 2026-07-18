public class GramaticaRecognizer {
    // Variáveis para manter o estado do reconhecimento
    private String input;
    private int currentIndex;

    public GramaticaRecognizer(String input) {
        this.input = input;
        this.currentIndex = 0;
    }

    // Função principal de reconhecimento
    public boolean reconhecer() {
        try {
            S();
            return currentIndex == input.length();
        } catch (Exception e) {
            return false; // O reconhecimento falhou
        }
    }

    // Funções correspondentes às regras da gramática
    private void S() {
        X();
        Y();
    }

    private void X() {
        if (currentIndex < input.length() && input.charAt(currentIndex) == 'a') {
            currentIndex++;
            A();
        } else if (currentIndex < input.length() && input.charAt(currentIndex) == 'b') {
            currentIndex++;
            B();
        } else {
            F();
        }
    }

    private void Y() {
        if (currentIndex < input.length() && input.charAt(currentIndex) == 'a') {
            currentIndex++;
            A();
        } else {
            B();
        }
    }

    private void A() {
        if (currentIndex < input.length() && input.charAt(currentIndex) == 'a') {
            currentIndex++;
            A();
        } else {
            currentIndex--; // Desfaz o último caractere, pois não corresponde a 'a'
        }
    }

    private void B() {
        if (currentIndex < input.length() && input.charAt(currentIndex) == 'b') {
            currentIndex++;
            B();
        } else {
            currentIndex--; // Desfaz o último caractere, pois não corresponde a 'b'
        }
    }

    private void F() {
        if (currentIndex < input.length() && input.charAt(currentIndex) == 'a') {
            currentIndex++;
            F();
        } else {
            currentIndex--; // Desfaz o último caractere, pois não corresponde a 'a'
        }
    }

    public static void main(String[] args) {
        String input = "aabbaabbaa";
        GramaticaRecognizer recognizer = new GramaticaRecognizer(input);

        if (recognizer.reconhecer()) {
            System.out.println("A palavra pertence à gramática.");
        } else {
            System.out.println("A palavra não pertence à gramática.");
        }
    }
}
