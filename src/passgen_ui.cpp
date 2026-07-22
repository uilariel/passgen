/**
 * @file passgen_ui.cpp
 * @brief Implementação das funções de interface com o usuário:
 *        tela de ajuda e leitura/validação dos argumentos da linha de comando.
 * @author Luiz Filipe Carvalho Rêgo <luiz.carvalho.097@ufrn.edu.br>
 * @date 2025
 */

#include "passgen.h"
#include <iostream>
#include <stdexcept>
#include <string>

// ============================================================
// uso()
// ============================================================

/**
 * @brief exibe a tela de ajuda. Se uma mensagem de erro for passada,
 *        ela é exibida antes do texto de ajuda e o programa encerra
 *        com código de erro
 * @param mensagem mensagem de erro opcional
 */
void uso(std::string_view mensagem) {
  //se houver mensagem de erro, exibe antes da ajuda
  if (!mensagem.empty()) {
    std::cerr << "\n!!! Erro: " << mensagem << "\n\n";
  }

  //texto de ajuda (formato q Selan exigiu)
  std::cout
    << "-- Welcome to passgen v 1.0, © DIMAp --\n\n"
    << "This program generates passwords of specific length\n"
    << "based on the selection of groups of characters.\n\n"
    << "Usage: passgen [<options>]\n"
    << "  --len n            Size of the password (default is 7).\n"
    << "  -l, --lower        Add random characters from [a-z].\n"
    << "  -u, --upper        Add random characters from [A-Z].\n"
    << "  -d, --digits       Add random characters from [0-9].\n"
    << "  -o, --logograms    Add random characters from [#$%&@^`~].\n"
    << "  -p, --punctuation  Add random characters from [.,;:].\n"
    << "  -q, --quotes       Add random characters from [\"'].\n"
    << "  -s, --slashes      Add random characters from [\\/|_-].\n"
    << "  -m, --math         Add random characters from [*+!?=].\n"
    << "  -b, --braces       Add random characters from [{}[]()].\n"
    << "  -a, --all-groups   Add random characters from all the above groups.\n"
    << "  -v, --verbose      Prints extra information besides the password.\n"
    << "  -h, --help         Show this help screen.\n";

  //se havia erro, encerra o programa com falha
  if (!mensagem.empty()) {
    std::exit(EXIT_FAILURE);
  }
}

// ============================================================
// função auxiliar: processar flags curtas combinadas
// ex: "-ludm" ativa Lower, Upper, Digits e Math de uma vez
// ============================================================

/**
 * @brief processa uma string de flags curtas combinadas (ex: "-ludm")
 *        e adiciona os grupos correspondentes às opções
 * @param flags string com as letras das flags (sem o '-' inicial)
 * @param opcoes estrutura de opções a ser preenchida
 */
static void processar_flags_combinadas(const std::string& flags, OpcoesDExecucao& opcoes) {
  for (char c : flags) {
    switch (c) {
      case 'l': opcoes.grupos.insert(Grupo::MINUSCULAS);   break;
      case 'u': opcoes.grupos.insert(Grupo::MAIUSCULAS);   break;
      case 'd': opcoes.grupos.insert(Grupo::DIGITOS);      break;
      case 'o': opcoes.grupos.insert(Grupo::LOGOGRAMS);    break;
      case 'p': opcoes.grupos.insert(Grupo::PONTUACAO);    break;
      case 'q': opcoes.grupos.insert(Grupo::ASPAS);        break;
      case 's': opcoes.grupos.insert(Grupo::BARRAS);       break;
      case 'm': opcoes.grupos.insert(Grupo::MATEMATICOS);  break;
      case 'b': opcoes.grupos.insert(Grupo::PARENTESES);   break;
      case 'a':
        //-a ativa todos os grupos de uma vez
        opcoes.grupos.insert(Grupo::MINUSCULAS);
        opcoes.grupos.insert(Grupo::MAIUSCULAS);
        opcoes.grupos.insert(Grupo::DIGITOS);
        opcoes.grupos.insert(Grupo::LOGOGRAMS);
        opcoes.grupos.insert(Grupo::PONTUACAO);
        opcoes.grupos.insert(Grupo::ASPAS);
        opcoes.grupos.insert(Grupo::BARRAS);
        opcoes.grupos.insert(Grupo::MATEMATICOS);
        opcoes.grupos.insert(Grupo::PARENTESES);
        break;
      case 'v': opcoes.exibir_qualidade = true; break;
      case 'h': uso(); std::exit(EXIT_SUCCESS);
      default:
        uso("Opção inválida: -" + std::string(1, c));
    }
  }
}

