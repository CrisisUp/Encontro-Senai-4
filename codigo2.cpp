/**
 * ============================================================================
 * PROJETO: Sistema de Gestão de Bonificações de Vendedores
 * FINALIDADE: Estudo de Programação Robusta em C++
 * ============================================================================
 * 
 * CARACTERÍSTICAS PROFISSIONAIS IMPLEMENTADAS:
 * 
 * 1. ORIENTAÇÃO A OBJETOS (POO):
 *    - Uso de 'class' para encapsular dados (nome, nível, vendas) e comportamentos.
 *    - Atributos privados para proteção de estado e métodos públicos para interface.
 * 
 * 2. ROBUSTEZ NA ENTRADA DE DADOS (CLI BLINDADO):
 *    - Substituição de 'cin >>' por 'std::getline'. Isso evita "sujeira" no buffer
 *      do teclado que causa loops infinitos ou atropelos no menu.
 *    - Conversão manual com 'stoi' e 'stod' dentro de blocos 'try-catch' para 
 *      lidar com erros de digitação (letras onde deveria ser números) sem crashar.
 * 
 * 3. SANITIZAÇÃO DE DADOS (DATA CLEANING):
 *    - Lógica personalizada que remove pontos de milhar e converte vírgulas em pontos.
 *    - Permite que o usuário digite "1.200,50", "1200.50" ou "1200 50" com segurança.
 * 
 * 4. FORMATAÇÃO MONETÁRIA BRASILEIRA:
 *    - Algoritmo manual para inserção de pontos de milhar e vírgula decimal (R$ 0.000,00),
 *      já que o C++ padrão não oferece isso de forma nativa e portátil.
 * 
 * 5. SEGURANÇA MATEMÁTICA:
 *    - Uso de 'std::isfinite' para prevenir erros com valores Infinitos (inf) ou 
 *      Indefinidos (NaN) que poderiam quebrar a lógica de cálculo ou exibição.
 * 
 * 6. UX (USER EXPERIENCE) NO TERMINAL:
 *    - Uso de Sequências de Escape ANSI para cores (Verde para sucesso, Vermelho para erro).
 *    - Avisos transparentes quando o sistema precisa interpretar entradas ambíguas.
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>
#include <sstream>
#include <cmath>

// Constantes ANSI para estilização do terminal
const std::string RESET = "\033[0m";
const std::string RED = "\033[31m";
const std::string GREEN = "\033[32m";
const std::string YELLOW = "\033[33m";
const std::string BLUE = "\033[34m";
const std::string BOLD = "\033[1m";

class Vendedor
{
private:
    // Atributos inicializados para prevenir "lixo de memória"
    std::string nome = "";
    int nivel = 0;
    double totalVendas = 0.0;

    /**
     * Formata um double para o padrão monetário brasileiro: R$ 1.234,56
     */
    std::string formatarMoeda(double valor) const
    {
        // Protege a lógica de formatação contra valores matemáticos inválidos
        if (!std::isfinite(valor))
            return "R$ 0,00";

        std::stringstream ss;
        ss << std::fixed << std::setprecision(2) << valor;
        std::string str = ss.str();

        size_t pontoPos = str.find('.');
        if (pontoPos == std::string::npos)
            return "R$ " + str + ",00";

        std::string decimais = str.substr(pontoPos);
        std::string inteiros = str.substr(0, pontoPos);

        decimais[0] = ','; // Troca ponto decimal por vírgula

        std::string inteirosFormatados = "";
        int count = 0;
        
        // Trata números negativos na formatação
        bool negativo = (!inteiros.empty() && inteiros[0] == '-');
        size_t limite = negativo ? 1 : 0;

        // Algoritmo de inserção de pontos de milhar (de trás para frente)
        for (int i = (int)inteiros.length() - 1; i >= (int)limite; i--)
        {
            if (count > 0 && count % 3 == 0)
            {
                inteirosFormatados = "." + inteirosFormatados;
            }
            inteirosFormatados = inteiros[i] + inteirosFormatados;
            count++;
        }

        if (negativo)
            inteirosFormatados = "-" + inteirosFormatados;

        return "R$ " + inteirosFormatados + decimais;
    }

