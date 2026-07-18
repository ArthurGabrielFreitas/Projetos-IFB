import sys
from collections import deque

from Graph import Graph


class AdjacencyMatrix(Graph):
    def __init__(self, num_vertices):
        super().__init__(num_vertices)
        self.adj_matrix = [[0] * num_vertices for _ in range(num_vertices)]

    def add_edge(self, u, v):
        # A função para adicionar uma aresta ao grafo.
        # Lembre-se de que o grafo não é direcionado, então você deve atualizar
        # apenas a matriz triangular inferior.

        u -= 1
        v -= 1

        if u > v:
            self.adj_matrix[u][v] = 1
        else:
            self.adj_matrix[v][u] = 1

    def get_neighbors(self, vertex):
        if 1 <= vertex <= self.num_vertices:
            neighbors = []
            vertex -= 1  # Ajuste para índice 0-based
            for i in range(self.num_vertices):
                if self.adj_matrix[vertex][i] == 1:
                    neighbors.append(i + 1)  # Convertendo para índice 1-based
            return neighbors
        else:
            return []

    def load_graph_from_file(self, filename):
        try:
            with open(filename, 'r') as file:
                lines = file.readlines()
                num_vertices = int(lines[0])
                self.__init__(num_vertices)  # Reinicializa o grafo com o novo número de vértices
                for line in lines[1:30]:
                    
                    # print(line)
                    u, v = map(int, line.split())
                    self.add_edge(u, v)
        except FileNotFoundError:
            print(f"Arquivo '{filename}' não encontrado.")

    def calculate_degree(self):
        edges = 0
        degrees = []
        for i in range(self.num_vertices):
            aux = sum(self.adj_matrix[i]) + sum(self.adj_matrix[j][i] for j in range(self.num_vertices))
            degrees.append(aux)
            edges += aux
        self.graph_info['degree'] = degrees
        self.num_edges = int(edges / 2)

    def write_graph_to_file(self, filename):
        with open(filename, 'w') as file:
            self.calculate_degree()  # Calcula os graus antes de escrever

            file.write(f"# n = {self.num_vertices}\n")
            file.write(f"# m = {self.num_edges}\n")

            for i in range(self.num_vertices):
                file.write(f"{i + 1} {self.graph_info['degree'][i]}\n")

    def memory_usage(self):
        # Tamanho de um inteiro em bytes (considerando sistema de 64 bits)
        int_size = sys.getsizeof(0)

        # Tamanho da matriz de adjacência em bytes
        matrix_size = self.num_vertices * self.num_vertices * int_size

        # Tamanho dos arrays adicionais (visited, parent, level) em bytes
        array_size = self.num_vertices * int_size * 3

        # Tamanho total em bytes
        total_size = matrix_size + array_size

        return total_size

    def print_adj_matrix(self):
        # Função para imprimir a matriz de adjacência
        for row in self.adj_matrix:
            print(' '.join(map(str, row)))


# Exemplo de uso:
if __name__ == "__main__":
    my_graph = AdjacencyMatrix(0)  # Inicializa com 0 vértices

    # Carrega o grafo a partir de um arquivo
    my_graph.load_graph_from_file('as_graph.txt')

    # Imprime a matriz de adjacência
    # my_graph.print_adj_matrix()

    my_graph.write_graph_to_file('resultado_matriz.txt')
    
    memory_used = my_graph.memory_usage()
    print(f"Memória utilizada pela matriz de adjacência: {memory_used} bytes")
