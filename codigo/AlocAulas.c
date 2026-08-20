#include <stdio.h>
#include <stdlib.h>

// Estrutura das disciplinas
typedef struct{
    int id;              // Identificação da disciplina
    int inicio;          // Hora de início 
    int fim;             // Hora de término 
    int tamanho_turma;   // Quantidade de alunos 
}Disciplina;

// Estrutura das salas de aula
typedef struct{
    int id;          // Identificação da sala
    int capacidade;  // Capacidade máxima de alunos
}Sala;

/*
Função para ordenar as disciplinas pelo horário de término (ordenação decrescente)
tam: O número total de disciplinas
v: vetor de disciplinas
*/
void ord_disc_fim(int tam, Disciplina *v){
    Disciplina aux;
    int i, j;
    for (i = 0; i < tam - 1; i++) {
        for (j = 0; j < tam - 1; j++) {
            if (v[j].fim < v[j + 1].fim){
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

/*
Função para ordenar as disciplinas pelo tamanho da turma (ordenação decrescente)
tam: O número total de disciplinas
v: vetor de disciplinas
*/
void ord_disc_tam(int tam, Disciplina *v){
    Disciplina aux;
    int i, j;
    for (i = 0; i < tam - 1; i++){
        for (j = 0; j < tam - 1; j++){
            if (v[j].tamanho_turma < v[j + 1].tamanho_turma){
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

/*
Função para ordenar as salas pela capacidade (ordenação decrescente)
tam: O número total de salas
s: vetor de salas
*/
void ord_salas(int tam, Sala *s){
    Sala aux;
    int i, j;
    for (i = 0; i < tam - 1; i++){
        for (j = 0; j < tam - 1; j++){
            if (s[j].capacidade < s[j + 1].capacidade){
                aux = s[j];
                s[j] = s[j + 1];
                s[j + 1] = aux;
            }
        }
    }
}

/*
Função para alocar as disciplinas nas salas
qtd_disciplinas: número total de disciplinas
disciplinas: vetor de disciplinas
qtd_salas: número total de salas
salas: vetor de salas
*/
void alocar_disciplinas(int qtd_disciplinas, Disciplina *disciplinas, int qtd_salas, Sala *salas){
    ord_disc_fim(qtd_disciplinas, disciplinas); // Ordena as disciplinas pelo término (decrescente)
    ord_salas(qtd_salas, salas); // Ordena as salas pela capacidade (decrescente)

    int *alocacao = (int*) malloc(sizeof(int) * qtd_disciplinas); // Vetor que armazena a alocação das disciplinas (nenhuma alocação inicial)

    for (int i = 0; i < qtd_disciplinas; i++){
        alocacao[i] = -1; // Nenhuma sala alocada
    }

    // Primeira alocação (disciplinas ordenadas por horário de término)
    for (int i = 0; i < qtd_disciplinas; i++){ // Percorre cada disciplina
        for (int j = 0; j < qtd_salas; j++){ // Tenta encontrar uma sala para a disciplina atual
            if (salas[j].capacidade >= disciplinas[i].tamanho_turma){
                int conflito = 0;
                for (int k = 0; k < i; k++){
                    if (alocacao[k] == salas[j].id && ((disciplinas[k].inicio < disciplinas[i].fim && disciplinas[k].fim > disciplinas[i].inicio))) { // Verifica se há conflito de horário com disciplinas já alocadas
                        conflito = 1;
                        break;
                    }
                }
                // Aloca a disciplina na sala se não tiver conflito
                if (!conflito){
                    alocacao[i] = salas[j].id;
                    break;
                }
            }
        }
    }

    // Segunda alocação (disciplinas ordenadas por tamanho de turma)
    ord_disc_tam(qtd_disciplinas, disciplinas); // Ordena as disciplinas pelo tamanho da turma (decrescente)
    for (int i = 0; i < qtd_disciplinas; i++){
        if (alocacao[i] == -1) { // Se a disciplina não foi alocada na primeira passada
            for (int j = 0; j < qtd_salas; j++){
                if (salas[j].capacidade >= disciplinas[i].tamanho_turma){
                    int conflito = 0;
                    for (int k = 0; k < qtd_disciplinas; k++){
                        if (alocacao[k] == salas[j].id && ((disciplinas[k].inicio < disciplinas[i].fim && disciplinas[k].fim > disciplinas[i].inicio))) { // Verifica se há conflito de horário com disciplinas já alocadas
                            conflito = 1;
                            break;
                        }
                    }
                    // Aloca a disciplina na sala se não tiver conflito
                    if (!conflito){
                        alocacao[i] = salas[j].id;
                        break;
                    }
                }
            }
        }
    }

    printf("Ensalamento:\n"); // Resultado da alocação
    for (int i = 0; i < qtd_disciplinas; i++){
        if (alocacao[i] != -1) {
            printf("Disciplina %d alocada na Sala %d\n", disciplinas[i].id, alocacao[i]);
        } else {
            printf("Disciplina %d nao pode ser alocada\n", disciplinas[i].id);
        }
    }

    free(alocacao); 
}

int main(){
    FILE *file = fopen("input.txt", "r"); // Abre o arquivo de entrada
    if (file == NULL){
        printf("Nao foi possivel abrir o arquivo.\n");
        return 1;
    }

    // Move o ponteiro para o final do arquivo
    fseek(file, 0, SEEK_END);

    // Verifica se o arquivo está vazio
    if (ftell(file) == 0){
        printf("O arquivo está vazio.\n");
        fclose(file);
        return 1;
    }

    // Move o ponteiro para o início do arquivo
    rewind(file);

    int qtd_disciplinas;
    fscanf(file, "%d", &qtd_disciplinas); // Lê a quantidade de disciplinas do arquivo

    Disciplina *disciplinas = (Disciplina*) malloc(sizeof(Disciplina) * qtd_disciplinas);

    if (disciplinas == NULL){
        printf("Erro na alocao de disciplinas.\n");
        fclose(file);
        return 1;
    }

    // Lê os dados de cada disciplina do arquivo
    for (int i = 0; i < qtd_disciplinas; i++){
        fscanf(file, "%d %d %d %d", &disciplinas[i].id, &disciplinas[i].inicio, &disciplinas[i].fim, &disciplinas[i].tamanho_turma);
    }

    int qtd_salas;
    fscanf(file, "%d", &qtd_salas); // Lê a quantidade de salas do arquivo

    Sala *salas = (Sala*) malloc(sizeof(Sala) * qtd_salas);
    
    if (salas == NULL){
        printf("Erro na alocacao de salas.\n");
        free(disciplinas);
        fclose(file);
        return 1;
    }

    // Lê os dados de cada sala do arquivo
    for (int i = 0; i < qtd_salas; i++){
        fscanf(file, "%d %d", &salas[i].id, &salas[i].capacidade);
    }

    fclose(file); // Fecha o arquivo

    alocar_disciplinas(qtd_disciplinas, disciplinas, qtd_salas, salas); // Alocar as disciplinas nas salas

    free(disciplinas); // Libera a memória 
    free(salas); // Libera a memória 

    return 0;
}
