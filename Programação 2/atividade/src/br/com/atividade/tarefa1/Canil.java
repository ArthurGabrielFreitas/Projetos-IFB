package br.com.atividade.tarefa1;

public class Canil {

	public static void main(String[] args) {
		
		Cachorro c1 = new Cachorro("Scooby-doo");
		c1.cor = "Marrom";
		c1.raca = "Dougue Alemão";
		
		Cachorro c2 = new Cachorro("101");
		c2.cor = "Preto e Branco";
		c2.raca = "Dalmata";
		
		String fala1 = c1.comunicar();
		System.out.println(c1+"\n"+fala1);
		
		String fala2 = c2.comunicar();
		System.out.println(c2+"\n"+fala2);
	}

}
