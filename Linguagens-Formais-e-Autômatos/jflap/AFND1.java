public class AFND1 {
    public static boolean reconhecer(String palavra) {
        int estado = 0;

        for (char caractere : palavra.toCharArray()) {
            if (estado == 0) {
                if (caractere == 'a') {
                    estado = 1;
                }
            } else if (estado == 1) {
                if (caractere == 'c') {
                    estado = 2;
                } else if (caractere == 'a') {
                    estado = 1;
                } else {
                    estado = 0;
                }
            } else if (estado == 2) {
                if (caractere == 'c') {
                    estado = 3;
                } else if (caractere == 'b' || caractere == 'a') {
                    estado = 2;
                } else {
                    estado = 0;
                }
            } else if (estado == 3) {
                if (caractere == 'a') {
                    estado = 4;
                } else if (caractere == 'c') {
                    estado = 3;
                } else {
                    estado = 0;
                }
            } else if (estado == 4) {
                if (caractere == 'b') {
                    estado = 5;
                } else if (caractere == 'c') {
                    estado = 3;
                } else {
                    estado = 0;
                }
            } else if (estado == 5) {
                if (caractere == 'a') {
                    estado = 6;
                } else if (caractere == 'c') {
                    estado = 3;
                } else {
                    estado = 0;
                }
            }
        }

        return estado == 6;
    }

    public static void main(String[] args) {
        String palavra = "acccbacbaabc";
        if (reconhecer(palavra)) {
            System.out.println("A palavra pertence à linguagem L.");
        } else {
            System.out.println("A palavra não pertence à linguagem L.");
        }

    }

}
