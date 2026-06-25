#include <stdio.h>
#include <stdlib.h>
#include <memory.h>
#include <vector>
#include <time.h>
#include <omp.h>

#include "pmm.h"

#define MAX(X,Y) ((X > Y) ? X : Y)

const int ALFA = 10;
const int BETA = 100;

int main()
{
    srand(time(NULL));

    char aux[50];
    strcpy(aux, "pmm1.txt");
    ler_instancia(aux);
    //strcpy(aux, "teste.txt");
    testar_instancia(aux);

    SolucaoBIN sb;
    memset(&sb.mat_sol, 0, sizeof(sb.mat_sol));
    sb.mat_sol[0][0] = -1;
    sb.mat_sol[1][0] = -1;
    sb.mat_sol[0][1] = -1;
    sb.mat_sol[1][1] = -1;
    sb.mat_sol[0][2] = -1;
    sb.mat_sol[1][2] = -1;
    sb.mat_sol[0][3] = -1;
    sb.mat_sol[1][3] = -1;
    gerarGulosa(sb);
    printf("NUM_MOC:%d NUM_OBJ:%d\n", num_moc, num_obj);
    strcpy(aux, "");
    //escrever_solBIN(sb, aux);

    Solucao s;

    strcpy(aux, "");
    escrever_sol(s, aux);
    calcular_FO(s);

    printf("\n----------------------------------------\n");
    calcular_FOBIN(sb);
    escrever_solBIN(sb, aux);


    return 0;
}
void gerarGulosa(SolucaoBIN& sb){
    for(int i=0; i<num_moc; i++){
        for(int j=0; j<num_obj; j++){
            if(j%2==0){
                sb.mat_sol[i][j]=1;
            }else{
                sb.mat_sol[i][j]=0;
            }
        }
    }
}

void calcular_FO(Solucao& s)
{
    int vet_pes_moc[MAX_MOC];
    s.fo = 0;
    memset(&vet_pes_moc, 0, sizeof(vet_pes_moc));
    for (int o = 0;  o < num_obj; o++)
    {
        int moc = s.vet_sol[o];
        if (moc == -1)
            continue;
        s.fo += vet_val_obj[o];
        vet_pes_moc[moc] += vet_pes_obj[o];
        /*
        int moc = s.vet_sol[o];
        if (moc != -1)
        {
            s.fo += vet_val_obj[o];
            vet_pes_moc[moc] += vet_pes_obj[o];
        }
        */
    }
    for (int m = 0;  m < num_moc; m++)
        s.fo -= ALFA * MAX(0, vet_pes_moc[m] - vet_cap_moc[m]);
}

void escrever_sol(Solucao& s, char* arq)
{
    FILE* f;
    if (strcmp(arq, "") == 0)
        f = stdout;
    else
        f = fopen(arq, "w");
    fprintf(f, "FO: %d\n", s.fo);
    for (int o = 0;  o < num_obj; o++)
        fprintf(f, "%d ", s.vet_sol[o]);
    if (strcmp(arq, "") != 0)
        fclose(f);
}

void calcular_FOBIN(SolucaoBIN& s)
{
    int vet_obj_dup[MAX_OBJ];
    s.fo = 0;
    memset(&vet_obj_dup, 0, sizeof(vet_obj_dup));
    for (int m = 0;  m < num_moc; m++)
    {
        int peso = 0;
        for (int o = 0;  o < num_obj; o++)
        {
            s.fo += s.mat_sol[m][o] * vet_val_obj[o];
            peso += s.mat_sol[m][o] * vet_pes_obj[o];
            vet_obj_dup[o] += s.mat_sol[m][o];
        }
        s.fo -= ALFA * MAX(0, peso - vet_cap_moc[m]);
    }
    for (int o = 0;  o < num_obj; o++)
        s.fo -= BETA * MAX(0, vet_obj_dup[o] - 1);
}

void calcular_FOBIN2(SolucaoBIN& s)
{
    s.fo = 0;
    for (int m = 0;  m < num_moc; m++)
        for (int o = 0;  o < num_obj; o++)
            if (s.mat_sol[m][o] == 1)
                s.fo += vet_val_obj[o];

    for (int m = 0;  m < num_moc; m++)
    {
        int peso = 0;
        for (int o = 0;  o < num_obj; o++)
            if (s.mat_sol[m][o] == 1)
                peso += vet_pes_obj[o];
        int vio = 0;
        if (peso > vet_cap_moc[m])
            vio = peso - vet_cap_moc[m];
        s.fo -= ALFA * vio;
        printf("%d %d\n", peso, vio);
    }

    for (int o = 0;  o < num_obj; o++)
    {
        int qtd = 0;
        for (int m = 0;  m < num_moc; m++)
            if (s.mat_sol[m][o] == 1)
                qtd++;
        int vio = 0;
        if (qtd > 1)
            vio = qtd - 1;
        s.fo -= BETA * vio;
        printf("%d %d\n", qtd, vio);
    }
}

void escrever_solBIN(SolucaoBIN& s, char* arq)
{
    FILE* f;
    if (strcmp(arq, "") == 0)
        f = stdout;
    else
        f = fopen(arq, "w");
    fprintf(f, "FO: %d\n", s.fo);
    for (int m = 0;  m < num_moc; m++)
    {
        for (int o = 0;  o < num_obj; o++)
            fprintf(f, "%d ", s.mat_sol[m][o]);
        fprintf(f, "\n");
    }
    if (strcmp(arq, "") != 0)
        fclose(f);
}

void ler_instancia(char* arq)
{
    FILE* f = fopen(arq, "r");
    fscanf(f, "%d %d", &num_obj, &num_moc);
    for (int o = 0; o < num_obj; o++)
        fscanf(f, "%d", &vet_val_obj[o]);
    for (int o = 0; o < num_obj; o++)
        fscanf(f, "%d", &vet_pes_obj[o]);
    for (int m = 0; m < num_moc; m++)
        fscanf(f, "%d", &vet_cap_moc[m]);
    fclose(f);
}

void testar_instancia(char* arq)
{
    FILE* f;
    if (arq == NULL)
        f = stdout;
    else
        f = fopen(arq, "w");
    fprintf(f, "%d %d\n", num_obj, num_moc);
    for (int o = 0; o < num_obj; o++)
        fprintf(f, "%d ", vet_val_obj[o]);
    fprintf(f, "\n");
    for (int o = 0; o < num_obj; o++)
        fprintf(f, "%d ", vet_pes_obj[o]);
    fprintf(f, "\n");
    for (int m = 0; m < num_moc; m++)
        fprintf(f, "%d ", vet_cap_moc[m]);
    if (arq != NULL)
        fclose(f);
}
