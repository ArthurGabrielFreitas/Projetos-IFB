package br.com.prog2.aula2;

public class Divida {
	Double valorDaDivida;
	Data dataDaDivida;
	
	public double calcularValorAPagar(int diasDeAtraso) {
		return valorDaDivida*diasDeAtraso*1.003;
	}
}
