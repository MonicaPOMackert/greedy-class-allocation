# greedy-class-allocation
# Alocação Otimizada de Aulas

Projeto desenvolvido para a disciplina de Estrutura de Dados II. O objetivo é automatizar e otimizar o ensalamento de uma instituição de ensino, evitando superlotação, salas subutilizadas e conflitos de horários.

## Sobre o Projeto
A alocação de disciplinas em salas de aula com diferentes capacidades e horários é um desafio real de gestão. Para solucionar este problema de otimização, o projeto implementa uma **heurística gulosa (Greedy Algorithm)** desenvolvida em linguagem C.

O algoritmo toma decisões locais ótimas a cada passo, com a expectativa de alcançar uma solução global satisfatória que minimize o número de salas utilizadas, atendendo a todas as restrições.

## Metodologia e Funcionamento
O algoritmo realiza os seguintes passos para o ensalamento:
1. **Modelagem e Leitura:** Os dados de disciplinas e salas são lidos de um arquivo de texto e armazenados em *structs*.
2. **Ordenação Dupla:** 
   * As disciplinas são ordenadas de forma decrescente pelo horário de término (usando *Bubble Sort*).
   * As salas são ordenadas de forma decrescente por capacidade.
3. **Primeira Alocação:** Tenta alocar as disciplinas nas salas compatíveis, verificando a capacidade e garantindo que não haja sobreposição de horários (conflitos).
4. **Reordenação e Segunda Alocação:** As disciplinas que não puderam ser alocadas inicialmente são reordenadas pelo tamanho da turma (decrescente) e passam por uma nova tentativa de alocação.

### Análise de Complexidade
*   **Tempo:** A complexidade de tempo total do código é de $O(N^3)$, impulsionada pelos laços aninhados durante a verificação de conflitos e as etapas de ordenação quadrática.
*   **Espaço:** A complexidade de espaço é de $O(N)$, pois o algoritmo aloca dinamicamente vetores proporcionais à quantidade de disciplinas ($N$) e salas ($M$).

## Como Executar

### Pré-requisitos
*   Um ambiente de desenvolvimento configurado para compilar C (ex: GCC, Visual Studio Code ou CodeBlocks).

### Configuração do Arquivo de Entrada
Crie um arquivo chamado `input.txt` no mesmo diretório do executável contendo os dados no seguinte formato[cite: 19]:
*   `n` (Número total de disciplinas)[cite: 19]
*   Para cada disciplina, uma linha com: `id` `início` `fim` `tamanho_da_turma`[cite: 16, 19]
*   `m` (Número total de salas)[cite: 19]
*   Para cada sala, uma linha com: `id` `capacidade`[cite: 16, 19]

**Exemplo de `input.txt`:**
```text
5
1 8 10 30
2 10 12 20
3 9 11 25
4 11 13 15
5 12 14 35
3
1 40
2 25
3 20
