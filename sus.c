#include <stdio.h>
#include <string.h>
#include <stdlib.h>


struct Paciente {
    char nome[50];
    char CPF[15];
    int idade;
    int prioridade;
    int atendido;
    char sintoma[100];
};


struct PacienteAtendido {
    char nome[50];
    char CPF[15];
    int idade;
    int prioridade;
    int atendido;
    char sintoma[100];
};

void listaAtendidos(struct PacienteAtendido *atendidos, int qtdAtendidos) {
    printf("\n--- Lista de Pacientes Atendidos ---\n");
    
    if (qtdAtendidos == 0) {
        printf("Nenhum paciente foi atendido ainda.\n");
        return;
    }

    for (int i = 0; i < qtdAtendidos; i++) {
        printf("%d. %s | CPF: %s | Idade: %d | Sintoma: %s\n", i + 1, atendidos[i].nome, atendidos[i].CPF, atendidos[i].idade, atendidos[i].sintoma);
    }
}


void atenderPaciente(struct Paciente p[], int *qtd, struct PacienteAtendido **atendidos, int *capacidadeAtendidos, int *verificaCapacidadeAtendidos) {
    if (*qtd == 0) {
        printf("\nNenhum paciente disponivel.\n");
        return;
    }

    int pos = 0;
    int aux = 0;

    printf("\nAtendendo paciente: %s (Prioridade %d)\n", p[pos].nome, p[pos].prioridade);
    printf("\n terminou a consulta? 1 - SIM ; 2 - NAO\n");
    scanf("%d", &aux);
      if (aux == 1) {
       
       
        if (*verificaCapacidadeAtendidos >= *capacidadeAtendidos) {
            *capacidadeAtendidos *= 2;
            *atendidos = realloc(*atendidos, (*capacidadeAtendidos) * sizeof(struct PacienteAtendido));
        }

        strcpy((*atendidos)[*verificaCapacidadeAtendidos].nome, p[pos].nome);
        strcpy((*atendidos)[*verificaCapacidadeAtendidos].CPF, p[pos].CPF);
        (*atendidos)[*verificaCapacidadeAtendidos].idade = p[pos].idade;
        (*atendidos)[*verificaCapacidadeAtendidos].prioridade = p[pos].prioridade;
        (*atendidos)[*verificaCapacidadeAtendidos].atendido = 1;
        strcpy((*atendidos)[*verificaCapacidadeAtendidos].sintoma, p[pos].sintoma);
        (*verificaCapacidadeAtendidos)++;

        printf("Paciente adicionado à lista de atendidos.\n");
    }
if(aux == 2){
    printf("O paciente será encaminhado ao final da fila!");
    struct Paciente temp = p[pos];
    temp.prioridade = 3; 
    for (int j = pos; j < *qtd - 1; j++) {
        p[j] = p[j + 1];
    }
    p[*qtd - 1] = temp;
    
    return;
}
    for (int j = pos; j < *qtd - 1; j++) {
        p[j] = p[j + 1];
    }
    (*qtd)--;

    printf("Paciente atendido e removido da fila.\n");
}

void listarRecursivo(struct Paciente *p, int i, int qtd) {
    if (i >= qtd) return;
    printf("%d. %s | CPF: %s | Idade: %d | Pri: %d | %s\n", i + 1, p[i].nome, p[i].CPF, p[i].idade, p[i].prioridade, p[i].atendido ? "Atendido" : "Aguardando");
    listarRecursivo(p, i + 1, qtd); 
}

void listaPacientes(struct Paciente *p, int qtd) {
    printf("\n--- Lista de Pacientes ---\n");
    if (qtd == 0) {
        printf("Nenhum paciente cadastrado.\n");
        return;
    }
    listarRecursivo(p, 0, qtd); 
}

void ordenacao(struct Paciente *p, int qtd) {
    for (int i = 1; i < qtd; i++) {
        struct Paciente chave = p[i];
        int j = i - 1;
        while (j >= 0 && p[j].prioridade > chave.prioridade) {
            p[j + 1] = p[j];
            j--;
        }
        p[j + 1] = chave;
    }
}

