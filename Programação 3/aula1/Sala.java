package br.com.prog3.aula1;

import java.util.ArrayList;

public class Sala {

	public static void main(String[] args) {
		Aluno a1 = new Aluno();
		Aluno a2 = new Aluno();
		Aluno a3 = new Aluno();
		Aluno a4 = new Aluno();
		
		a1.setMatricula(123);
		a1.setNome("foof");
		
		a2.setMatricula(456);
		a2.setNome("qwerty");
		
		a3.setMatricula(789);
		a3.setNome("praarp");
		
		a4.setMatricula(741);
		a4.setNome("dragon ball SUS");
		
		ArrayList<Aluno> listaAlunos = new ArrayList<Aluno>();
		
		listaAlunos.add(a1);
		listaAlunos.add(a2);
		listaAlunos.add(a3);
		listaAlunos.add(a4);
		
		for(Aluno a : listaAlunos) {
			System.out.println("Matrícula: "+a.getMatricula()+"\nNome: "+a.getNome());
		}
	}

}