// ============================================================
// validar_argumentos()
// ============================================================

/**
 * @brief lê e valida todos os argumentos da linha de comando.
 *        Preenche a struct OpcoesDExecucao com os valores lidos.
 *        Em caso de erro, exibe mensagem e encerra o programa
 * @param argc quantidade de argumentos
 * @param argv vetor de argumentos
 * @param opcoes estrutura a ser preenchida
 */
void validar_argumentos(int argc, char* argv[], OpcoesDExecucao& opcoes) {
  //percorre todos os argumentos passados pelo usuário
  for (int i = 1; i < argc; ++i) {
    std::string arg{ argv[i] };

    // ---- Opções longas (começam com "--") ----
    if (arg.substr(0, 2) == "--") {
      if      (arg == "--lower")       opcoes.grupos.insert(Grupo::MINUSCULAS);
      else if (arg == "--upper")       opcoes.grupos.insert(Grupo::MAIUSCULAS);
      else if (arg == "--digits")      opcoes.grupos.insert(Grupo::DIGITOS);
      else if (arg == "--logograms")   opcoes.grupos.insert(Grupo::LOGOGRAMS);
      else if (arg == "--punctuation") opcoes.grupos.insert(Grupo::PONTUACAO);
      else if (arg == "--quotes")      opcoes.grupos.insert(Grupo::ASPAS);
      else if (arg == "--slashes")     opcoes.grupos.insert(Grupo::BARRAS);
      else if (arg == "--math")        opcoes.grupos.insert(Grupo::MATEMATICOS);
      else if (arg == "--braces")      opcoes.grupos.insert(Grupo::PARENTESES);
      else if (arg == "--verbose")     opcoes.exibir_qualidade = true;
      else if (arg == "--help")        { uso(); std::exit(EXIT_SUCCESS); }
      else if (arg == "--all-groups") {
        opcoes.grupos.insert(Grupo::MINUSCULAS);
        opcoes.grupos.insert(Grupo::MAIUSCULAS);
        opcoes.grupos.insert(Grupo::DIGITOS);
        opcoes.grupos.insert(Grupo::LOGOGRAMS);
        opcoes.grupos.insert(Grupo::PONTUACAO);
        opcoes.grupos.insert(Grupo::ASPAS);
        opcoes.grupos.insert(Grupo::BARRAS);
        opcoes.grupos.insert(Grupo::MATEMATICOS);
        opcoes.grupos.insert(Grupo::PARENTESES);
      }
      else if (arg == "--len") {
        //--len precisa de um número logo depois
        if (i + 1 >= argc) {
          uso("--len requer um número inteiro como argumento.");
        }
        ++i; //avança para o próximo argv (o número)
        std::string prox{ argv[i] };

        //verifica se é realmente um número
        try {
          int tamanho = std::stoi(prox);
          if (tamanho <= 0) {
            uso("O tamanho da senha deve ser um número positivo.");
          }
          opcoes.tamanho_senha = static_cast<size_t>(tamanho);
        } catch (...) {
          uso("Argumento inválido para --len: \"" + prox + "\" não é um inteiro.");
        }
      }
      else {
        //opção longa desconhecida
        uso("Opção inválida: " + arg);
      }
    }

    // ---- Opções curtas (começam com "-") ----
    else if (arg.size() > 1 && arg[0] == '-') {
      //td após o '-' são flags combinadas (ex: "-lud")
      std::string flags = arg.substr(1);

      if (flags.empty()) {
        //usuário digitou só "-" sem nada depois
        uso("Opção inválida: \"-\" sem letra de flag.");
      }

      processar_flags_combinadas(flags, opcoes);
    }

    // ---- Argumento sem '-' (inválido) ----
    else {
      uso("Argumento desconhecido: \"" + arg + "\".");
    }
  }

  //se nenhum grupo foi selecionado, usa minúsculas por padrão (conforme README)
  if (opcoes.grupos.empty()) {
    opcoes.grupos.insert(Grupo::MINUSCULAS);
  }
}