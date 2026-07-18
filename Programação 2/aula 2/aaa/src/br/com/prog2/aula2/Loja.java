package br.com.prog2.aula2;

public class Loja {

	public static void main(String[] args) {
		Divida divida1;
		Divida divida2;
		divida1 = new Divida();
		divida2 = new Divida();
		
		Divida divida3 = new Divida();
		
		divida1.valorDaDivida = 1200.00;
		Data dataDaDivida1 = new Data (8,3,2019);
		divida1.dataDaDivida = dataDaDivida1;
		
		
		divida2.valorDaDivida = 12567.02;
		divida2.dataDaDivida = new Data (9,4,2010);
		
		
		divida3.valorDaDivida = 123.09;
		divida3.dataDaDivida = new Data (5,12,2005);
		
		
		System.out.println("Valor da dívida 1: "+divida1.valorDaDivida);
		System.out.println("Data da dívida 1: "+divida1.dataDaDivida);
		System.out.println("Valor a pagar da dívida 1: "+divida1.calcularValorAPagar(5));
		
		
		System.out.println("Valor da dívida 2 com juros: "+divida2.valorDaDivida);
		System.out.println("Data da dívida 2: "+divida2.dataDaDivida);
		System.out.println("Valor a pagar da dívida 2: "+divida2.calcularValorAPagar(54));
		
		
		System.out.println("Valor da dívida 3: "+divida3.valorDaDivida);
		System.out.println("Data da dívida 3: "+divida3.dataDaDivida);
		System.out.println("Valor a pagar da dívida 3: "+divida3.calcularValorAPagar(12));
	}

}
