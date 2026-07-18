from WeightedGraph import WeightedGraph
from AdjacencyList import AdjacencyList


def define_weighted_or_not(filename):
    with open(filename, 'r') as file:
        num_vertices = int(file.readline().strip())
        line_content = map(str, file.readline().strip().split())
        # print(len(line_content))
        # print(line_content)
        if len(list(line_content)) > 2:
            graph = WeightedGraph()
            graph.load_graph_from_file(filename)
        else:
            graph = AdjacencyList()
            graph.load_graph_from_file(filename)
    return graph


def find_shortest_paths(graph):
    i = 10
    k = []
    while i <= graph.num_vertices:
        distance, path = graph.shortest_path(1, i)
        k.append([distance, path])
        i *= 10

    return k


# Encontrando caminhos do vértice 1 aos vértices 10, 100, 1000 e 10000,
# utilizando BFS, para os grafos as_graph e Collaboration_graph da pasta Conteúdo.
path_files = ["Conteúdo/as_graph.txt", "Conteúdo/collaboration_graph.txt"]
for path in path_files:
    x = path.rfind("/")
    y = path.rfind(".")
    graph_name = path[x + 1:y]
    graph = define_weighted_or_not(path)
    i = 10
    while i <= graph.num_vertices:
        graph.bfs(1, i, f"Conteúdo/resultados/{graph_name}_saída_bfs_lista{i}.txt")
        i *= 10

# Encontrando os caminhos mais curtos do vértice 1 aos vértices 10, 100, 1000 e 10000,
# utilizando Dijkstra para os grafos 1 a 5 da pasta Conteúdo.
path_files = [f"Conteúdo/trab2grafo_{i + 1}.txt" for i in range(5)]
with open("Conteúdo/resultados/caminhos_mais_curtos.txt", 'w') as file:
    for path in path_files:
        file.write(f"Arquivo: {path}\n")
        graph = define_weighted_or_not(path)
        shortest_paths = find_shortest_paths(graph)
        for short_path in shortest_paths:
            file.write(
                f"Distância entre os vértices 1 e {short_path[1][-1]}: {short_path[0]}\n")
            file.write("Caminho mais curto:\n")
            file.write(" -> ".join(map(str, short_path[1])))
            file.write("\n")
        file.write("\n")
