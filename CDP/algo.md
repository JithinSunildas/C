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
fn connects(n, cln):
    conn = false
    for i in n.neighbour_nodes:
        if cln == i: 
            conn = true
            break
    return conn

fn find_clique(G):
    S = G.start_node()
    Cliques.append(makeset(S))
    for n in G.nodes():
        for cl in Cliques:
            temp_clique = NULL
            temp_clique.clique_size = 0
            for cln in cl.nodes
                if cln == n: break
                else if connects(n, cln):
                    temp_clique.union(cln)
                    temp_clique.clique_size += 1
                else: continue
            if cl == temp_clique:
                cl.union(n)
                cl.clique_size += 1
            else:
                Cliques.union(temp_clique.union(n))

fn main():
    find_cliques(G)
```
