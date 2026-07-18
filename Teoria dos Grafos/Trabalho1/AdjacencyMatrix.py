from Graph import Graph
import sys
import time
from collections import deque


def measure_bfs_time(graph_filename, start_vertex, end_vertex) -> float:
    start_time = time.time()

    graph = AdjacencyMatrix(0)

    graph.load_graph_from_file(graph_filename)

    x = graph_filename.rfind("/")
    y = graph_filename.rfind(".")
    graph_name = graph_filename[x + 1:y]

    graph.bfs(start_vertex, end_vertex, f"{graph_name}_saida_bfs_lista.txt")

    memory_used = graph.memory_usage()
    print(f"Memória utilizada pela matriz de adjacência: {memory_used} bytes")

    end_time = time.time()

    execution_time = end_time - start_time
    return execution_time


class AdjacencyMatrix(Graph):
    def __init__(self, num_vertices):
        super().__init__(num_vertices)
        self.graph = [[False] * num_vertices for _ in range(num_vertices)]

    def load_graph_from_file(self, filename):
        try:
            with open(filename, 'r') as file:
                num_vertices = int(file.readline().strip())
                self.__init__(num_vertices)  # Reinicializa o grafo com o novo número de vértices
                for line in file:
                    u, v = map(int, line.strip().split())
                    self.add_edge(u - 1, v - 1)  # Ajuste para índice 0-based
        except FileNotFoundError:
            print(f"Arquivo '{filename}' não encontrado.")

    def add_edge(self, u, v):
        if u > v:
            self.graph[u][v] = True
        else:
            self.graph[v][u] = True
        self.num_edges += 1

    def calculate_degree(self):
        degrees = []
        edges = 0
        max_degree_vertex = -1
        max_degree = -1
        min_degree_vertex = float('inf')
        min_degree = float('inf')

        for i in range(self.num_vertices):
            aux = sum(self.graph[i]) + sum(self.graph[j][i] for j in range(self.num_vertices))
            degrees.append(aux)
            edges += aux

            if aux > max_degree:
                max_degree = aux
                max_degree_vertex = i

            if aux < min_degree:
                min_degree = aux
                min_degree_vertex = i

        self.graph_info['degree'] = degrees
        self.num_edges = int(edges / 2)

        return [max_degree_vertex + 1, max_degree, min_degree_vertex + 1, min_degree]

    def bfs(self, start_vertex, end_vertex, output_filename):
        start_vertex -= 1  # Ajuste para índice 0-based
        end_vertex -= 1

        visited = [False] * self.num_vertices
        parent = [-1] * self.num_vertices
        level = [None] * self.num_vertices
        queue = deque()

        visited[start_vertex] = True
        queue.append(start_vertex)
        level[start_vertex] = 0
        while queue:
            current_vertex = queue.popleft()

            # A matriz é diagonal. Ou seja, quando o índice da coluna for maior que o da linha,
            # a aresta só será computada na linha da coluna, para evitar computar o mesmo valor duas vezes.
            # Por isso, é necessário ajustar os índices para que a aresta seja verificada no índice maior.
            for neighbor in range(self.num_vertices):
                u = neighbor
                v = current_vertex
                if current_vertex > neighbor:
                    u = current_vertex
                    v = neighbor
                # print(u,v)
                # print(f'aresta {u+1}{v+1}: {self.adj_matrix[u][v]}')
                if self.graph[u][v] and not visited[neighbor]:
                    visited[neighbor] = True
                    parent[neighbor] = current_vertex
                    level[neighbor] = level[current_vertex] + 1
                    queue.append(neighbor)
                    if neighbor == end_vertex:
                        # Se o vértice final for encontrado, interrompe a busca
                        break

        if parent[end_vertex] == -1:
            # Caminho impossível
            with open(output_filename, 'w') as file:
                file.write("Caminho impossível\n")
                print("Caminho impossível\n")
        else:
            # Construir a árvore do início ao final
            tree_path = []
            current_vertex = end_vertex
            while current_vertex != -1:
                tree_path.insert(0, current_vertex)
                current_vertex = parent[current_vertex]

            with open(output_filename, 'w') as file:
                for vertex in tree_path:
                    file.write(
                        f"Vertex {vertex + 1}, Parent: {parent[vertex] + 1 if parent[vertex] != -1 else -1}, Level: {level[vertex]}\n")
                print(f"Caminho encontrado! Salvo em {output_filename}\n")

            # Gerar arquivo com as arestas do grafo
            # with open("grafo-arestas.txt", 'w') as file:
            #     for i in range(self.num_vertices):
            #         for j in range(self.num_vertices):
            #             file.write(f'{self.adj_matrix[i][j]}\t')
            #         file.write('\n')
            #     for k in range(self.num_vertices):
            #         file.write(f"{k+1}\t\t")

    def memory_usage(self):
        # Tamanho de um booleano em bytes
        bool_size = sys.getsizeof(False)

        # Tamanho da matriz de adjacência em bytes
        matrix_size = self.num_vertices * self.num_vertices * bool_size

        # Tamanho dos arrays adicionais (visited, parent, level) em bytes
        array_size = self.num_vertices * bool_size * 3

        # Tamanho total em bytes
        total_size = matrix_size + array_size

        return total_size


# Exemplo de uso:
# graph = AdjacencyMatrix(0)
# graph.load_graph_from_file("Trab1/grafo.txt")
# max_min_degree = graph.calculate_degree()
# print(f"Quantidade de vértices: {graph.num_edges}")
# print(f"Vértice de maior grau: {max_min_degree[0]}\nMaior grau: {max_min_degree[1]}")
# print(f"Vértice de menor grau: {max_min_degree[2]}\nMenor grau: {max_min_degree[3]}")
# memory_used = graph.memory_usage()
# print(f"Memória utilizada pela matriz de adjacência: {memory_used} bytes")
# graph.bfs(1, 9, "saida_bfs_matriz.txt")  # Inicial (raiz) e final (folha) informados

# Exemplo de uso para calcular o tempo:
matrix_execution_time = measure_bfs_time("Trab1/collaboration_graph.txt", 1, 9)
print(f"Tempo de execução para AdjacencyMatrix: {matrix_execution_time} segundos")
