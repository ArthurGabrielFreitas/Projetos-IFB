from Graph import Graph
import heapq


class WeightedGraph(Graph):
    def __init__(self):
        super().__init__(0)
        self.graph = {}

    def load_graph_from_file(self, filename):
        with open(filename, 'r') as file:
            self.num_vertices = int(file.readline().strip())
            self.graph = {i: [] for i in range(self.num_vertices)}

            for line in file:
                u, v, weight = map(float, line.strip().split())
                if weight < 0:
                    raise ValueError(
                        "O grafo possui aresta com valor negativo. O algoritmo de Dijkstra não pode ser aplicado."
                    )
                self.add_weighted_edge(u - 1, v - 1, weight)

    def add_weighted_edge(self, u, v, weight):
        self.graph[u].append((int(v), weight))
        self.graph[v].append((int(u), weight))
        self.num_edges += 1

    def dijkstra(self, source_vertex):
        source_vertex = int(source_vertex) - 1  # Ajuste para índice 0-based
        distances = [float('inf')] * self.num_vertices
        distances[source_vertex] = 0
        previous = [-1] * self.num_vertices

        # Usando uma fila de prioridade (heap) para escolher o vértice com menor distância
        priority_queue = [(0, source_vertex)]

        while priority_queue:
            current_distance, current_vertex = heapq.heappop(priority_queue)

            if current_distance > distances[current_vertex]:
                continue  # Ignora se a distância atual é maior que a conhecida

            for neighbor, edge_weight in self.graph[current_vertex]:
                distance_through_current = current_distance + edge_weight

                if distance_through_current < distances[neighbor]:
                    distances[neighbor] = distance_through_current
                    previous[neighbor] = current_vertex
                    heapq.heappush(priority_queue, (distance_through_current, neighbor))

        return distances, previous

    def shortest_path(self, source_vertex, target_vertex):
        distances, previous = self.dijkstra(source_vertex)
        target_vertex = int(target_vertex) - 1  # Ajuste para índice 0-based

        if distances[target_vertex] == float('inf'):
            return float('inf'), []  # Distância infinita, caminho vazio

        # Construir o caminho do vértice de origem ao vértice de destino
        path = []
        current_vertex = target_vertex
        while current_vertex != -1:
            path.insert(0, current_vertex + 1)  # Ajuste para índice 1-based
            current_vertex = previous[current_vertex]

        return distances[target_vertex], path
