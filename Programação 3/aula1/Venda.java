package br.com.prog3.aula1;

import java.util.ArrayList;

public class Venda {
	public static void main(String[] args) {
		Celular c1 = new Celular();
		Celular c2 = new Celular();
		Celular c3 = new Celular();
		
		c1.setSerial(420l);
		c1.setDescricao("samsung j1.6");
		c1.setValor(850.00);
		
		c2.setSerial(6699l);
		c2.setDescricao("iphone x");
		c2.setValor(100000.00);
		
		c3.setSerial(84l);
		c3.setDescricao("um celular aí");
		c3.setValor(299.11);
		
		ArrayList<Celular> ListaCelular = new ArrayList<Celular>(); //aceita apenas objeto Celular
		ListaCelular.add(c1);
		ListaCelular.add(c2);
		ListaCelular.add(c3);
		
		System.out.println("lista de compra:");
		for(Celular c : ListaCelular) { //for each
			System.out.println("Serial: "+c.getSerial()+"\nDescrição: "+c.getDescricao()+"\nValor: "+c.getValor());
		}
	}
}
