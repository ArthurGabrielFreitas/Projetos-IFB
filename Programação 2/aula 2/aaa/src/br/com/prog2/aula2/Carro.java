package br.com.prog2.aula2;

public class Carro {
	String placa;
	String cor;
	Integer ano;
	Integer modelo;
	Double valor;
	
	public double calcularIpva() {
		return this.valor*0.035;
	}
	public String toString() {
		return "Placa: "+placa+"\nCor: "+cor+"\nAno: "+ano+"\nModelo: "
	+modelo+"\nValor: "+valor;
	}
}
