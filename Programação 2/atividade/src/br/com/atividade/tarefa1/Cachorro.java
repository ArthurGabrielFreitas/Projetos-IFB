package br.com.atividade.tarefa1;

public class Cachorro {
	String nome;
	String cor;
	String raca;
	public Cachorro(String nome){
		this.nome = nome;
	}
	public String comunicar() {
		return "Au! Au!";
	}
	public String toString() {
		return "Nome: "+nome+"\nCor: "+cor+"\nRaça: "+raca;
	}
	
}
