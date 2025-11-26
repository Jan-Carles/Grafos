#include <iostream>
#include <vector>

using namespace std;

/*
   CLASSE ARESTA
*/
class Aresta {
public:
    const int v1;    
    const int v2;    
    const int peso;  

    Aresta(int v1, int v2, int peso) : v1(v1), v2(v2), peso(peso) {}
};


/*
   CLASSE GRAFO*/
class Grafo {
public:
    Grafo(int num_vertices) {
        num_vertices_ = num_vertices;
        num_arestas_ = 0;

        matriz_adj_.resize(num_vertices_);
        for (int i = 0; i < num_vertices_; i++) {
            matriz_adj_[i].resize(num_vertices_, 0);
        }
    }

    int num_vertices() { return num_vertices_; }
    int num_arestas() { return num_arestas_; }


    bool tem_aresta(Aresta e) {
        return matriz_adj_[e.v1][e.v2] != 0;
    }

    void insere_aresta(Aresta e) {
        if (e.v1 == e.v2) {
            cout << "Nao permitido: laco!" << endl;
            return;
        }

        if (!tem_aresta(e)) {
            matriz_adj_[e.v1][e.v2] = e.peso;
            num_arestas_++;
        }
    }

    void remove_aresta(Aresta e) {
        if (tem_aresta(e)) {
            matriz_adj_[e.v1][e.v2] = 0;
            num_arestas_--;
        }
    }

    void imprime() {
        cout << "Matriz de adjacencias (0 = sem aresta):\n";
        for (int v = 0; v < num_vertices_; v++) {
            cout << v << ": ";
            for (int u = 0; u < num_vertices_; u++) {
                if (matriz_adj_[v][u] != 0) {
                    cout << "(" << u << ", peso=" << matriz_adj_[v][u] << ") ";
                }
            }
            cout << "\n";
        }
    }

private:
    int num_vertices_;
    int num_arestas_;
    vector<vector<int>> matriz_adj_;
};


/*
   FUNÇÃO PRINCIPAL*/
int main() {
    try {
        Grafo g(6);

        cout << "Grafo inicial (sem arestas):\n";
        g.imprime();

        cout << "\nInserindo arestas dirigidas com peso:\n";
        g.insere_aresta(Aresta(0, 5, 10));   // 0→5 peso 10
        g.insere_aresta(Aresta(2, 4, 3));    // 2→4 peso 3
        g.insere_aresta(Aresta(1, 3, 7));    // 1→3 peso 7
        g.insere_aresta(Aresta(4, 1, 2));    // 4→1 peso 2

        cout << "\nApós inserções:\n";
        g.imprime();

        cout << "\nRemovendo aresta 1→3:\n";
        g.remove_aresta(Aresta(1, 3, 0));

        cout << "\nEstado final:\n";
        g.imprime();

    } catch (const exception &e) {
        cerr << "exception: " << e.what() << endl;
    }

    return 0;
}
