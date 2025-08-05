#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>

using namespace std;

class Filme{
public:
    string titulo;
    float nota;
    Filme(string t="", float n=0):titulo(t),nota(n){}

    bool operator<(Filme &f){
        return nota<f.nota;
    }
};

bool ordenaFilmes(Filme f1, Filme f2){
    return f1.nota<f2.nota;
}

bool ordenaFilmesDecrescente(Filme f1, Filme f2){
    return f1.nota>f2.nota;
}

///como ficaria o ordenaFilmesAlfabetico ?

int main(){
    vector <Filme> filmes(1);

    filmes[0] = Filme("Senhor dos Aneis 1", 9.8);
    filmes.emplace_back("Senhor dos Aneis 2", 10.0);
    filmes.emplace_back("Senhor dos Aneis 3", 9.9);
    filmes.emplace_back("Transformers", 7.5);
    filmes.emplace_back("Harry Potter 1", 8);
    //filmes[2] = Filme("Senhor dos Aneis 1", 9.8);
    //filmes[3] = Filme("Senhor dos Aneis 1", 9.8);

    sort(filmes.begin(),filmes.end(),ordenaFilmes);

    ///reverse(filmes.begin(),filmes.end());

    sort(filmes.begin(),filmes.end()); ///usa o sobrecarregado <

    sort(filmes.begin(),filmes.end(),ordenaFilmesDecrescente);

    ofstream arqSaida;
    arqSaida.open("Ranking filmes.txt"); ///Ou: ofstream arqSaida("Ranking filmes.txt");//direto

    for(const auto &filme:filmes){
        arqSaida << filme.titulo << " - " << filme.nota << endl;
    }

    arqSaida.close();

    ifstream arqEntrada("Ranking filmes.txt");
    string linha;

    ///evitar while(!arq.eof() pois a flag só é setada após tentar ler pós final do arq
    while(getline(arqEntrada,linha)){
        cout << linha << endl;
    }

    arqEntrada.clear();///Limpa flag EOF
    arqEntrada.seekg(0);

    cout << endl << endl;

    string palavra;

    ///evitar while(!arq.eof() pois a flag só é setada após tentar ler pós final do arq
    while(arqEntrada >> palavra){
        cout << palavra << " ";
    }
    arqEntrada.close();

    return 0;
}
