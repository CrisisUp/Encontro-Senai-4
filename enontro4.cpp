

// Erick Andrade, Cristiano Bastista, Landro de Sá, Maristela Maia, Alexsandro Oliveira
#include <iostream>

using namespace std;

int main()
{

    // 1. Pede o nome do vendedor.
    string nome;
    int nivel;
    float valor, valorVendas, bonificacao;
    cout << "Digite o nome do vendedor" << endl;
    cin >> nome;
    // 2. Pergunta se ele é um vendedor nível I, II ou III.
    cout << "Informe o nivel do vendedor: " << endl;
    cin >> nivel;
    // 3. Pergunta quanto o vendedor vendeu.
    cout << "Informe o valor de vendas: " << endl;
    cin >> valorVendas;

    if (nivel == 1)
    {
        if (valorVendas > 80000)
        {
            bonificacao = valorVendas * 0.35;
            cout << "O vendedor " << nome << ", nivel I foi promovido ao nivel II." << endl;
            
        }

        if (valorVendas > 20000)
        {
            bonificacao = valorVendas * 0.2;
        }

        else if (valorVendas > 50000 && valorVendas <= 80000)
        {
            bonificacao = valorVendas * 0.35;
        }
        else if (valorVendas < 5000)
        {
            cout << "O vendedor" << nome << "Nivel I esta em risco de demissao" << endl;
        }
    }

    else if (nivel == 2)
    {

        if (valorVendas > 200000)
        {
            bonificacao = valorVendas * 0.4;
            cout << "O vendedor " << nome << ", nivel II foi promovido ao nivel III." << endl;
        }
        else if (valorVendas > 90000)
        {
            bonificacao = valorVendas * 0.25;
        }
        else if (valorVendas > 120000)
        {
            bonificacao = valorVendas * 0.4;
        }
        else if (valorVendas < 50000)
        {
            cout << "O vendedor" << nome << "Nivel II esta em risco de virar nivel I" << endl;
        }
    }

    else if (nivel == 3)
    {
        if (valorVendas > 500000)
        {
            bonificacao = valorVendas * 0.45;
            cout << "O vendedor " << nome << ", nivel III virou o dono da firma." << endl;
        }
        else if (valorVendas < 100000)
        {
             bonificacao = valorVendas * 0.45;
            cout << "O vendedor" << nome << "Nivel III esta em risco de virar nivel II" << endl;
        }
        else if (valorVendas > 210000)
        {
            bonificacao = valorVendas * 0.3;
        }
        else if (valorVendas > 250000)
        {
            bonificacao = valorVendas * 0.45;
        }
        
        
    }
    cout << "O vendedor: " << nome << ", do nivel:  " << nivel << "Devera receber uma bonificacao no valor de: " << bonificacao << endl;

    return 0;
}
