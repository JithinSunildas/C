### Data Structure

```
G { // Graph
    nodes[]: Node,
    vertices: integer, // no: vertices
    edges: integer // no: edges
}

Node {
    id: integer,
    neighbour_nodes[]: Node
}

Clique {
    nodes[]: Node, // Set of nodes
    clique_size: integer
}

Cliques[]: Clique // Set of cliques
```

### Algorithm

```
fn find_clique(G):
    S = G.start_node()
    Cliques.append(makeset(S))
    for n in G.nodes():
        for cl in Cliques:
            temp_clique = NULL
            temp_clique.clique_size = 0
            for cln in cl.nodes
                if n == cln:
                    temp_clique = union(cln, n)
                    temp_clique.clique_size += 1
                else: continue
            if cl == temp_clique.except(n):
                cl.union(n)
                cl.clique_size += 1
            else:
                Cliques.union(temp_clique)

fn main():
    find_cliques(G)
```
