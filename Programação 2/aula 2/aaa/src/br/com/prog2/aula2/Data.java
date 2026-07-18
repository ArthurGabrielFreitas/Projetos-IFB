package br.com.prog2.aula2;

public class Data {
	int dia;
	int mes;
	int ano;
	public Data(int dia, int mes, int ano) {//Construtor
		this.dia=dia;
		this.mes=mes;
		this.ano=ano;
	}
	public String toString() {
		return dia+"/"+mes+"/"+ano;
	}
}