public:
    /**
     * Lê os dados do vendedor garantindo a limpeza do buffer de entrada.
     * Retorna true se a leitura foi completa, false se foi cancelada (EOF).
     */
    bool lerDados()
    {
        std::string linha;

        std::cout << "Digite o nome do vendedor: ";
        if (!std::getline(std::cin, nome))
            return false;
        if (nome.empty())
            nome = "Vendedor Anônimo";

        // Loop de validação para o Nível
        while (true)
        {
            std::cout << "Informe o nível (1, 2 ou 3): ";
            if (!std::getline(std::cin, linha))
                return false;

            try
            {
                nivel = std::stoi(linha); // Converte string para int
                if (nivel >= 1 && nivel <= 3)
                    break;
            }
            catch (...)
            {
                /* Ignora erro de conversão e repete o loop */
            }

            std::cout << YELLOW << "Nível inválido! " << RESET;
        }

        // Loop de validação e limpeza para Vendas
        while (true)
        {
            std::cout << "Digite o total vendido: R$ ";
            if (!std::getline(std::cin, linha)) return false;

            std::string linhaLimpa = "";
            bool teveSujeira = false;
            
            // Filtro de caracteres: remove pontos de milhar e trata vírgula decimal
            for (size_t i = 0; i < linha.length(); ++i)
            {
                char c = linha[i];
                if (c == '.') continue; // Ignora pontos de milhar
                if (c == ',') { linhaLimpa += '.'; continue; } // Converte decimal
                
                if (std::isdigit(c) || c == '-') {
                    linhaLimpa += c;
                } else if (c != ' ' && c != 'R' && c != '$') {
                    teveSujeira = true; // Detectou letras ou símbolos estranhos
                } else if (c == ' ' && i > 0 && i < linha.length() - 1 && 
                           std::isdigit(linha[i-1]) && std::isdigit(linha[i+1])) {
                    teveSujeira = true; // Detectou espaço entre números (ambiguidade)
                }
            }

            try {
                if (linhaLimpa.empty()) throw std::invalid_argument("vazio");
                totalVendas = std::stod(linhaLimpa); // Converte string para double
                
                if (std::isfinite(totalVendas)) {
                    // Feedback de transparência para o usuário
                    if (teveSujeira) {
                        std::cout << YELLOW << "[AVISO] Caracteres ou espaços inesperados foram ignorados." << RESET << "\n";
                        std::cout << BLUE << "[INFO] Valor interpretado: " << formatarMoeda(totalVendas) << RESET << "\n";
                    }
                    break;
                }
            } catch (...) { /* Captura qualquer erro de conversão */ }

            std::cout << RED << "[ERRO] Valor de vendas inválido! " << RESET;
        }

        return true;
    }

    /**
     * Aplica as regras de negócio baseadas no nível e volume de vendas.
     */
    void processarRegras() const
    {
        double percentualBonificacao = 0.0;
        bool temBonificacao = false;

        // Lógica Nível I (Romano I)
        if (nivel == 1)
        {
            if (totalVendas > 80000.00)
                std::cout << GREEN << "\n[ALERTA] O vendedor nível I, " << nome << ", foi promovido ao nível II.\n" << RESET;
            else if (totalVendas < 5000.00)
                std::cout << RED << "\n[ALERTA] O vendedor nível I, " << nome << ", está em risco de demissão.\n" << RESET;

            if (totalVendas > 50000.00) { percentualBonificacao = 0.35; temBonificacao = true; }
            else if (totalVendas > 20000.00) { percentualBonificacao = 0.20; temBonificacao = true; }
        }
        // Lógica Nível II (Romano II)
        else if (nivel == 2)
        {
            if (totalVendas > 200000.00)
                std::cout << GREEN << "\n[ALERTA] O vendedor nível II, " << nome << ", foi promovido ao nível III.\n" << RESET;
            else if (totalVendas < 50000.00)
                std::cout << RED << "\n[ALERTA] O vendedor nível II, " << nome << ", está em risco de virar nível I.\n" << RESET;

            if (totalVendas > 120000.00) { percentualBonificacao = 0.40; temBonificacao = true; }
            else if (totalVendas > 90000.00) { percentualBonificacao = 0.25; temBonificacao = true; }
        }
        // Lógica Nível III (Romano III)
        else if (nivel == 3)
        {
            if (totalVendas > 500000.00)
                std::cout << BOLD << GREEN << "\n[ALERTA] O vendedor nível III, " << nome << ", virou o dono da firma!\n" << RESET;
            else if (totalVendas < 100000.00)
                std::cout << RED << "\n[ALERTA] O vendedor nível III, " << nome << ", está em risco de virar nível II.\n" << RESET;

            if (totalVendas > 250000.00) { percentualBonificacao = 0.45; temBonificacao = true; }
            else if (totalVendas > 210000.00) { percentualBonificacao = 0.30; temBonificacao = true; }
        }

        // Exibição Final formatada com nível em Romano
        if (temBonificacao)
        {
            const std::string niveisRomanos[] = {"", "I", "II", "III"};
            double valorAumento = totalVendas * percentualBonificacao;
            std::cout << GREEN << "\n[ALERTA] \"O vendedor nível " << niveisRomanos[nivel] << ", " << nome
                      << ", deverá receber um bonificação de " << formatarMoeda(valorAumento) << ".\"\n" << RESET;
        }
    }
};

int main()
{
    // Configura o console para saídas numéricas padrão
    std::cout << std::fixed << std::setprecision(2);
    Vendedor vendedor;
    std::string entradaMenu;

    // Loop principal (Menu)
    while (true)
    {
        std::cout << BOLD << "\n===============================\n";
        std::cout << "1 - Calcular Bonificação\n";
        std::cout << "2 - Sair\n";
        std::cout << "Escolha uma opção: " << RESET;

        // Leitura protegida da linha inteira
        if (!std::getline(std::cin, entradaMenu))
            break;

        if (entradaMenu == "1")
        {
            std::cout << BOLD << "===============================\n\n" << RESET;
            if (vendedor.lerDados())
                vendedor.processarRegras();
            else
                std::cout << YELLOW << "\n[AVISO] Operação cancelada.\n" << RESET;
        }
        else if (entradaMenu == "2")
        {
            std::cout << "Encerrando o programa...\n";
            break;
        }
        else
        {
            std::cout << RED << "Opção inválida! Tente novamente.\n" << RESET;
        }
    }

    return 0;
}
