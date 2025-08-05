#include <iostream>

using namespace std;

class Alimento{
    string nome;
    int caloria;
public:
    Alimento(string nome="",int caloria=0):nome(nome),caloria(caloria){}

    string getNome()const{return nome;}
    int getCalorias()const{return caloria;}

    void imprime(){
        cout<< nome <<": " << caloria << endl;
    }

    Alimento operator+(const Alimento &outro)const{
        string Novonome = nome + ", " +outro.nome;
        int novaCaloria = caloria + outro.caloria;
        return Alimento(Novonome,novaCaloria);
    }

    void operator!() {
        imprime();
        if(caloria <= 0){
            cout << nome << ": caloria zerada." << endl;
        }else{
            cout << nome << ": caloria maior que zero." << endl;
        }
    }

    Alimento operator++(){///pre-fixado
        caloria++;
        return *this;
    }///dps com referencia no tipo objeto retornado
    Alimento operator++(int){///pos-fixado
        Alimento copia(*this);
        caloria++;
        return copia;
    }
    friend Alimento operator+(int leo, Alimento ldo);
};
Alimento operator+(int leo, Alimento ldo){
return Alimento(ldo.nome, ldo.caloria+leo);
}


ostream &operator<<(ostream &os, const Alimento &a) {
    os << a.getNome() << ": " << a.getCalorias() << " kcal" << endl;
    return os;
}

int main() {
    Alimento arroz("Arroz", 130);
    Alimento frango("Frango", 240);
    Alimento batata("Batata", 50);
    Alimento prato("Prato", 0);
    prato = arroz + frango + batata;

    prato = 2000 + prato;
    cout << prato;
    Alimento maca("Maca", 0);
    !batata;
    !maca;

    cout << endl;
    cout << arroz;
    cout << endl;
    arroz = arroz++;
    cout<<arroz;//130
    arroz = ++arroz;
    cout<<arroz;//131
    cout << (++(++(++arroz))).getCalorias()<<endl;//134
    cout<<arroz << endl;//132 (nao foi passado por referencia) //&134
    cout << (((arroz++)++)++).getCalorias()<<endl;//132

    return 0;
}

