package br.com.prog2.aula2;

public class Aluno {
	Integer matricula;
	String nome;
	String endereco;
	String cidade;
	String uf;
	public Aluno() {}
	public Aluno(int matricula) {
		this.matricula = matricula;
	}
	public Aluno(int matricula, String nome) {
		this.matricula = matricula;
		this.nome = nome;
	}
	public Aluno(int matricula, String nome, String endereco) {
		this.matricula = matricula;
		this.nome = nome;
		this.endereco = endereco;
	}
}
