#include <iostream>
#include <algorithm>
#include <map>
#include <fstream>
#include <set>

using namespace std;

class Competidor{
    string nomeEscola;
    int pontos;
public:
    Competidor(string nomeEscola,int pontos):nomeEscola(nomeEscola),pontos(pontos){}
    bool operator<(const Competidor& c)const{
        return !(pontos<c.pontos);
    }
    friend ostream& operator<<(ostream& os, const Competidor& c);
};

ostream& operator<<(ostream& os, const Competidor& c){
    os << c.nomeEscola << " - " << c.pontos << " pontos";
    return os;
}

int main(){

    int auxiliar;
    map < int , string > escolas;  // <chave,valor>
    map < int , string > esportes;
    map < int , int > pontuacao;

    ifstream arqEntrada;
    try{
        arqEntrada.open("Escolas.txt");
        ///Carregando na memoria o conteudo das escolas
        if(arqEntrada.fail())
            throw 1;
        else{
            while(arqEntrada>>auxiliar){
                arqEntrada >> escolas[auxiliar];///nome das escolas não possui mais de uma palavra, salva esse nome como valor na chave identificador escola
                pontuacao[auxiliar] = 0;///carregando a pontuação de inicio (zero) de cada escola -> coloca valor zero na chave identificador escola
            }
            arqEntrada.close();
        }
    }catch(int x){
        cout << "Falha lendo o arquivo Escolas.txt\n";
    }

    /*
    for(auto const &e:escolas)
        cout << e.first << " " << e.second << endl;///checando leitura correta do arquivo
    */
    try{
        ///Fazendo agora para os esportes
        arqEntrada.open("Esportes.txt");
        if(arqEntrada.fail())
            throw 2;
        else{
            while(arqEntrada>>auxiliar){
                getline(arqEntrada,esportes[auxiliar]);///utilizar o getline pois os esportes podem ter nome composto (separação espaço);
                                            ///identificador esporte é a chave e o nome é o valor
            }
            arqEntrada.close();
        }
    }catch(int x){
        cout << "Falha lendo o arquivo Esportes.txt\n";
    }
    /*
    for(auto const &e:esportes)
        cout << e.first << " " << e.second << endl;///checando leitura correta do arquivo
    */
    try{
        ///Carregando na memória os resultados
        arqEntrada.open("Resultados.txt");
        if(arqEntrada.fail())
            throw 3;
        else{
            cout << "-- Resultados --" << endl << endl;
            while(arqEntrada>>auxiliar){ //le o identificador do esporte
                cout << "Para o " << esportes[auxiliar] << ":\n"; //usa o identificador do esporte para achar seu valor (nome do esporte)
                arqEntrada >> auxiliar; //pega o identificador da escola
                cout << "Primeiro lugar: " << escolas[auxiliar] << " (+3 pontos)"<< endl; //usa o identificador da escola para achar o nome da escola
                pontuacao[auxiliar] += 3; //usa o identificador da escola para dar pontuação pra escola
                arqEntrada >> auxiliar;
                cout << "Segundo lugar: " << escolas[auxiliar] << " (+2 pontos)"<< endl;
                pontuacao[auxiliar] += 2;
                arqEntrada >> auxiliar;
                cout << "Terceiro lugar: " << escolas[auxiliar] << " (+1 ponto)"<< endl;
                pontuacao[auxiliar] += 1;
                cout << endl;
            }
            arqEntrada.close();
        }
    }catch(int x){
        cout << "Falha lendo o arquivo Resultados.txt\n";
    }

    set < Competidor > ranking; // cria um set dos competidores(escolas)
    for(auto const &e:pontuacao){
        ranking.emplace(escolas[e.first],e.second); // popula o set com escolas  // nome da escola e pontuação
        //puxando o nome das escolas atraves do identificador de matricula (map escolas) e a pontuação atraves do identificador de matricula (map pontuacao)
    }

    int i=0;
    if(ranking.size())
        cout << "\n-- Resultado Final --\n\n";//imprime apenas caso tenha tido algum competidor
    for(auto const &escola:ranking){
        i++;
        cout << i << ") " << escola << endl; // imprime os resultados (set já ordenado)
    }
    return 0;
}


/* mapa[chave] acessa o "valor"

1 Anglo

arqEntrada >> auxiliar;               // auxiliar = 1
arqEntrada >> escolas[auxiliar];     // escolas[1] = "Anglo"

auxiliar = 1

escolas[1] está acessando o valor associado à chave 1, ou seja, "Anglo".

*/