void cadastro(struct Paciente **p, int *qtd, int *capacidade) {
 
    if (*qtd >= *capacidade) {
        *capacidade *= 2;
        *p = (struct Paciente*) realloc(*p, (*capacidade) * sizeof(struct Paciente));
}

    printf("\nNome: "); scanf(" %49[^\n]", (*p)[*qtd].nome);
    printf("CPF: "); scanf(" %14s", (*p)[*qtd].CPF);
    printf("Idade: "); scanf("%d", &(*p)[*qtd].idade);
    printf("Sintoma: "); scanf(" %99[^\n]", (*p)[*qtd].sintoma);
    printf("Prioridade (1-3): "); scanf("%d", &(*p)[*qtd].prioridade);
    (*p)[*qtd].atendido = 0;

    (*qtd)++;
    printf("Paciente cadastrado!\n");
    ordenacao(*p, *qtd);
}


int main() {
    // paciente normal
    struct Paciente *p = NULL;
    int capacidade = 2;
    // paciente normal
    //paciente atendido
    struct PacienteAtendido *atendidos = NULL;
    int capacidadeAtendidos = 2;
    int verificaCapacidadeAtendidos = 0;
    //paciente atendido
    p = (struct Paciente*) malloc(capacidade * sizeof(struct Paciente));
    atendidos = (struct PacienteAtendido*) malloc(capacidadeAtendidos * sizeof(struct PacienteAtendido));
    int qtd = 0, opcao, i;

    do {
        printf("\n==== MENU - Digite o número para acessar ====\n");
        printf("1 - Cadastrar paciente\n");
        printf("2 - Situação de paciente na fila\n");
        printf("3 - Lista de pacientes na fila\n");
        printf("4 - Alterar paciente\n");
        printf("5 - Atender paciente\n");
        printf("6 - Mostrar pacientes atendidos\n");
        printf("0 - Sair\n");
        printf("Escolha: ");
        scanf("%d", &opcao);

        if (opcao == 1) {
         cadastro(&p, &qtd, &capacidade);
        }


        else if (opcao == 2) {
            char nome[50];
            printf("\nNome do paciente: ");
            scanf(" %49[^\n]", nome);
            int achou = 0;
            for (i = 0; i < qtd; i++) {
                if (strcmp(p[i].nome, nome) == 0) {
                    printf("\nNome: %s\nCPF: %s\nIdade: %d\nPrioridade: %d\nSituação: %s\n",
                           p[i].nome, p[i].CPF, p[i].idade, p[i].prioridade,
                           p[i].atendido ? "Atendido" : "Aguardando");
                    achou = 1;
                    break;
                }
            }
            if (!achou) printf("Paciente não encontrado!\n");
        }
        


        else if (opcao == 3) {
            listaPacientes(p, qtd);
        }

    
        else if (opcao == 5) {
            atenderPaciente(p, &qtd, &atendidos, &capacidadeAtendidos, &verificaCapacidadeAtendidos);
        }
        
        else if (opcao == 6) {
    listaAtendidos(atendidos, verificaCapacidadeAtendidos);
}

// foi dificil colocar numa função

else if (opcao == 4) {
            char nome[50];
            printf("\nNome do paciente: ");
            scanf(" %49[^\n]", nome);
            int pos = -1;
            for (i = 0; i < qtd; i++)
                if (strcmp(p[i].nome, nome) == 0) pos = i;

            if (pos == -1) {
                printf("Paciente não encontrado!\n");
                continue;
            }

            int sub;
            printf("\n1 - Alterar informações\n2 - Excluir\n3 - Alterar situação\nEscolha: ");
            scanf("%d", &sub);

            if (sub == 1) {
                int info;
                printf("1-Nome 2-CPF 3-Idade 4-Prioridade: ");
                scanf("%d", &info);
                if (info == 1) { printf("Novo nome: "); scanf(" %49[^\n]", p[pos].nome); }
                else if (info == 2) { printf("Novo CPF: "); scanf(" %14s", p[pos].CPF); }
                else if (info == 3) { printf("Nova idade: "); scanf("%d", &p[pos].idade); }
                else if (info == 4) { printf("Nova prioridade: "); scanf("%d", &p[pos].prioridade); }
                printf("Alterado!\n");
            }

            else if (sub == 2) {
                for (int j = pos; j < qtd - 1; j++) p[j] = p[j + 1];
                qtd--;
                printf("Paciente excluído!\n");
            }

            else if (sub == 3) {
                p[pos].atendido = !p[pos].atendido;
                printf("Situação agora: %s\n", p[pos].atendido ? "Atendido" : "Aguardando");
            }
        }
     // foi dificil colocar numa função

    } while (opcao != 0);
    free(p);
    free(atendidos);
    printf("Encerrando...\n");
    return 0;
    
}