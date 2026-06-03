# Módulo ERP - Controle de Estoque e Balanço Patrimonial (TecnoLog S.A.)

Este projeto consiste em um módulo de sistema ERP desenvolvido em linguagem C para a **TecnoLog S.A.**, uma distribuidora de componentes eletrônicos. O sistema automatiza o levantamento do patrimônio circulante da empresa, eliminando falhas humanas e agilizando o fechamento do balanço patrimonial mensal.

O software foi construído com foco em **gerenciamento eficiente de memória** e **robustez de interface no terminal**, simulando um cenário real de desenvolvimento de software de infraestrutura.

---

## 🚀 Funcionalidades

*   **Menu Interativo:** Navegação simplificada por opções via terminal.
*   **Cadastro Dinâmico:** Permite registrar novos produtos informando nome, quantidade e preço unitário.
*   **Interrupção de Fluxo (Early Exit):** O usuário pode digitar `SAIR` a qualquer momento no nome do produto para encerrar o lote de cadastro antes do previsto, preservando os dados já inseridos.
*   **Validação de Entradas (Anti-Crash):** Sistema protegido contra entradas inválidas de teclado. Se o usuário digitar letras onde o sistema espera números (quantidade ou preço), o programa não quebra e solicita o dado novamente.
*   **Relatório de Estoque Detalhado:** Exibe a listagem dos produtos com quantidades, valores unitários e o subtotal calculado por item.
*   **Cálculo Automatizado de Patrimônio:** Função dedicada para consolidar o valor total financeiro "parado" no armazém.

---

## 🛠️ Conceitos Técnicos Aplicados

O projeto coloca em prática conceitos avançados da linguagem C, essenciais para o entendimento de arquitetura de computadores e performance:

*   **Estruturas de Dados (`struct`):** Agrupamento heterogêneo de dados para modelar o objeto `Item` (nome, quantidade e preço).
*   **Alocação Dinâmica de Memória (`realloc`):** O sistema não possui um tamanho fixo de array. A memória RAM é redimensionada dinamicamente conforme a necessidade de novos cadastros ou quando um cadastro é interrompido, evitando desperdício de recursos.
*   **Aritmética de Ponteiros:** Manipulação e acesso aos dados dos itens diretamente através de deslocamento de ponteiros na memória (`(estoque + i)->membro`), demonstrando o domínio de ponteiros sem o uso da sintaxe padrão de colchetes de arrays.
*   **Gerenciamento de Buffer e Ponteiros Opacos:** Uso de `fgets` combinado com `sscanf` para leitura segura de strings e tratamento do buffer do teclado, eliminando bugs comuns de pulo de linha do `scanf`.
*   **Boa Prática de Memória:** Liberação explícita da memória alocada via `free()` ao encerrar o programa, prevenindo *memory leaks*.

---

## 📋 Exemplo de Execução

**Entrada no Relatório:**
```text
Item A: 10 unidades | R$ 50,00 cada (total R$500.00)
Item B: 5 unidades | R$ 100,00 cada (total R$500.00)