class Graph:
    def __init__(self, num_vertices):
        self.num_vertices = num_vertices
        self.num_edges = 0
        self.graph_info = {}

    def add_edge(self, u, v):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def add_weighted_edge(self, u, v, weight):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def load_graph_from_file(self, filename):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def write_graph_to_file(self, filename):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def calculate_degree(self):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def bfs(self, start_vertex, end_vertex, output_filename):
        raise NotImplementedError("Método a ser implementado nas classes filhas")
