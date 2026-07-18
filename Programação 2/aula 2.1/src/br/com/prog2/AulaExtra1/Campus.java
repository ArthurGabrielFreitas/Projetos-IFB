package br.com.prog2.AulaExtra1;

public class Campus {

	public static void main(String[] args) {
		Laboratorio l1 = new Laboratorio();
		l1.codigo = 123;
		l1.localizacao = "Bloco B, primeiro andar";
		l1.capacidade = 40;
		double tempoDeUso = l1.calcularTempoDeUso(10,11);
		System.out.println(l1);
		System.out.println("Tempo de uso: "+tempoDeUso+"h");
	}

}
