#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

/**
 * Programa: Sistema de Avaliação de Desempenho de Vendedores
 * Descrição: Versão corrigida e estruturada do enontro4.cpp
 */

int main()
{
    // Configuração de exibição para 2 casas decimais
    cout << fixed << setprecision(2);

    int opcao = 0;

    do
    {
        cout << "\n=======================================\n";
        cout << "   SISTEMA DE BONIFICAÇÃO DE VENDAS\n";
        cout << "=======================================\n";
        cout << "1 - Calcular Bonificação\n";
        cout << "2 - Sair\n";
        cout << "Escolha uma opção: ";

        if (!(cin >> opcao))
        {
            cout << "\n[ERRO] Entrada inválida! Digite apenas o número da opção.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (opcao == 1)
        {
            // Limpa buffer para usar getline
            cin.ignore(numeric_limits<streamsize>::max(), '\n');

            string nome;
            int nivel;
            string entradaVendas;
            double valorVendas = 0.0;
            double bonificacao = 0.0;
            double percentual = 0.0;
            bool temBonificacao = false;

            cout << "\nDigite o nome do vendedor: ";
            getline(cin, nome);

            while (true)
            {
                cout << "Informe o nível (1, 2 ou 3): ";
                if (cin >> nivel && nivel >= 1 && nivel <= 3)
                    break;

                cout << "[ERRO] Nível inválido! ";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }

            cout << "Informe o valor total de vendas: R$";
            cin >> entradaVendas;

            // Tratamento de vírgula para ponto
            for (char &c : entradaVendas)
            {
                if (c == ',')
                    c = '.';
            }

            try
            {
                valorVendas = stod(entradaVendas);
            }
            catch (...)
            {
                valorVendas = 0.0;
                cout << "[AVISO] Valor de vendas inválido. Considerando R$0.00.\n";
            }

            // --- PROCESSAMENTO DAS REGRAS ---

            if (nivel == 1)
            {
                // Alertas
                if (valorVendas > 80000.00)
                    cout << "\n[PROMOÇÃO] O vendedor " << nome << ", nível I foi promovido ao nível II.\n";
                else if (valorVendas < 5000.00)
                    cout << "\n[ALERTA] O vendedor " << nome << ", nível I, está em risco de demissão.\n";

                // Bonificação (Verificamos do maior para o menor para evitar erro de lógica)
                if (valorVendas > 50000.00)
                {
                    percentual = 0.35;
                    temBonificacao = true;
                }
                else if (valorVendas > 20000.00)
                {
                    percentual = 0.20;
                    temBonificacao = true;
                }
            }
            else if (nivel == 2)
            {
                // Alertas
                if (valorVendas > 200000.00)
                    cout << "\n[PROMOÇÃO] O vendedor " << nome << ", nível II, foi promovido ao nível III.\n";
                else if (valorVendas < 50000.00)
                    cout << "\n[ALERTA] O vendedor " << nome << ", nível II, está em risco de virar nível I.\n";

                // Bonificação
                if (valorVendas > 120000.00)
                {
                    percentual = 0.40;
                    temBonificacao = true;
                }
                else if (valorVendas > 90000.00)
                {
                    percentual = 0.25;
                    temBonificacao = true;
                }
            }
            else if (nivel == 3)
            {
                // Alertas
                if (valorVendas > 500000.00)
                    cout << "\n[CONQUISTA] O vendedor " << nome << ", nível III, virou o dono da firma!\n";
                else if (valorVendas < 100000.00)
                    cout << "\n[ALERTA] O vendedor " << nome << ", nível III, está em risco de virar nível II.\n";

                // Bonificação
                if (valorVendas > 250000.00)
                {
                    percentual = 0.45;
                    temBonificacao = true;
                }
                else if (valorVendas > 210000.00)
                {
                    percentual = 0.30;
                    temBonificacao = true;
                }
            }

            // Exibição do Resultado Final
            if (temBonificacao)
            {
                bonificacao = valorVendas * percentual;
                cout << "\n[RESULTADO] O vendedor " << nome << ", nível " << nivel
                     << ", deverá receber uma bonificação de R$" << bonificacao << ".\n";
            }
            else
            {
                cout << "\n[INFO] O vendedor " << nome << " não atingiu o valor mínimo para bonificação.\n";
            }
        }
        else if (opcao == 2)
        {
            cout << "\nEncerrando o programa... Até logo!\n";
        }
        else
        {
            cout << "\n[ERRO] Opção inválida! Escolha 1 ou 2.\n";
        }

    } while (opcao != 2);

    return 0;
}
