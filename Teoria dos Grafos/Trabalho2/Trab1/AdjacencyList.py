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
        self.graph_info['degree'] = degrees
        self.num_vertices = len(degrees)
        self.num_edges = int(edges / 2)

    def dfs(self, start_vertex, output_filename):
        def dfs_visit(vertex, parent, level):
            visited[vertex] = True
            level[vertex] = level[parent] + 1
            for neighbor in self.graph.get(vertex, []):
                if not visited[neighbor]:
                    parent[neighbor] = vertex
                    dfs_visit(neighbor, parent, level)

        start_vertex = start_vertex  # Não é necessário ajuste para índice 0-based
        visited = [False] * self.num_vertices
        parent = [-1] * self.num_vertices
        level = [0] * self.num_vertices

        dfs_visit(start_vertex, parent, level)

        with open(output_filename, 'w') as file:
            for vertex, p, lv in zip(range(1, self.num_vertices + 1), parent, level):
                file.write(f"Vertex {vertex}, Parent: {p if p != -1 else -1}, Level: {lv}\n")


    def bfs(self, start_vertex, output_filename):
        visited = [False] * self.num_vertices
        parent = [-1] * self.num_vertices
        level = [None] * self.num_vertices
        queue = deque()

        visited[start_vertex] = True
        queue.append(start_vertex)
        level[start_vertex] = 0

        while queue:
            current_vertex = queue.popleft()

            for neighbor in self.graph.get(current_vertex, []):
                if not visited[neighbor]:
                    visited[neighbor] = True
                    parent[neighbor] = current_vertex
                    level[neighbor] = level[current_vertex] + 1
                    queue.append(neighbor)

        with open(output_filename, 'w') as file:
            for vertex, p, lv in zip(range(1, self.num_vertices + 1), parent, level):
                file.write(f"Vertex {vertex}, Parent: {p if p != -1 else -1}, Level: {lv}\n")

    def write_graph_to_file(self, filename):
        with open(filename, 'w') as file:
            self.calculate_degree()  # Calcula os graus antes de escrever

            file.write(f"# n = {self.num_vertices}\n")
            file.write(f"# m = {self.num_edges}\n")

            sorted_vertices = sorted(self.graph.keys())  # Lista ordenada das chaves
            # for vertex, degree in sorted_vertices:
            #     print(f"v {vertex}, d {degree}\n")
            #     file.write(f"{vertex} {self.graph_info['degree'][vertex - 1]}\n")
            for vertex in sorted_vertices:
                degree = self.graph_info['degree'][vertex - 1]
                file.write(f"{vertex} {degree}\n")

    def print_adjacency_list(self):
        for vertex, neighbors in self.graph.items():
            print(f"Vértice {vertex}: {', '.join(map(str, neighbors))}")


# Exemplo de uso:
if __name__ == "__main__":
    # my_graph = AdjacencyList()
    #
    # # Carrega o grafo a partir de um arquivo
    # my_graph.load_graph_from_file('grafo.txt')
    #
    # # Imprime a lista de adjacência
    # # my_graph.print_adjacency_list()
    #
    # my_graph.write_graph_to_file('resultado_lista.txt')

    graph = AdjacencyList()
    graph.load_graph_from_file("grafo.txt")
    graph.bfs(1, "saida_bfs.txt")
    graph.dfs(1, "saida_dfs.txt")
