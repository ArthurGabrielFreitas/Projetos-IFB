public class Analisador_Lexico {
    private static int index;
    private static String input;

    public static boolean reconhecer(String palavra) {
        input = palavra;
        index = 0;
        try {
            S();
            return index == input.length();
        } catch (Exception e) {
            return false;
        }
    }

    private static void S() {
        X();
        Y();
    }

    private static void X() {
        if (index < input.length() && input.charAt(index) == 'a') {
            index++;
            A();
        } else if (index < input.length() && input.charAt(index) == 'b') {
            index++;
            B();
        } else {
            F();
        }
    }

    private static void Y() {
        if (index < input.length() && (input.charAt(index) == 'a' || input.charAt(index) == 'b')) {
            index++;
        }
    }

    private static void A() {
        if (index < input.length() && input.charAt(index) == 'a') {
            index++;
            A();
        } else if (index < input.length() && input.charAt(index) == 'b') {
            index++;
            B();
        } else if (index < input.length() && input.charAt(index) == 'Y') {
            index++;
            Y();
        } else {
            throw new RuntimeException("Erro de sintaxe");
        }
    }

    private static void B() {
        if (index < input.length() && input.charAt(index) == 'a') {
            index++;
            A();
        } else if (index < input.length() && input.charAt(index) == 'b') {
            index++;
            B();
        } else if (index < input.length() && input.charAt(index) == 'Y') {
            index++;
            Y();
        } else {
            throw new RuntimeException("Erro de sintaxe");
        }
    }

    private static void F() {
        if (index < input.length() && input.charAt(index) == 'a') {
            index++;
            F();
        } else if (index < input.length() && input.charAt(index) == 'b') {
            index++;
            F();
        } else if (index < input.length() && input.charAt(index) == 'Y') {
            index++;
        }
    }

    public static void main(String[] args) {
        String palavra = "baba";
        if (reconhecer(palavra)) {
            System.out.println("A palavra pertence à gramática G.");
        } else {
            System.out.println("A palavra não pertence à gramática G.");
        }
    }
}
