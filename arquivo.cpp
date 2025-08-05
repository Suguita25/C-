#include <iostream>
#include <fstream>
#include <iomanip>

using namespace std;

int main(){

    ///Hello World Arquivo

    ofstream arqSaida("Hello World.txt");
    arqSaida << "primeira linha" << endl;
    arqSaida.close();

    ///arqSaida.open("Hello World.txt");//apagaria o arquivo original
    arqSaida.open("Hello World.txt",ios::app);///coloca-se entao o modificador ios::app
    arqSaida << "segunda linha" << endl;
    arqSaida.close();


    ifstream arqEntrada("Hello World.txt");
    string frase;
    while(getline(arqEntrada,frase)){
        cout << frase << endl;
    }
    arqEntrada.close();

    ///Identação
    cout << setw(15) << left << "Nome " <<  "Turma" << endl;
    cout << setw(15) << left << setfill('_') << "Gallote " <<  27 << endl;
    cout << setw(15) << left << setfill('_') <<"Alencar " << 27 << endl;
    cout << setw(15) << left << setfill('_') <<"Luana Garcia " << 27 << endl;


    ///Precisão
    double pi = 3.1415926535;
    cout <<setprecision(12) << pi;///3.14159 sem o precision


    ///Binario
    arqSaida.open("Novo binario.txt", ios::binary);
    int x=5, y=10;
    char c = '\n';
    frase = " frase grande " ;
    arqSaida.write((char*)&x, sizeof(int));
    arqSaida.write((char*)&c, sizeof(char));
    arqSaida.write((char*)&y, sizeof(char));

    arqSaida.close();
    x=0;
    y=0;
    c='x';

    arqEntrada.open("Novo binario.txt", ios::binary);
    arqEntrada.read((char*)&x, sizeof(int));  //lê os 4 bytes em x → recupera 5
    arqEntrada.read((char*)&c, sizeof(char));  // lê 1 byte em c → recupera '\n'

    arqEntrada.close();
    cout << "\n\n\n";

    //Exibe no console: x (5), depois c (‘\n’), depois y (0)
    cout << x << c << y ;

    arqSaida.open("Hello World.txt");

    streambuf *ptr_buffer;
    ptr_buffer = cout.rdbuf(); ///cria backup do direcionamento default do cout

    cout.rdbuf(arqSaida.rdbuf()); ///altera o buffer do cout para falar no arquivo e não no default

    cout << "primeira linha" << endl;///sairá no arquivo

    cout.rdbuf(ptr_buffer); ///retorna o direcionamento default do cout para ele

    arqSaida.close();


    return 0;
}
