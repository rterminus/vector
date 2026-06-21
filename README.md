# Identificação Pessoal

Preencha os dados abaixo para identificar a autoria do trabalho.

- Annita Aquino Freitas
  annitaaquino@gmail.com
- Luiz Renan da Silva Pontes
  luizrenanpontes@gmail.com

# Descrição do Projeto

Este projeto implementa a estrutura de dados genérica `sc::vector`, baseada no contêiner `std::vector` da biblioteca padrão do C++. Ele gerencia um array alocado dinâmicamente e tem suporte a iteradores customizados, permitindo acesso em tempo constante, redimensionamento automático de capacidade e operações de inserção/remoção baseadas em posições ou intervalos.

# Limitações e Problemas Conhecidos

Não há nenhum problema conhecido em termos de testes unitários, porém reconhece-se a utilização de ponteiros brutos (ex.: `value_type* m_storage`) em detrimento de `std::unique_ptr`. O uso de "pointeiros clássicos" foi uma escolha de design, apesar de reconhecer que utilizar _smart pointers_ seria interessante.

# Como Compilar e Rodar

Para compilar e executar os testes, utilize o `cmake` e um compilador de C++ instalado. Execute os seguintes comandos no terminal no diretório raiz do projeto:

```bash
cmake -S . -B build
cmake --build build
./build/run_tests
```

# Indique quais métodos das classes abaixo foram implementados

## Implementação do Vector

**Special members (21 credits)**

- [x] Regular constructor (3 credits)
- [x] Destructor (3 credits)
- [x] Copy constructor (3 credits)
- [x] Constructor from range (3 credits)
- [x] Constructor from initialize list (3 credits)
- [x] Assignment operator (x 2) (6 credits)

**Iterator methods (4 credits)**

- [x] `begin()` (1 credits)
- [x] `end()` (1 credits)
- [x] `cbegin()` (1 credits)
- [x] `cend()` (1 credits)

**Capacity methods (3 credits)**

- [x] `empty()` (1 credits);
- [x] `size()` (1 credits);
- [x] `capacity()` (1 credits);

**Modifiers methods (52 credits)**

- [x] `clear()` (1 credits)
- [x] `push_back()` (3 credits)
- [x] `pop_back()` (3 credits)
- [x] `insert()` \times 6 (18 credits)
- [x] `reserve()` (3 credits)
- [x] `shrink_to_fit()` (3 credits)
- [x] `assign()` \times 3 (9 credits)
- [x] `erase()` \times 4 (12 credits)

**Element access methods (10 credits)**

- [x] `front()` (1 credits)
- [x] `back()` (1 credits)
- [x] `operator[]()` \times 2 (4 credits)
- [x] `at()` \times 2 (4 credits)

**Operators (2 credits)**

- [x] `operator==()` (1 credits)
- [x] `operator!=()` (1 credits)

## Implementação do Iterator

**Special members (3 credits)**

- [x] Regular constructor (1 credits)
- [x] Copy constructor (1 credits)
- [x] Assignment operator (1 credits)

**Navigation methods (17 credits)**

- [x] increment operator `++it` and `it++` (2 credits)
- [x] decrement operator `--it` and `it--` (2 credits)
- [x] forward jump operator `it + n` or `n + it` (2 credits)
- [x] backward jump operator `it - n` (1 credits)
- [x] forward self jump operator `it += n` ($2$ credits);
- [x] backward self jump operator `it -= n` ($2$ credits);
- [x] difference between iterators `it1-it2` (1 credits)
- [x] dereference operator `*it` (1 credits)
- [x] equality/difference operators `it1==it2` and `it1!=it2` (2 credits)
- [x] greater/less than operators `it1<it2` and `it1>it2` ($2$ credits);

---

&copy; DIMAp/UFRN 2021.
