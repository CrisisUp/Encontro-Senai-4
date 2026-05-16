// Erick Andrade, Cristiano Bastista, Landro de Sá, Maristela Maia, Alexsandro Oliveira

/*

*/
#include <iostream>
#include <string>

using namespace std;

int main()
{
    string nome;
    int nivel;
    // Removida a variável 'valor' que não era usada
    float valorVendas, bonificacao = 0.0; // Inicializada com 0 para evitar lixo de memória

    // 1. Pede o nome do vendedor.
    cout << "Digite o nome do vendedor: " << endl;
    cin >> nome;

    // 2. Pergunta se ele é um vendedor nível I, II ou III.
    cout << "Informe o nivel do vendedor (1, 2 ou 3): " << endl;
    cin >> nivel;

    // 3. Pergunta quanto o vendedor vendeu.
    cout << "Informe o valor de vendas: " << endl;
    cin >> valorVendas;

    // Processamento do Nível 1
    if (nivel == 1)
    {
        if (valorVendas > 80000)
        {
            bonificacao = valorVendas * 0.35;
            cout << "O vendedor " << nome << ", nivel I foi promovido ao nivel II." << endl;
        }
        else if (valorVendas > 50000) // Se não for > 80000, testa se é > 50000
        {
            bonificacao = valorVendas * 0.35;
        }
        else if (valorVendas > 20000) // Se não for > 50000, testa se é > 20000
        {
            bonificacao = valorVendas * 0.2;
        }
        else if (valorVendas < 5000)
        {
            cout << nome << ", vendedor Nivel 1, esta em risco de demissao." << endl;
        }
    }

    // Processamento do Nível 2
    else if (nivel == 2)
    {
        if (valorVendas > 200000)
        {
            bonificacao = valorVendas * 0.4;
            cout << "O vendedor " << nome << ", nivel II foi promovido ao nivel III." << endl;
        }
        else if (valorVendas > 120000) // Ordem corrigida: maior primeiro
        {
            bonificacao = valorVendas * 0.4;
        }
        else if (valorVendas > 90000)
        {
            bonificacao = valorVendas * 0.25;
        }
        else if (valorVendas < 50000)
        {
            cout << "O vendedor " << nome << " Nivel II esta em risco de virar nivel I" << endl;
        }
    }

    // Processamento do Nível 3
    else if (nivel == 3)
    {
        if (valorVendas > 500000)
        {
            bonificacao = valorVendas * 0.45;
            cout << "O vendedor " << nome << ", nivel III virou o dono da firma." << endl;
        }
        else if (valorVendas > 250000) // Ordem corrigida: maior primeiro
        {
            bonificacao = valorVendas * 0.45;
        }
        else if (valorVendas > 210000)
        {
            bonificacao = valorVendas * 0.3;
        }
        else if (valorVendas < 100000)
        {
            bonificacao = valorVendas * 0.45;
            cout << "O vendedor " << nome << " Nivel III esta em risco de virar nivel II" << endl;
        }
    }
    else 
    {
        cout << "Nivel invalido informado!" << endl;
        return 1;
    }

    // Saída final formatada com espaços corrigidos
    cout << "\nO vendedor: " << nome << ", do nivel " << nivel 
         << " devera receber uma bonificacao no valor de: " << bonificacao << endl;

    return 0;
}