# 📦 Sistema de Controle de Estoque

Sistema de controle de estoque desenvolvido em **linguagem C**, com funcionalidades para cadastro de produtos, gerenciamento de quantidades, registro de vendas e histórico de movimentações.

## 🚀 Funcionalidades

- Cadastro de produtos com código, nome, quantidade e preço.
- Listagem de todos os produtos cadastrados.
- Consulta do valor individual e total do estoque.
- Alerta de estoque baixo (quantidade menor ou igual a 500 unidades).
- Adição e remoção de produtos do estoque.
- Registro de vendas com cálculo automático do valor.
- Atualização automática da quantidade após as vendas.
- Histórico de entradas, saídas e vendas realizadas.
- Validação de dados para evitar operações inválidas.

## 🛠️ Tecnologias utilizadas

- Linguagem C
- Biblioteca `stdio.h`
- GCC (compilador C)

## 📂 Estrutura do projeto

```text
controle-de-estoque/
│
├── estoque.c
└── README.md
```

## ⚙️ Como executar

**1. Clone o repositório:**

```bash
git clone URL_DO_REPOSITORIO
```

**2. Acesse a pasta do projeto:**

```bash
cd controle-de-estoque
```

**3. Compile o código:**

```bash
gcc estoque.c -o estoque
```

**4. Execute o programa:**

Linux:
```bash
./estoque
```

Windows:
```bash
estoque.exe
```

## 💻 Menu do sistema

```text
===== CONTROLE DE ESTOQUE =====
1 - Cadastrar produto
2 - Listar produtos
3 - Atualizar quantidade
4 - Registrar venda
5 - Historico de movimentacoes
0 - Sair
```

## 📌 Observações

- O sistema suporta até 10.000 produtos.
- O histórico suporta até 10.000 movimentações.
- Os dados são armazenados temporariamente na memória.
- As informações não são mantidas após o encerramento do programa.

## 🎯 Objetivo

Projeto desenvolvido com o objetivo de praticar os fundamentos da programação em C, incluindo funções, vetores, matrizes, ponteiros, estruturas condicionais e estruturas de repetição.

---

**Desenvolvido em C | Projeto acadêmico**
