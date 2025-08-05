#include <iostream>
#include <vector>
#include <algorithm>
#include <fstream>
#include <numeric>
#include <iomanip>

using namespace std;

class Heroi;
class Vilao;

class SuperPoder{
    string nome;
    int poder;
public :
    SuperPoder (string nome, int poder) : nome(nome), poder(poder){}
    int getPoder (){return poder;}
};

class Personagem{
        string nome;
        vector <SuperPoder> poderes;

public :
        Personagem(string nome): nome(nome){}

        virtual ~Personagem()=default;

        Personagem(const Personagem& p) : nome(p.nome), poderes(p.poderes) {}

        bool adicionarSuperPoder(const SuperPoder& p) {
            poderes.push_back(p);
            return true;
        }

        virtual double getPoderTotal(){
            int total=0;
            for(auto p: poderes)
                total += p.getPoder();
            return total;
        }

        string getNome (){return nome;}

        friend Heroi operator+(const Heroi& h1, const Heroi& h2);

        friend Vilao operator+(const Vilao&, const Vilao&);

        friend ostream& operator<<(ostream& os,Heroi &h);

        friend ostream& operator<<(ostream& os,Vilao &v);

};

class Heroi : public Personagem{
public:
    Heroi(string nome): Personagem(nome){}


    double getPoderTotal() override{
        return Personagem::getPoderTotal()*1.1;
    }

    friend Heroi operator+(const Heroi& h1, const Heroi& h2);

    friend ostream& operator<<(ostream& os, Heroi &h);

    bool operator<(Heroi ldo){
        return getPoderTotal()<ldo.getPoderTotal();
    }

};

Heroi operator+(const Heroi& h1, const Heroi& h2) {
    Heroi combinado(h1.nome + " e " + h2.nome);

    for (const auto& p : h1.poderes)
        combinado.adicionarSuperPoder(p);
    for (const auto& p : h2.poderes)
        combinado.adicionarSuperPoder(p);

    return combinado;
}

ostream& operator<<(ostream& os,Heroi &h){
    os<< h.nome << "  - " << h.getPoderTotal()<<endl;
    return os;
}

class Vilao : public Personagem{
    int tempoDeCadeia;
public:

    Vilao(string nome) : Personagem(nome), tempoDeCadeia(0) {}

    double getPoderTotal() override{
        return Personagem::getPoderTotal()*(1+ (tempoDeCadeia*4)/100.0);
    }

    void aumentaTempoDeCadeia(int tempo) {
        tempoDeCadeia += tempo;
    }

    friend Vilao operator+(const Vilao&, const Vilao&);

    friend ostream& operator<<(ostream& os,Vilao &v);

    bool operator<(Vilao ldo){
        return getPoderTotal()<ldo.getPoderTotal();
    }
};

Vilao operator+(const Vilao& v1, const Vilao& v2) {
    Vilao combinado(v1.nome + " e " + v2.nome);

    for (const auto& p : v1.poderes)
        combinado.adicionarSuperPoder(p);
    for (const auto& p : v2.poderes)
        combinado.adicionarSuperPoder(p);

    return combinado;
}

ostream& operator<<(ostream& os,Vilao &v){
    os<< v.nome << "  - " << v.getPoderTotal()<<endl;
    return os;
}


class Confronto {
public:
    void enfrentar(Personagem &primeiro , Personagem& segundo){
        cout<< "Primeiro competidor: "<<primeiro.getNome();
        cout<< ".Seu poder total eh: "<<primeiro.getPoderTotal()<<endl;

        cout << "Segundo competidor: " << segundo.getNome();
        cout << ". Seu poder de luta eh: " << segundo.getPoderTotal()<< endl;

        if (primeiro.getPoderTotal() > segundo.getPoderTotal()) {
            cout << primeiro.getNome() << " venceu!\n"<<endl;
            if (Vilao* perdedor = dynamic_cast<Vilao*>(&segundo)) {
                perdedor->aumentaTempoDeCadeia(2);
            }
        } else if (primeiro.getPoderTotal() < segundo.getPoderTotal()) {
            cout << segundo.getNome() << " venceu!\n"<<endl;
            if (Vilao* perdedor = dynamic_cast<Vilao*>(&primeiro)) {
                perdedor->aumentaTempoDeCadeia(2);
            }
        } else {
        cout << "Empate!\n"<<endl;
            }
    }
};


