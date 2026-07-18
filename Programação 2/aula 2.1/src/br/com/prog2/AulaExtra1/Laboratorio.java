package br.com.prog2.AulaExtra1;

public class Laboratorio {
	Integer codigo;
	String localizacao;
	Integer capacidade;
	
	public Laboratorio() {} //Construtor padrão explícito
	
	public Laboratorio(int codigo) {
		this.codigo = codigo;
	}
	
	public double calcularTempoDeUso(double inicio, double fim) {
	return fim - inicio;
	}
	
	public String toString() {
		return "Código: "+codigo+"\nLocalização: "+localizacao+"\nCapacidade: "+capacidade;
	}
}
