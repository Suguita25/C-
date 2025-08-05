#include <iostream>
#include <vector>
#include <algorithm>
#include <string>
#include <set>

using namespace std;

class Manga {
private:
    string titulo;
    double nota;

public:
    Manga(string t, double n) : titulo(t), nota(n) {}

    string getTitulo() const { return titulo; }
    double getNota() const { return nota; }

    friend ostream& operator<<(ostream& os, const Manga& m);

    bool operator<(const Manga& outro) const {
        return titulo < outro.titulo;
    }

    double getNota(){return nota;}
};

ostream& operator<<(ostream& os, const Manga& m) {
        os << m.titulo << " - Nota: " << m.nota;
        return os;
    }

int main (){
        vector<Manga> colecao = {
        Manga("One Piece", 10.0),
        Manga("Black Clover", 8.6),
        Manga("Jujutsu", 8.9),
        Manga("Demon Slayer", 8.8),
        Manga("One Piece", 10.0),
        Manga("SLF", 8.7)
    };

    cout << "\n--- Carregando na memoria os animes: ---\n";
    for(const Manga& m : colecao)
        cout << m << endl;


    set <Manga> colecao2;

    for (const Manga& m : colecao)
        colecao2.insert(m);

    cout << "\n--- Colecao Ordenada (ordem alfabetica e sem duplicadas) ---\n";
    for(const Manga& m : colecao2)
        cout << m << endl;

    vector<Manga> colecao1;

    for (const Manga& m : colecao2)
        colecao1.push_back(m);

    sort(colecao1.begin(), colecao1.end(),
    [](const Manga& a, const Manga& b) {
    return a.getNota() > b.getNota();
    });

    cout << "\n--- Colecao Ordem decrescente de notas ---\n";
    int i=0;
    for(const Manga& m : colecao1){
        i++;
        cout <<i<<") "<< m << endl;}

    return 0;
}
