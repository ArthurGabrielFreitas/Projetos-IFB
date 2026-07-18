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
                for line in lines[1:]:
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

    def dfs(self, start_vertex, output_filename):
        def dfs_visit(vertex, visited, parent, level):
            visited[vertex] = True
            level[vertex] = level[parent] + 1
            for neighbor in range(self.num_vertices):
                if self.adj_matrix[vertex][neighbor] == 1 and not visited[neighbor]:
                    parent[neighbor] = vertex
                    dfs_visit(neighbor, visited, parent, level)

        start_vertex -= 1  # Ajuste para índice 0-based
        visited = [False] * self.num_vertices
        parent = [-1] * self.num_vertices
        level = [0] * self.num_vertices

        dfs_visit(start_vertex, visited, parent, level)

    def bfs(self, start_vertex, end_vertex, output_filename):
        start_vertex -= 1  # Ajuste para índice 0-based
        end_vertex -= 1

        visited = [False] * self.num_vertices
        parent = [-1] * self.num_vertices
        level = [-1] * self.num_vertices
        queue = deque()

        visited[start_vertex] = True
        queue.append(start_vertex)
        level[start_vertex] = 0

        while queue:
            current_vertex = queue.popleft()
            print(current_vertex)
            for neighbor in range(self.num_vertices):
                print(neighbor)
                if self.adj_matrix[current_vertex][neighbor] == 1 and not visited[neighbor]:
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

    def write_graph_to_file(self, filename):
        with open(filename, 'w') as file:
            self.calculate_degree()  # Calcula os graus antes de escrever

            file.write(f"# n = {self.num_vertices}\n")
            file.write(f"# m = {self.num_edges}\n")

            for i in range(self.num_vertices):
                file.write(f"{i + 1} {self.graph_info['degree'][i]}\n")

    def print_adj_matrix(self):
        # Função para imprimir a matriz de adjacência
        for row in self.adj_matrix:
            print(' '.join(map(str, row)))
