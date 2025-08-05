#include <iostream>
using namespace std;

class Habilidade{
    string nome;
    int poder;
public:
    Habilidade(string nome, int poder):nome(nome),poder(poder){}
    int getPoder(){return poder;}

};

class Ninja{
    string nome;
    Habilidade **habilidades;
    int quantidade_habilidades;///por necessidade
    int qtd_max;
public:
    Ninja(string nome):nome(nome),quantidade_habilidades(0),qtd_max(4){
        habilidades = new Habilidade*[qtd_max];
    }
    ~Ninja(){
        delete[] habilidades;
    }
    Ninja(const Ninja &n){
        nome = n.nome;
        quantidade_habilidades = n.quantidade_habilidades;
        habilidades = new Habilidade*[qtd_max];

        for(int i=0;i<quantidade_habilidades;i++){
            habilidades[i] = n.habilidades[i];
        }
    }
    bool adicionaHabilidade(Habilidade &h){
        if(quantidade_habilidades == qtd_max){
            return false;
        }
        habilidades[quantidade_habilidades] = &h;
        quantidade_habilidades++;
        return true;
    }
    double getPoderLuta(){
        int total=0;
        for(int i=0;i<quantidade_habilidades;i++){
            total += habilidades[i]->getPoder();
        }
        return total;

    }
    string getNome(){return nome;}

};

class NinjaFolha:public Ninja{
public:
    NinjaFolha(string nome):Ninja(nome){}
    double getPoderLuta(){
        return (Ninja::getPoderLuta()*1.1);
    }
};

class NinjaAreia:public Ninja{
    int tempoDeserto;
public:
    NinjaAreia(string nome, int tempoDeserto):Ninja(nome), tempoDeserto(tempoDeserto){}
    double getPoderLuta(){
        return (Ninja::getPoderLuta()*(1+tempoDeserto/100.0));
    }
};

class Confronto{

public:
    void combate(NinjaFolha &folha, NinjaAreia &areia){
        cout << "Primeiro competidor: " << folha.getNome() ;
        cout << ". Seu poder de luta eh: " << folha.getPoderLuta() << endl ;

        cout << "Segundo competidor: " << areia.getNome() ;
        cout << ". Seu poder de luta eh: " << areia.getPoderLuta() << endl ;

        if(folha.getPoderLuta()>areia.getPoderLuta()){
            cout << "\033[42m" << folha.getNome() << " eh o vencedor!\033[0m" << endl<< endl;
        }else if(folha.getPoderLuta()<areia.getPoderLuta()){
            cout << "\033[43m" << areia.getNome() << " eh o vencedor!\033[0m" << endl<< endl;
        }else{
            cout << "\033[45m" << folha.getNome() << " e " << areia.getNome() << " empataram!\033[0m" << endl<< endl;
        }
        cout << "-----" << endl<< endl;
    }
};

int main(){
    /// Habilidades
    Habilidade inteligencia("Inteligencia", 3);
    Habilidade sombra("Sombra", 3);

    Habilidade vontade("Vontade", 2);
    Habilidade clones("Clones", 4);

    Habilidade akamaru("Akamaru", 1);
    Habilidade olfato("Olfato", 2);

    Habilidade taijutsu("Taijutsu", 4);
    Habilidade bebado("Bebado", 1);

    Habilidade areia("Areia", 4);
    Habilidade defesa("Defesa", 3);

    Habilidade vento("Vento", 3);
    Habilidade estrategia("Estrategia", 1);

    Habilidade marionetes("Marionetes", 2);
    Habilidade forca("Forca", 1);

    ///Folha
    NinjaFolha shikamaru("Shikamaru");
    NinjaFolha naruto("Naruto");
    NinjaFolha kiba("Kiba");
    NinjaFolha lee("Lee");

    ///Areia
    NinjaAreia gara("Gara",10);
    NinjaAreia temari("Temari",10);
    NinjaAreia kankuro("Kankuro",10);

    ///Adicoes de habilidades
    shikamaru.adicionaHabilidade(inteligencia);
    shikamaru.adicionaHabilidade(sombra);

    naruto.adicionaHabilidade(vontade);
    naruto.adicionaHabilidade(clones);
    //naruto.adicionaHabilidade(forca);

    kiba.adicionaHabilidade(olfato);
    kiba.adicionaHabilidade(akamaru);

    lee.adicionaHabilidade(taijutsu);
    lee.adicionaHabilidade(bebado);

    gara.adicionaHabilidade(areia);
    gara.adicionaHabilidade(defesa);

    temari.adicionaHabilidade(vento);
    temari.adicionaHabilidade(estrategia);

    kankuro.adicionaHabilidade(marionetes);
    kankuro.adicionaHabilidade(forca);

    cout << "Batalha Shinobi!!" << endl << endl ;

    ///Confrontos
    Confronto confronto;

    confronto.combate(naruto,gara);
    confronto.combate(shikamaru,temari);
    confronto.combate(kiba,kankuro);
    ///confronto.combate(gara,lee);//Nao funciona ainda pois precisamos da ordem folha,areia
    ///confronto.combate(naruto,kiba);//Nao funciona ainda pois precisamos da ordem folha,areia

    return 0;
}
