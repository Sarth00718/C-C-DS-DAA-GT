import networkx as nx
import matplotlib.pyplot as plt
import pandas as pd

edges = pd.read_csv("graph_edges.csv", header=None, names=["u","v"])

G = nx.Graph()

for _, row in edges.iterrows():
    G.add_edge(row["u"], row["v"])

print("Nodes:", G.number_of_nodes())
print("Edges:", G.number_of_edges())

pos = nx.spring_layout(G, seed=42)

plt.figure(figsize=(10,7))

nx.draw(
    G,
    pos,
    with_labels=True,
    node_size=900,
    node_color="skyblue",
    edge_color="gray",
    font_size=10
)

plt.title("Social Network Graph Visualization")

plt.show()