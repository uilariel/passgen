#include <cstdlib>
#include <iostream>
#include "passgen.h"

int main(int argc, char* argv[]) {
  OpcoesDExecucao run_options;  // Stores incoming arguments.
                                // (1) Validate command line arguments.
  std::cout << "Welcome to passgen v 1.0, © DIMAp 2025\n\n";
  validar_argumentos(argc, argv, run_options);
  // (2) Generate password.
  auto password = gerar_senha(run_options);
  std::cout << ">>> The generated password is:\n" << password << "\n\n";
  // (3) Show password quality if requested.
  double entropia = calcular_entropia(run_options);
  if (run_options.exibir_qualidade) {
    std::cout << ">>> Password strength: " << qualidade_da_senha(entropia) << "\n\n"
              << "Entropy: " << int(entropia) << " bits\n";
  }

  return EXIT_SUCCESS;
}
