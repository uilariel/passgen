/**
 * @file passgen.h
 * @brief gerador de senhas - estrutura dos dados e declaraçoes.
 * @author Luiz Filipe Carvalho Rêgo <luiz.carvalho.097@ufrn.edu.br>
 * @date 16/04/26
 */

#ifndef PASSGEN_H
#define PASSGEN_H

#include <cmath>
#include <iostream>
#include <map>
#include <random>
#include <set>
#include <stdlib.h>
#include <string>
#include <string_view>
#include <vector>
#include <algorithm>

// ============================================================
// Constantes
// ============================================================

constexpr size_t TAMANHO_PADRAO_SENHA{ 7 };  // tamanho padrão da senha caso o usuário não informe

// ============================================================
// enums
// ============================================================

/**
 * @brief representa cada grupo de caracteres disponível
 */
enum class Grupo {
  MINUSCULAS,   // a-z
  MAIUSCULAS,   // A-Z
  DIGITOS,      // 0-9
  LOGOGRAMS,    // # $ % & @ ^ ` ~
  PONTUACAO,    // . , ; :
  ASPAS,        // " '
  BARRAS,       // \ / | _ -
  MATEMATICOS,  // < > * + ! ? =
  PARENTESES    // } { ] [ ) (
};

// ============================================================
// Estruturas dos dados
// ============================================================

/**
 * @brief armazena todas as opções lidas dos argumentos da linha de comando
 */
struct OpcoesDExecucao {
  size_t tamanho_senha{ TAMANHO_PADRAO_SENHA };  // tam desejado da senha
  bool exibir_qualidade{ false };                // se deve exibir qualidade e entropia (-v).
  bool forcar_tamanho{ false };                  // força o tamanho exato mesmo com menos grupos
  std::set<Grupo> grupos;                        // grupos de caracteres selecionados pelo usuário
};

// ============================================================
// Declarações de funções
// ============================================================

/**
 * @brief retorna um mapa de cada grupo para sua string de caracteres correspondente
 * @return std::map<Grupo, std::string> mapa com os caracteres de cada grupo
 */
std::map<Grupo, std::string> obter_caracteres_dos_grupos();

/**
 * @brief exibe a tela de ajuda, com uma mensagem de erro opcional
 * @param mensagem mensagem de erro a exibir antes do texto de ajuda (opcional)
 */
void uso(std::string_view mensagem = "");

/**
 * @brief lê e valida os argumentos da linha de comando, preenchendo as opções
 * @param argc quantidade de argumentos recebidos pelo main()
 * @param argv vetor de argumentos recebidos pelo main()
 * @param opcoes estrutura a ser preenchida com as opções lidas
 */
void validar_argumentos(int argc, char* argv[], OpcoesDExecucao& opcoes);

/**
 * @brief Gera uma senha com base nas opções fornecidas
 * @param opcoes As opções já validadas (tamanho, grupos, etc.)
 * @return std::string A senha gerada
 */
std::string gerar_senha(const OpcoesDExecucao& opcoes);

/**
 * @brief avalia a qualidade de uma senha com base na sua entropia
 * @param senha a senha gerada a ser avaliada
 * @return std::string Uma classificação: "muito fraca", "fraca", "razoável", "boa" ou "muito forte"
 */
std::string qualidade_da_senha(double entropia);

/**
 * @brief calcula a entropia de Shannon de uma senha em bits
 * @param tamanho_pool número de caracteres distintos no pool total utilizado
 * @param tamanho_senha comprimento da senha gerada
 * @return double entropia em bits (tamanho_senha * log2(tamanho_pool))
 */
double calcular_entropia(const OpcoesDExecucao& opcoes);

/**
 * @brief retorna uma string concatenando todos os tipos de caracteres definidos pelo usuario
 * @return std::string com todos caracteres
 */
std::string definir_caracteres(const OpcoesDExecucao& opcoes);

#endif  // PASSGEN_H:
