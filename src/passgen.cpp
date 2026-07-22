/**
 * @file passgen.cpp
 * @brief Implementação das funções do gerador de senhas.
 * @author Luiz Filipe Carvalho Rêgo <luiz.carvalho.097@ufrn.edu.br> (POE O SEU TBM WILLIAM)
 * @date 17/04/26
 */
#include "passgen.h"

// ============================================================
// obter_caracteres_dos_grupos()
// ============================================================

/**
 * @brief Retorna um mapa associando cada grupo ao seu conjunto de caracteres.
 * @return std::map<Grupo, std::string> Mapa com os caracteres de cada grupo.
 */
std::map<Grupo, std::string> obter_caracteres_dos_grupos() {
  std::map<Grupo, std::string> mapa = { { Grupo::DIGITOS, "0123456789" },
                                        { Grupo::MINUSCULAS, "abcdefghijklmnopqrstuvwxyz" },
                                        { Grupo::MAIUSCULAS, "ABCDEFGHIJKLMNOPQRSTUVWXYZ" },
                                        { Grupo::LOGOGRAMS, "#$%&@^~" },
                                        { Grupo::PONTUACAO, ".,;:" },
                                        { Grupo::ASPAS, R"("')" },
                                        { Grupo::BARRAS, R"(/\|_-)" },
                                        { Grupo::MATEMATICOS, "<>*+!?=" },
                                        { Grupo::PARENTESES, R"({}[]())" } };
  return mapa;
}

double calcular_entropia(const OpcoesDExecucao& opcoes) {
  std::string pool_completa = definir_caracteres(opcoes);
  size_t R = pool_completa.size();
  size_t L = opcoes.tamanho_senha;
  // retornar erro pois nao existe logaritmo de 0;
  if (R == 0) {
    return -1;
  }

  double E = L * std::log2(R);  // propriedade logaritmo
  return E;
}
/**
 * @brief retorna uma string concatenando todos os tipos de caracteres definidos pelo usuario
 * @return std::string com todos caracteres
 */
std::string definir_caracteres(const OpcoesDExecucao& opcoes) {
  std::string Caracteres_da_senha
    = "";  // inicia a string vazia que vai armazenar os caracteres usaveis
  std::map<Grupo, std::string> mapa_temporario = obter_caracteres_dos_grupos();
  for (const Grupo& i : opcoes.grupos) {
    Caracteres_da_senha
      = Caracteres_da_senha
        + mapa_temporario[i];  // concatena a string gerada com os elementos definidos pelo usuario
  }

  return Caracteres_da_senha;
}
/**
 * @brief Gera uma senha com base nas opções fornecidas.
 *        Garante pelo menos um caractere de cada grupo selecionado,
 *        com caracteres distintos dentro de cada grupo sempre que possível.
 * @param opcoes As opções já validadas (tamanho, grupos, etc.).
 * @return std::string A senha gerada.
 */
std::string gerar_senha(const OpcoesDExecucao& opcoes) {
  // CORRIGIDO: substituído rand() por mt19937 com random_device (C++17)
  std::mt19937 gerador{ std::random_device{}() };
 
  std::map<Grupo, std::string> mapa = obter_caracteres_dos_grupos();
 
  // Converte o set de grupos para vetor para indexar por posição
  std::vector<Grupo> grupos_ativos(opcoes.grupos.begin(), opcoes.grupos.end());
  size_t num_grupos = grupos_ativos.size();
 
  if (num_grupos == 0 || opcoes.tamanho_senha == 0) {
    return "";
  }
 
  // Se tamanho < número de grupos, ajusta para garantir 1 char por grupo
  size_t tamanho_final = opcoes.tamanho_senha;
  if (!opcoes.forcar_tamanho && tamanho_final < num_grupos) {
    tamanho_final = num_grupos;
  }
 
  // Distribui os slots igualmente entre os grupos
  size_t base  = tamanho_final / num_grupos;
  size_t sobra = tamanho_final % num_grupos;
 
  std::string senha;
  senha.reserve(tamanho_final);
 
  for (size_t i = 0; i < num_grupos; ++i) {
    std::string pool = mapa[grupos_ativos[i]];
 
    // CORRIGIDO: embaralha o pool do grupo antes de sortear
    // Isso garante distinção: pegar os primeiros n elementos de um pool
    // embaralhado é equivalente a sortear n distintos
    std::shuffle(pool.begin(), pool.end(), gerador);
 
    // Grupos com índice menor que a sobra recebem 1 char extra
    size_t quantidade = base + (i < sobra ? 1 : 0);
 
    for (size_t j = 0; j < quantidade; ++j) {
      // Se precisar de mais chars que o pool tem, repete o ciclo
      // minimizando repetições conforme exigido pelo README
      senha += pool[j % pool.size()];
    }
  }
 
  // Embaralha a senha final para misturar os caracteres dos grupos
  std::shuffle(senha.begin(), senha.end(), gerador);
 
  return senha;
}
std::string qualidade_da_senha(double entropia) {
  std::string classificacao_da_senha = "";
  if (entropia < 0) {
    classificacao_da_senha = "error!";
  } else if (entropia <= 25) {
    classificacao_da_senha = "Very weak";
  } else if (entropia <= 45) {
    classificacao_da_senha = "Weak";
  } else if (entropia <= 80) {
    classificacao_da_senha = "Good";
  } else if (entropia <= 100) {
    classificacao_da_senha = "Strong";
  } else if (entropia <= 120) {
    classificacao_da_senha = "Very Strong";
  } else {
    classificacao_da_senha = "Excellent";
  }

  return classificacao_da_senha;
}
// ============================================================
// ============================================================
