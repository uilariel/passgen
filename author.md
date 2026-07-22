# Introduction

<!-- TODO -->

O passgen é um gerador de senhas via linha de comando (CLI). O programa permite ao usuário configurar o tamanho da senha e escolher quais grupos de caracteres devem compô-la, como letras minúsculas, maiúsculas, dígitos, símbolos matemáticos, entre outros.
A qualidade da senha gerada é avaliada com base no cálculo de entropia de Shannon.

# Author(s)

<!-- TODO -->
Luiz Filipe Carvalho Rêgo | luiz.carvalho.097@ufrn.edu.br
William Ariel de Souza e Silva |ariel.souza.127@ufrn.edu.br
Indique o nome do autor e email.

# Problems found or limitations

<!-- TODO -->

A flag -fstandalone-debug presente no CMakeLists.txt original é exclusiva do compilador Clang e não é reconhecida pelo GCC (Windows).
Para Linux, não há nenhum problema compilando com essa flag.

A função gerar_senha() foi revisada para utilizar std::mt19937 com std::random_device no lugar de rand(), garantindo aleatoriedade de qualidade conforme recomendado pelo C++17. Também foi corrigida para garantir distinção de caracteres dentro de cada grupo, usando std::shuffle no pool de cada grupo antes da seleção.

No arquivo de UI, a mensagem de boas vindas é impressa pela função uso() e na outra vez na main.cpp.
Decidi não remover já que o professor pedia aquele formato, mas vale lembrar que isso ocorre.

Inicialmente, foi complicado entender o map, pois foi algo que eu nunca havia usado ativamente antes,
mas apos assistir algumas aulas e ler o cpp reference, ela conseguiu ser usada com exito para selecionar os 
grupos de caracteres escolhidos pelo usuario e concatena-los em apenas uma string.



# Grading

<!-- TODO -->

Preencha os itens que você implementou, indicando qual a nota esperada para cada item.

| Item                                             | Valor máximo | Valor esperado |
| ------------------------------------------------ | :----------: | :------------: |
| Interface de acordo com o especificado           |      20      |      18          |
| Seleciona caracteres dos grupos adequadamente    |      15      |      13          |
| Apresenta a tela de ajuda quando solicitado      |      5       |      5          |
| Trata os erros de entrada corretamente           |      12      |      10          |
| Avalia a qualidade da senha com 5 categorias     |      10      |      10          |
| Implementa os 9 grupos de caracteres solicitados |      18      |      18          |
| Utiliza corretamente a aleatoriedade             |      10      |      10          |

# Compiling and Runnig

<!-- TODO -->

CMake 4.0+
Compilador C++ com suporte pra C++17 (Clang ou GCC)
Ninja ou Make
compilando:
(quem for usar pelo windows, tem que comentar a linha target_compile_options)
mkdir build
cd build
cmake ..
ninja
executando:
./passgen -h //janela de ajuda
./passgen --len 10 --lower --upper //senha de 10 caracteres com letras minúsculas e maiúsculas
./passgen --len 15 --all-groups --verbose //senha de 15 caracteres com todos os grupos e exibição de qualidade
./passgen --len 20 -ludm --braces --verbose //flasg combinadas
./passgen.exe --len 15 --all-groups --verbose //usar essa no windows (por conta do .exe)
