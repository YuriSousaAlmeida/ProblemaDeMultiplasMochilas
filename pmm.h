#ifndef PMM_H_INCLUDED
#define PMM_H_INCLUDED

#define MAX_OBJ 500
#define MAX_MOC 50

typedef struct tSolucao{
    int vet_sol[MAX_OBJ];
    int fo;
}Solucao;

typedef struct tSolucaoBIN{
    int mat_sol[MAX_MOC][MAX_OBJ];
    int fo;
}SolucaoBIN;

int num_obj;
int num_moc;
int vet_val_obj[MAX_OBJ];
int vet_pes_obj[MAX_OBJ];
int vet_cap_moc[MAX_MOC];

void calcular_FO(Solucao& s);
void escrever_sol(Solucao& s, char* arq);
void calcular_FOBIN(SolucaoBIN& s);
void escrever_solBIN(SolucaoBIN& s, char* arq);
void ler_instancia(char* arq);
void testar_instancia(char* arq);

void gerarGulosa(SolucaoBIN& sb);

//void escrever_matriz(const int tam, int** mat);
//void testar_alocao();

#endif // PMM_H_INCLUDED
