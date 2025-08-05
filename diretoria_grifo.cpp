#include <iostream>
using namespace std;

#define QTD_MAX 9
#define QTD_MIN 3



class Diretor{
    const string nome;
    string diretoria;
    static int contador;
    void checaQuatidade(bool ehConstrutor){
        if(ehConstrutor){
            if(contador > QTD_MAX){
                cout << "Quantidade de empregados " << contador <<" maior que o maximo!" << endl;
            }
        }else{
            if(contador < QTD_MIN){
                cout << "Quantidade de empregados " << contador <<" menor que o minimo!" << endl;
            }
        }
    }

public:
    Diretor(string nome, string diretoria):nome(nome), diretoria(diretoria){
        contador++;
        checaQuatidade(true);
    }

    ~Diretor(){
        contador --;
        checaQuatidade(false);
    }
    Diretor(const Diretor &d):nome(d.nome){
        diretoria = d.diretoria;
        contador++;
        checaQuatidade(true);
    }
    Diretor(){
        contador++;
        checaQuatidade(true);
    }

    static void getContador(){
        if(contador>9||contador<3){
            cout<< "Numero de diretores diferente do previsto: ";
        }else{
            cout<< "Numero de diretores dentro do previsto: ";
        }
        cout << contador << endl;
    }
    string getNome()const{
        return nome;
    }
    void setDiretoria(string novaDiretoria){
        diretoria = novaDiretoria;
    }
};

int Diretor::contador =0;

int main(){


    const Diretor ritto("Ritto", "esportes");
    Diretor deMelo("De Melo", "marketing");

    Diretor seibel("Seibel", "patrimonio");

    deMelo.setDiretoria("Presidente");
    ///ritto.setDiretoria("Presidente"); // ritto é constante

    Diretor **vetor = new Diretor*[12];
    for(int i=0;i<12;i++){
        vetor[i]=new Diretor();
    }

    for(int i=0;i<12;i++){
        delete vetor[i];
    }
    delete[] vetor;
    return 0;
}
