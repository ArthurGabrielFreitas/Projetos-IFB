import sys
from collections import deque

from Graph import Graph


class AdjacencyList(Graph):
    def __init__(self):
        super().__init__(0)
        self.graph = {}

    def add_edge(self, u, v):
        if u in self.graph:
            self.graph[u].append(v)
        else:
            self.graph[u] = [v]

        if v in self.graph:
            self.graph[v].append(u)
        else:
            self.graph[v] = [u]

    def get_neighbors(self, vertex):
        if 1 <= vertex <= self.num_vertices:
            return self.graph.get(vertex, [])
        else:
            return []

    def load_graph_from_file(self, filename):
        try:
            with open(filename, 'r') as file:
                lines = file.readlines()
                for line in lines[1:]:
                    u, v = map(int, line.split())
                    self.add_edge(u, v)
        except FileNotFoundError:
            print(f"Arquivo '{filename}' não encontrado.")

    def calculate_degree(self):
        sorted_vertices = sorted(self.graph.keys())
        degrees = []
        edges = 0
        for vertex in sorted_vertices:
            aux = len(self.graph[vertex])
            degrees.append(aux)
            edges += aux
            # if aux > self.max_degree_vertex:
            #     self.max_degree_vertex = aux
            # if aux < self.min_degree_vertex:
            #     print(self.min_degree_vertex)
            #     self.min_degree_vertex = aux
            # ERRADO
        self.graph_info['degree'] = degrees
        self.num_vertices = len(degrees)
        self.num_edges = int(edges / 2)

    def write_graph_to_file(self, filename):
        with open(filename, 'w') as file:
            self.calculate_degree()  # Calcula os graus antes de escrever

            file.write(f"# n = {self.num_vertices}\n")
            file.write(f"# m = {self.num_edges}\n")
            file.write(f"Vértice de maior grau = {self.max_degree_vertex}\n")
            file.write(f"Vértice de menor grau = {self.min_degree_vertex}\n")

            sorted_vertices = sorted(self.graph.keys())  # Lista ordenada das chaves
            # for vertex, degree in sorted_vertices:
            #     print(f"v {vertex}, d {degree}\n")
            #     file.write(f"{vertex} {self.graph_info['degree'][vertex - 1]}\n")
            for vertex in sorted_vertices:
                degree = self.graph_info['degree'][vertex - 1]
                file.write(f"{vertex} {degree}\n")
    
    def memory_usage(self):
        # Tamanho de um inteiro em bytes (considerando sistema de 64 bits)
        int_size = sys.getsizeof(0)

        # Tamanho da lista de adjacência em bytes
        list_size = sum(sys.getsizeof(vertex) + sys.getsizeof(neighbors) for vertex, neighbors in self.graph.items())

        # Tamanho dos arrays adicionais (visited, parent, level) em bytes
        array_size = self.num_vertices * int_size * 3

        # Tamanho total em bytes
        total_size = list_size + array_size

        return total_size


    def print_adjacency_list(self):
        for vertex, neighbors in self.graph.items():
            print(f"Vértice {vertex}: {', '.join(map(str, neighbors))}")


# Exemplo de uso:
if __name__ == "__main__":
    my_graph = AdjacencyList()

    # Carrega o grafo a partir de um arquivo
    my_graph.load_graph_from_file('as_graph.txt')

    # Imprime a lista de adjacência
    # my_graph.print_adjacency_list()

    my_graph.write_graph_to_file('resultado_lista.txt')

    memory_used = my_graph.memory_usage()
    print(f"Memória utilizada pela lista de adjacência: {memory_used} bytes")