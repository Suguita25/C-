#include <iostream>
#include <vector>
#include <sstream>
#include <type_traits>

using namespace std;

class Bebida{
string nome;
double porcentagemAlcool;
public:
    Bebida(string n, double p):nome(n),porcentagemAlcool(p){}
    friend ostream& operator<<(ostream &os, const Bebida b);
};

ostream& operator<<(ostream &os, const Bebida b){
    os<< b.nome;
    return os;
}

class BuracoNegro{
public:
    template <typename T>  //T é um tipo genérico: você pode passar int, string, double, ou qualquer outro tipo.
    void absorver(T coisa){
        if(is_same<T,BuracoNegro>::value)
            throw 5;
            //sso verifica em tempo de compilação se T é exatamente o tipo BuracoNegro.

            //Se for, lança uma exceção com valor 5 (impede que um buraco negro absorva outro buraco negro).
        else
            cout << "O buraco negro absorveu " << coisa << endl;
    }
};

ostream& operator<<(ostream &os, const BuracoNegro b){
    os<< "buraco negro";
    return os;
}

int main(){
    BuracoNegro sagitarioA;
    sagitarioA.absorver("chaves do carro");
    sagitarioA.absorver("carteira");
    sagitarioA.absorver(25);
    Bebida cerveja("cerveja",4.5);
    sagitarioA.absorver(cerveja);

    try{
        sagitarioA.absorver(sagitarioA);
    }catch(int x){
        cout << "Buraco negro fundiu com outro " << "buraco negro" << endl;
    }
    return 0;
}
