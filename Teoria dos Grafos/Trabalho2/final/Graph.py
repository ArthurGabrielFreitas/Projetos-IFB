class Graph:
    def __init__(self, num_vertices):
        self.num_vertices = num_vertices
        self.num_edges = 0
        self.graph_info = {}
        self.max_degree_vertex = -1
        self.min_degree_vertex = float('inf')

    def add_edge(self, u, v):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def load_graph_from_file(self, filename):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def write_graph_to_file(self, filename):
        raise NotImplementedError("Método a ser implementado nas classes filhas")

    def calculate_degree(self):
        raise NotImplementedError("Método a ser implementado nas classes filhas")
