#include <iostream>
#include <ctime>

using namespace std;

#define fundoVermelho "\033[41m"
#define fundoVerde "\033[42m"
#define fundoAmarelo "\033[43m"
#define corDefault "\033[0m"

class Chama{
protected:
   void transformar(double &forca, double &agilidade, string &poder,string &nome){
       nome = "Chama";
       forca = 70;
       agilidade = 60;
       poder = "Lancar chamas infernais";
   }
};

class XRL8{
protected:
   void transformar(double &forca, double &agilidade, string &poder,string &nome){
       nome = "XRL8";
       forca = 40;
       agilidade = 100;
       poder = "Movimento hipersonico";
   }
};

class QuatroBracos{
protected:
   void transformar(double &forca, double &agilidade, string &poder,string &nome){
       nome = "Quatro Bracos";
       forca = 90;
       agilidade = 30;
       poder = "Soco BIRL";
   }
};


class Omnitrix:public Chama, public XRL8, public QuatroBracos{
    string modelo;
public:
    Omnitrix(string modelo):modelo(modelo){}
    void transformar(int x, double &forca, double &agilidade, string &poder,string &nome){

        cout << fundoVerde << "Transformacao Omnitrix ativida!" << corDefault << endl;
        if(x==1){
            Chama::transformar(forca, agilidade, poder, nome);
            return;
        }
        if(x==2){
            XRL8::transformar(forca, agilidade, poder, nome);
            return;
        }
        if(x==3){
            QuatroBracos::transformar(forca, agilidade, poder, nome);
            return;
        }
        throw 2;
    }
};

class Protagonista{
    string nome;
    Omnitrix omnitrix;
    double forca;
    double agilidade;
    string poder;
public:
    Protagonista(string nome, Omnitrix omnitrix, double forca, double agilidade, string poder):
        nome(nome),omnitrix(omnitrix),forca(forca),agilidade(agilidade),poder(poder){}

    void usarOmnitrix();
    void setDefault();
    friend ostream& operator<<(ostream& os, const Protagonista p);
};

void Protagonista::setDefault(){
    nome = "Ben";
    forca = 4;
    agilidade = 6;
    poder="Sem poderes";
};

void Protagonista::usarOmnitrix(){
    int x;
    setDefault();
    cout << "\nQuer se transformar em qual alien?\n1- Chama\n2- XLR8\n3- Quatro Bracos\nResposta: ";
    cin >> x;
    if(x>3||x<1)
        throw 1;
    if(rand()%100>=35)
        omnitrix.transformar(x, forca, agilidade, poder,nome);
    else{
        throw 2;
    }
};

ostream& operator<<(ostream& os, const Protagonista p){
    os<< "\n-- " << p.nome <<" --\nForca: " << p.forca << "\nAgilidade: " << p.agilidade <<"\nPoder:"<< p.poder;
    return os;
}


int main(){

    Omnitrix omnitrixPrototipo("Prototipo");
    Protagonista ben("Ben",omnitrixPrototipo,4,6,"");
    while(true){
        try{
            ben.usarOmnitrix();
        }catch(int t){
            if(t==1)
                cout << fundoVermelho << "Voce escolheu uma opcao invalida.." << corDefault << endl;
            if(t==2)
                cout << fundoAmarelo << "Omnitrix prototipo falhou!" << corDefault << endl;
        }
        cout << ben << endl;
    }
    return 0;
}
