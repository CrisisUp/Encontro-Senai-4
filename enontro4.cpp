/*

Situação Problema.
Você é o diretor de tecnologia de uma empresa que presta serviços de Recursos Humanos.
E devido a época do ano é necessário avaliar o desempenho de cada vendedor para calcular suas bonificações.
Portanto, desenvolva um sistema que:Pede o nome do vendedor.
Pergunta se ele é um vendedor nível I, II ou III.Pergunta quanto o vendedor vendeu.

As regras de bonificação serão as seguintes:

Para os funcionários nível I:
a. Se o vendedor vendeu mais de R$20.000,00 a bonificação será de 20%.
b. Se o vendedor vendeu mais de R$50.000,00 a bonificação será de 35%.
c. Se o vendedor vendeu mais de R$80.000,00 mostre um alerta
"O vendedor ${NOME DO VENDEDOR}, nível I foi promovido ao nível II".
d. Se o vendedor vendeu menos de R$5.000,00 mostre um alerta
"O vendedor ${NOME DO VENDEDOR}, nível I, está em risco de demissão.

"Para os funcionários nível II:
a. Se o vendedor vendeu mais de R$90.000,00 a bonificação será de 25%.
b. Se o vendedor vendeu mais de R$120.000,00 a bonificação será de 40%.
c. Se o vendedor vendeu mais de R$200.000,00 mostre um alerta
"O vendedor ${NOME DO VENDEDOR}, nível II, foi promovido ao nível III".
d. Se o vendedor vendeu menos de R$50.000,00 mostre um alerta
"O vendedor ${NOME DO VENDEDOR}, nível II, está em risco de virar nível I.

"Para os funcionários nível III:
a. Se o vendedor vendeu mais de R$210.000,00 a bonificação será de 30%.
b. Se o vendedor vendeu mais de R$250.000,00 a bonificação será de 45%.
c. Se o vendedor vendeu mais de R$500.000,00 mostre um alerta
"O vendedor ${NOME DO VENDEDOR}, nível III, virou o dono da firma!".
d. Se o vendedor vendeu menos de R$100.000,00 mostre um alerta
"O vendedor ${NOME DO VENDEDOR}, nível III, está em risco de virar nível II."

Observação
Quando o funcionário tiver uma bonificação, você deverá exibir na tela um alerta com a seguinte mensagem:
"O vendedor ${NOME DO VENDEDOR}, nível ${NÍVEL DO VENDEDOR}, deverá receber um bonificação de ${VALOR DO AUMENTO}."

Extra:
Adicione um menu com 2 opções:
1 - Calcular Bonificação e
2 - SairO programa deve encerrar apenas quando selecionar a opção de SAIR

Publique o codigo desenvolvimento para o GitHub

*/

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
