/*
Formule trouvee par IA:
Sommet 1 (haut) : (i; j)
Sommet 2 (droite) : (i + di; j + dj)
Sommet 3 (gauche) : (i + dj; j - di)
Sommet 4 (bas) : (i + di + dj; j + dj - di)
*/

#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <sys/types.h>
#include <unistd.h>

typedef struct {
    char ** mat;
    int l;
    int c;
    int res; 
} TArgs;


void erreur(char * text){
    perror(text);
    exit(EXIT_FAILURE);
}

void * trouver_carre(void *arg){
    TArgs *pargs = (TArgs *)arg;
    char **mat = pargs->mat;
    int cpt = 0;
    for(int i = 0; i < pargs->l; i++){
        for(int j = 0; j < pargs->c; j++){
            if(mat[i][j] == '#'){
                int prochain = 1;
                while(i + prochain < pargs->l && j + prochain < pargs->c){
                    if(mat[i+prochain][j] == '#' && mat[i][j+prochain] == '#' && mat[i+prochain][j+prochain] == '#') cpt++;
                    prochain++;
                }
            }
        }
    }
    pargs->res = cpt;
    pthread_exit(NULL);
}

void * trouver_diag(void * arg){
    TArgs *pargs = (TArgs *)arg;
    char **mat = pargs->mat;
    int cpt = 0;
    for(int i = 0; i < pargs->l; i++){
        for(int j = 0; j < pargs->c; j++){
            if(mat[i][j] == '#'){
                for (int di = 1; i + di < pargs->l; di++) {
                    for (int dj = 1; j + dj < pargs->c; dj++) {
                        int i3 = i + dj;
                        int i4 = i + di + dj;
                        int j3 = j - di;
                        int j4 = j + dj - di;
                        if (!(j3 < 0 || j4 < 0 || i3 >= pargs->l || i4 >= pargs->l) && mat[i3][j3] == '#' && mat[i4][j4] == '#' && mat[i + di][j + dj] == '#')
                            cpt++;
                    }
                }
            }
        }
    }
    pargs->res = cpt;
    pthread_exit(NULL);
}

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage %s CARTE\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE * fd = fopen(argv[1], "r");
    if(fd == NULL) erreur("Erreur : ouverture fichier");
    int l = 0, c = 0;
    char ch;
    while((ch = fgetc(fd)) != EOF){
        if(ch == '\n'){
            l++;
            c = 0;
        } else{
            c++;
        }
    }
    if (c > 0) l++; // Derniere ligne n'a pas de \n donc l++
    //printf("%d", l);

    char **mat = malloc(l * sizeof(char *));
    if(!mat){
        fclose(fd);
        erreur("Erreur : malloc");
    }
    for (int i = 0; i < l; i++) {
        mat[i] = malloc(c * sizeof(char));
        if(!mat[i]){
            fclose(fd);
            erreur("Erreur : malloc");
        }
    }
    rewind(fd);
    l = 0;
    c= 0;
    while((ch =fgetc(fd)) != EOF){
        if(ch == '\n'){
            l++;
            c = 0;
        } else{
            mat[l][c] = ch;
            c++;
        }
    }
    if (c > 0) l++;
    fclose(fd);

    pthread_t pthread_id[2];
    TArgs arg[2];
    arg[0].mat = mat; arg[0].l = l; arg[0].c = c; arg[0].res = 0;
    arg[1].mat = mat; arg[1].l = l; arg[1].c = c; arg[1].res = 0;
    if(pthread_create(&pthread_id[0], NULL, trouver_carre, &arg[0])!= 0 || pthread_create(&pthread_id[1], NULL, trouver_diag, &arg[1]) ){
        for(int i = 0; i < l; i++) free(mat[i]);
        free(mat);
        erreur("Erreur pthread");
    }
    for(int i = 0; i < 2; i++) {
        pthread_join(pthread_id[i], NULL);
    }
    int resultat = arg[0].res + arg[1].res;
    printf("Nb carre : %d\n", resultat);
    for(int i = 0; i < l; i++) free(mat[i]);
    free(mat);
    return EXIT_SUCCESS;
}