#include <iostream>
#include <string>
#include <exception>   // usado por std::exception
using namespace std;

class AnelMagico {
private:
    int poder;
    int corrupcao;    // sem acento

public:
    // Construtor com valores default
    AnelMagico(int p = 0, int c = 0)
        : poder(0), corrupcao(0)
    {
        cout << "Construtor de AnelMagico chamado." << endl;
        if (!setPoder(p)) {
            cerr << "Usando poder default = 0.\n";
        }
        if (!setCorrupcao(c)) {
            cerr << "Usando corrupcao default = 0.\n";
        }
    }

    // Destrutor
    ~AnelMagico() {
        cout << "Destrutor de AnelMagico chamado." << endl;
    }

    // valida��o de poder [-10,10]
    bool setPoder(int p) {
        if (p < -10 || p > 10) {
            cerr << "Erro: poder deve estar entre -10 e 10.\n";
            return false;
        }
        poder = p;
        return true;
    }
    int getPoder() const {
        return poder;
    }

    // valida��o de corrupcao [-10,10]
    bool setCorrupcao(int c) {
        if (c < -10 || c > 10) {
            cerr << "Erro: corrupcao deve estar entre -10 e 10.\n";
            return false;
        }
        corrupcao = c;
        return true;
    }
    int getCorrupcao() const {
        return corrupcao;
    }

    // funde com outro anel
    void fundirCom(const AnelMagico &outro) {
        poder     += outro.poder;
        corrupcao += outro.corrupcao;
    }

    // purifica dois an�is, tirando metade da corrup��o deles
    // e colocando no anel chamador
    void purificar(AnelMagico &a, AnelMagico &b) {
        int c1 = a.corrupcao;
        int c2 = b.corrupcao;
        int metade = (c1 + c2) / 2;
        a.corrupcao = c1 / 2;
        b.corrupcao = c2 / 2;
        corrupcao  += metade;
    }
};

int main(){
    // 1) tr�s an�is
    AnelMagico anel1;          // default
    AnelMagico anel2(3, -5);   // valores diretos

    // 2) leitura de anel3 at� valores v�lidos
    AnelMagico anel3;
    int p, c;
    do {
        cout << "Informe poder para anel3 (-10 a 10): ";
        cin  >> p;
    } while (!anel3.setPoder(p));
    do {
        cout << "Informe corrupcao para anel3 (-10 a 10): ";
        cin  >> c;
    } while (!anel3.setCorrupcao(c));

    // 3) teste de valores inv�lidos
    cout << "\nTeste de valor inv�lido em anel3:\n";
    anel3.setPoder(20);
    anel3.setCorrupcao(-20);

    // 4) fus�o de anel1 e anel2
    anel1.fundirCom(anel2);
    cout << "\nAp�s fus�o (anel1 += anel2):\n";
    cout << "anel1 � poder=" << anel1.getPoder()
         << ", corrupcao=" << anel1.getCorrupcao() << "\n";

    // 5) purifica��o: anel3 purifica anel1 e anel2
    anel3.purificar(anel1, anel2);
    cout << "\nAp�s purifica��o (anel3 purifica anel1 e anel2):\n";
    cout << "anel3 � poder=" << anel3.getPoder()
         << ", corrupcao=" << anel3.getCorrupcao() << "\n";

    // 6) exibe estados finais
    cout << "\nEstados finais:\n";
    cout << "anel1 � poder=" << anel1.getPoder()
         << ", corrupcao=" << anel1.getCorrupcao() << "\n";
    cout << "anel2 � poder=" << anel2.getPoder()
         << ", corrupcao=" << anel2.getCorrupcao() << "\n";
    cout << "anel3 � poder=" << anel3.getPoder()
         << ", corrupcao=" << anel3.getCorrupcao() << "\n";

    return 0;
}