int main(){

    vector <Heroi> herois;
    vector <Vilao> viloes;
    ofstream ArqSaida("Ranking Herois.txt");
    ofstream arqsaidaVilao("Ranking Viloes.txt");

    Heroi homemAranha("Homem-Aranha");
    homemAranha.adicionarSuperPoder(SuperPoder("Soltar teia", 2));
    homemAranha.adicionarSuperPoder(SuperPoder("Sentido apurado", 2));

    Heroi superHomem("Super-Homem");
    superHomem.adicionarSuperPoder(SuperPoder("Voar", 2));
    superHomem.adicionarSuperPoder(SuperPoder("Forca", 4));
    superHomem.adicionarSuperPoder(SuperPoder("Sopro Congelante", 3));

    Heroi mulherMaravilha("Mulher Maravilha");
    mulherMaravilha.adicionarSuperPoder(SuperPoder("Voar", 2));
    mulherMaravilha.adicionarSuperPoder(SuperPoder("Forca", 4));
    mulherMaravilha.adicionarSuperPoder(SuperPoder("Laco", 2));

    Heroi hulk("Hulk");
    hulk.adicionarSuperPoder(SuperPoder("Forca", 4));
    hulk.adicionarSuperPoder(SuperPoder("Regeneracao", 3));
    hulk.adicionarSuperPoder(SuperPoder("Artilheiro do Galo", 1));

    Heroi tempestade("Tempestade");
    tempestade.adicionarSuperPoder(SuperPoder("Controlar o clima", 5));

    Heroi wolverine("Wolverine");
    wolverine.adicionarSuperPoder(SuperPoder("Regeneracao", 3));
    wolverine.adicionarSuperPoder(SuperPoder("Sentido apurado", 2));
    wolverine.adicionarSuperPoder(SuperPoder("Adamantium", 2));

    Vilao duende("Duende Verde");
    duende.adicionarSuperPoder(SuperPoder("Tecnologia", 3));
    duende.adicionarSuperPoder(SuperPoder("Durabilidade", 1));

    Vilao cheetah("Cheetah");
    cheetah.adicionarSuperPoder(SuperPoder("Sentido apurado", 2));
    cheetah.adicionarSuperPoder(SuperPoder("Durabilidade", 1));
    cheetah.adicionarSuperPoder(SuperPoder("Velocidade", 3));

    Vilao magneto("Magneto");
    magneto.adicionarSuperPoder(SuperPoder("Magnetismo", 5));

    Vilao bizarro("Bizarro");
    bizarro.adicionarSuperPoder(SuperPoder("Voar", 2));
    bizarro.adicionarSuperPoder(SuperPoder("Forca", 4));
    bizarro.adicionarSuperPoder(SuperPoder("Sopro Congelante", 3));

    Confronto confronto;

    confronto.enfrentar(duende, homemAranha);
    confronto.enfrentar(cheetah, wolverine);
    confronto.enfrentar(wolverine, duende);
    confronto.enfrentar(cheetah, hulk);
    confronto.enfrentar(cheetah, superHomem);
    confronto.enfrentar(cheetah, mulherMaravilha);
    confronto.enfrentar(magneto, mulherMaravilha);
    confronto.enfrentar(magneto, hulk);
    confronto.enfrentar(magneto, superHomem);
    confronto.enfrentar(tempestade, magneto);
    confronto.enfrentar(bizarro, hulk);
    confronto.enfrentar(homemAranha, duende);

    Vilao DuendeVerdeECheetah = duende + cheetah;
    Vilao MagnetoEBizarro= magneto+bizarro;
    Heroi SuperhomemEhulk = superHomem + hulk;

    confronto.enfrentar(DuendeVerdeECheetah,mulherMaravilha);
    confronto.enfrentar(MagnetoEBizarro, wolverine);
    confronto.enfrentar(SuperhomemEhulk, MagnetoEBizarro);

    herois.emplace_back(homemAranha);
    herois.emplace_back(mulherMaravilha);
    herois.emplace_back(superHomem);
    herois.emplace_back(SuperhomemEhulk);
    herois.emplace_back(tempestade);
    herois.emplace_back(hulk);
    herois.emplace_back(wolverine);

    viloes.emplace_back(duende);
    viloes.emplace_back(DuendeVerdeECheetah);
    viloes.emplace_back(magneto);
    viloes.emplace_back(MagnetoEBizarro);
    viloes.emplace_back(bizarro);
    viloes.emplace_back(cheetah);

    sort(herois.begin(),herois.end());
    reverse(herois.begin(),herois.end());

    cout<<"===Ranking Herois==="<<endl;

    for(int a=0;a<herois.size();a++){
        cout<<a+1<<") "<<herois[a];
        ArqSaida<<a+1<<") "<<herois[a];
    }
    ArqSaida.close();

    cout<<endl;

    sort(viloes.begin(),viloes.end());
    reverse(viloes.begin(),viloes.end());

    cout<<"===Ranking Viloes==="<<endl;

    for(int a=0;a<viloes.size();a++){
        cout<<a+1<<") "<<viloes[a];
        arqsaidaVilao<<a+1<<") "<<viloes[a];
    }

    arqsaidaVilao.close();


    return 0;
}
