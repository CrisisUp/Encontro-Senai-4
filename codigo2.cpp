#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

// Estrutura para armazenar e processar os dados do vendedor
class Vendedor
{
private:
    std::string nome;
    int nivel;
    double totalVendas;

public:
    void lerDados()
    {
        // Limpa o buffer de entradas anteriores
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        std::cout << "Digite o nome do vendedor: ";
        std::getline(std::cin, nome);

        while (true)
        {
            std::cout << "Informe o nível (1, 2 ou 3): ";
            if (std::cin >> nivel && nivel >= 1 && nivel <= 3)
            {
                break;
            }

            std::cout << "Nível inválido! ";
            std::cin.clear(); // Limpa estado de erro se o usuário digitar letras
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        }

        std::string entradaVendas;
        std::cout << "Digite o total vendido pelo vendedor: R$ ";
        std::cin >> entradaVendas;

        // Substitui vírgula por ponto para permitir que std::stod funcione
        for (char &c : entradaVendas)
        {
            if (c == ',')
                c = '.';
        }

        try
        {
            totalVendas = std::stod(entradaVendas);
        }
        catch (...)
        {
            totalVendas = 0.0;
            std::cout << "[ERRO] Valor de vendas inválido. Definido como R$0.00 por segurança.\n";
        }
    }

    void processarRegras() const
    {
        double percentualBonificacao = 0.0;
        bool temBonificacao = false;

        if (nivel == 1)
        {
            // Regras Nível I
            if (totalVendas > 80000.00)
            {
                std::cout << "\n[ALERTA] O vendedor nível I, " << nome << ", foi promovido ao nível II.\n";
            }
            else if (totalVendas < 50000.00)
            {
                std::cout << "\n[ALERTA] O vendedor nível I, " << nome << ", está em risco de demissão.\n";
            }

            if (totalVendas > 50000.00)
            {
                percentualBonificacao = 0.35;
                temBonificacao = true;
            }
            else if (totalVendas > 20000.00)
            {
                percentualBonificacao = 0.20;
                temBonificacao = true;
            }
        }
        else if (nivel == 2)
        {
            // Regras Nível II
            if (totalVendas > 200000.00)
            {
                std::cout << "\n[ALERTA] O vendedor nível II, " << nome << ", foi promovido ao nível III.\n";
            }
            else if (totalVendas < 50000.00)
            {
                std::cout << "\n[ALERTA] O vendedor nível II, " << nome << ", está em risco de virar nível I.\n";
            }

            if (totalVendas > 120000.00)
            {
                percentualBonificacao = 0.40;
                temBonificacao = true;
            }
            else if (totalVendas > 90000.00)
            {
                percentualBonificacao = 0.25;
                temBonificacao = true;
            }
        }
        else if (nivel == 3)
        {
            // Regras Nível III
            if (totalVendas > 500000.00)
            {
                std::cout << "\n[ALERTA] O vendedor nível III, " << nome << ", virou o dono da firma!\n";
            }
            else if (totalVendas < 100000.00)
            {
                std::cout << "\n[ALERTA] O vendedor nível III, " << nome << ", está em risco de virar nível II.\n";
            }

            if (totalVendas > 250000.00)
            {
                percentualBonificacao = 0.45;
                temBonificacao = true;
            }
            else if (totalVendas > 210000.00)
            {
                percentualBonificacao = 0.30;
                temBonificacao = true;
            }
        }

        // Exibe a bonificação se o funcionário atingiu os requisitos de vendas
        if (temBonificacao)
        {
            double valorAumento = totalVendas * percentualBonificacao;
            std::cout << std::fixed << std::setprecision(2);
            std::cout << "\n[ALERTA] \"O vendedor nível " << nivel << ", " << nome << ", deverá receber um bonificação de R$" << valorAumento << ".\"\n";
        }
    }
};

int main()
{
    // Configura o console para exibir saídas com pontos decimais adequados
    std::cout << std::fixed << std::setprecision(2);

    int opcao = 0;
    Vendedor vendedor;

    do
    {
        std::cout << "\n===============================\n";
        std::cout << "1 - Calcular Bonificação\n";
        std::cout << "2 - Sair\n";
        std::cout << "Escolha uma opção: ";

        // Validação da entrada do menu para evitar loop infinito
        if (!(std::cin >> opcao))
        {
            std::cout << "Entrada inválida! Digite apenas números.\n";
            std::cin.clear();                                                   // Limpa o estado de erro
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Limpa o buffer
            continue;                                                           // Reinicia o loop do menu
        }

        std::cout << "===============================\n\n";

        switch (opcao)
        {
        case 1:
            vendedor.lerDados();
            vendedor.processarRegras();
            break;
        case 2:
            std::cout << "Encerrando o programa...\n";
            break;
        default:
            std::cout << "Opção inválida! Tente novamente.\n";
            break;
        }
    } while (opcao != 2);

    return 0;
}