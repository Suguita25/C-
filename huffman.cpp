#include <iostream>
#include <queue>
#include <unordered_map>
#include <vector>
#include <string>

using namespace std;

// Nó da árvore de Huffman
struct Node {
    char ch;          // caractere armazenado (válido só em folha)
    int freq;         // frequência
    Node *left, *right;
    // construtor para nó folha
    Node(char c, int f) : ch(c), freq(f), left(nullptr), right(nullptr) {}
    // construtor para nó interno
    Node(Node* l, Node* r) : ch('\0'), freq(l->freq + r->freq),
                             left(l), right(r) {}
};

// Comparator para fila de prioridade (menor freq tem maior prioridade)
struct Compare {
    bool operator()(Node* l, Node* r) {
        return l->freq > r->freq;
    }
};

// Percorre a árvore e atribui códigos (0=esquerda, 1=direita)
void buildCodes(Node* root,
                const string& str,
                unordered_map<char, string>& huffmanCode) {
    if (!root) return;
    // se for folha, armazena o código para aquele caractere
    if (!root->left && !root->right) {
        huffmanCode[root->ch] = str;
    }
    buildCodes(root->left,  str + "0", huffmanCode);
    buildCodes(root->right, str + "1", huffmanCode);
}

// Utiliza o mapa de códigos para codificar o texto
string encode(const string& text,
              unordered_map<char, string>& huffmanCode) {
    string encoded;
    for (char c: text) {
        encoded += huffmanCode[c];
    }
    return encoded;
}

// Decodifica leitura bit a bit navegando na árvore
string decode(Node* root, const string& encoded) {
    string decoded;
    Node* current = root;
    for (char bit: encoded) {
        current = (bit == '0') ? current->left : current->right;
        // se alcançou uma folha, recupera o caractere
        if (!current->left && !current->right) {
            decoded += current->ch;
            current = root;
        }
    }
    return decoded;
}

int main() {
    // Frase-alvo
    //string text = "estruturas de dados eh maneiro demais";

    string text = "estruturas de dados";
    cout<<"frase original: "<<text<<endl;

    // 1) Contagem de frequência
    unordered_map<char, int> freq;
    for (char c: text) {
        freq[c]++;
    }

    // 2) Criação da fila de prioridade com todos os nós folha
    priority_queue<Node*, vector<Node*>, Compare> pq;
    for (auto& p: freq) {
        pq.push(new Node(p.first, p.second));
    }

    // 3) Construção da árvore de Huffman
    while (pq.size() > 1) {
        Node* left  = pq.top(); pq.pop();
        Node* right = pq.top(); pq.pop();
        Node* merged = new Node(left, right);
        pq.push(merged);
    }
    Node* root = pq.top();

    // 4) Geração dos códigos de Huffman
    unordered_map<char, string> huffmanCode;
    buildCodes(root, "", huffmanCode);

    // Mostra os códigos gerados
    cout << "Codigos de Huffman:\n";
    for (auto& p: huffmanCode) {
        if (p.first == ' ')
            cout << "[espaço]" << ": " << p.second << "\n";
        else
            cout << p.first << ": " << p.second << "\n";
    }

    // 5) Codificação
    string encoded = encode(text, huffmanCode);
    cout << "\nTexto codificado:\n" << encoded << "\n";

    // 6) Decodificação
    string decoded = decode(root, encoded);
    cout << "\nTexto decodificado:\n" << decoded << "\n";

    return 0;
}
