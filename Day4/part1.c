#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <pthread.h>
#include <sys/types.h>
#include <unistd.h>
#include <string.h>

typedef struct {
    char ** mat;
    int cols_max;
    int l;
    int res;
} TArgs;

void erreur(char * text){
    perror(text);
    exit(EXIT_FAILURE);
}

void * traiterLigne(void * args){
    TArgs *pargs = (TArgs *)args;
    char **mat = pargs->mat;
    char dessin[pargs->cols_max];
    bool est_fini = false;
    char a_change[6];
    for(int j = 0; j < pargs->cols_max; j++){
        if(est_fini) break;
        int cpt_changer = 0;
        dessin[j] = mat[pargs->l][j];
        for(int k = 0; k < pargs->cols_max; k++){
            if(mat[pargs->l][k] == '.'){
                pargs->res = j+1;
                est_fini = true;
                break;
            }
            if(mat[pargs->l][k] == '?') continue;
            if(dessin[k%(j+1)] == '?'){
                dessin[k%(j+1)] = mat[pargs->l][k];
                a_change[cpt_changer] = k%(j+1);
                cpt_changer++;
            } else if(dessin[k%(j+1)] != mat[pargs->l][k]){
                break;
            } else if(dessin[k%(j+1)] != mat[pargs->l][k]){
                break;
            } else {
                continue;
            }
        }
        for(int k = 0; k < cpt_changer; k++) {
            int elt = a_change[k];
            dessin[elt] = '?';
        }
    }/*
    for(int j = 0; j < pargs->cols_max; j++){
        printf("%c ", mat[pargs->l][j]);
    }
    printf(" %d \n", pargs->res);*/
    pthread_exit(NULL);
}

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage %s CARTE\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE * fd = fopen(argv[1], "r");
    if(fd == NULL) erreur("Erreur : ouverture fichier");
    int l = 0, c = 0, max_c = 0;
    char ch;
    while((ch = fgetc(fd)) != EOF){
        if(ch == '\n'){
            l++;
            if(c > max_c) max_c = c;
            c = 0;
        } else{
            c++;
        }
    }
    if (c > 0) l++;
    if(c > max_c) max_c = c;
    char ** mat = malloc(l*sizeof(char *));
    if(!mat){
        fclose(fd);
        erreur("Erreur : malloc");
    }
    max_c++; // Avoir '.' a la fin
    for(int i=0; i < l; i++){
        mat[i] = malloc(max_c * sizeof(char));
        if(!mat[i]){
            fclose(fd);
            erreur("Erreur : malloc");
        }
        memset(mat[i], '.', max_c * sizeof(char));
    }
    rewind(fd);
    int row = 0, col = 0;
    while((ch = fgetc(fd)) != EOF){
        if(ch == '\n'){
            row++;
            col = 0;
        } else{
            mat[row][col] = ch;
            col++;
        }
    }
    fclose(fd);
    /*
    for(int i =0; i < l; i++){
        for(int j =0; j < max_c; j++){
            printf("%c ", mat[i][j]);
        }
        printf("\n");
    }
    */
    pthread_t pthread_id[l];
    TArgs arg[l];

    for(int i = 0; i < l; i++){
        arg[i].mat = mat;
        arg[i].cols_max = max_c;
        arg[i].l = i;
        arg[i].res = 0;
        if(pthread_create(&pthread_id[i], NULL, traiterLigne, &arg[i])!= 0){
            for(int i = 0; i < l; i++) free(mat[i]);
            free(mat);
            erreur("Erreur pthread");
        }
    }
    int resultat = 0;
    for(int i = 0; i < l; i++) pthread_join(pthread_id[i], NULL);
    for(int i = 0; i < l; i++) resultat += arg[i].res;
    printf("Resulat : %d\n", resultat);

    for(int i = 0; i < l; i++) free(mat[i]);
    free(mat);
    return EXIT_SUCCESS;

}