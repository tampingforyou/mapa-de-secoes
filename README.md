![etapa 6 de 7](https://img.shields.io/badge/etapa-06%20%2F%2007-FF405B?style=flat-square)

# mapa de seções

fiz isso pra dar uma olhada nas seções de um .exe ou .dll sem precisar abrir o programa.

mostra onde cada seção começa no arquivo, o endereço relativo à base da imagem (RVA), o tamanho em bytes no disco e as permissões de leitura, escrita e execução. no exemplo, o programa lê o próprio executável.

## como rodar

uso o terminal de desenvolvedor do Visual Studio 2022 (cmd), com C++20 e CMake 3.20 ou mais recente.

```cmd
cmake -S . -B build -G "Visual Studio 17 2022" -A x64
cmake --build build --config Release
build\Release\mapa-de-secoes.exe build\Release\mapa-de-secoes.exe
```

pra rodar os testes, usa `ctest --test-dir build -C Release --output-on-failure`.

