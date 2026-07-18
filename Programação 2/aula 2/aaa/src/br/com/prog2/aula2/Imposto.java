package br.com.prog2.aula2;

public class Imposto {

	public static void main(String[] args) {
		Carro carro = new Carro();
		// Classe Carro / Objeto carro / Construtor Carro;
		carro.placa = "UDR0666";
		carro.cor = "Rosa";
		carro.ano = 2018;
		carro.modelo = 2019;
		carro.valor = 69000.00;
		System.out.println(carro.toString());
		System.out.println("IPVA: "+carro.calcularIpva());
	}

}
