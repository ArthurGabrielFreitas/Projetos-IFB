package br.com.prog3.aula1;

import java.util.ArrayList;

public class ArrayList2 {
	public static void main(String[] args) {
		ArrayList listaDeNumeros = new ArrayList();
		
		listaDeNumeros.add(45);
		listaDeNumeros.add(66);
		listaDeNumeros.add(420);
		listaDeNumeros.add(6969);
		
		int soma=0;
		for(int i=0; i<listaDeNumeros.size();i++) {
			soma+=(int)listaDeNumeros.get(i);
		}
		System.out.println(listaDeNumeros+"\nSoma: "+soma+"\nMedia: "+soma/listaDeNumeros.size());
}
}
