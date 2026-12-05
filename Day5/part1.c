#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>
#include <stdbool.h>

#include "tad.h"

typedef struct s_args{
    int * vus;
    int cur;
    char ** mat;
    int nb_lignes;
    Stack *s;
} Args;

void erreur(char * texte){
    perror(texte);
    exit(EXIT_FAILURE);
}

int appliquer_ligne(int res, char * ligne){
    if(ligne[0] == 'o'){
        int dix = 1;
        int val = 0;
        while(res != 0){
            val += (res % 8)*dix;
            dix*=10;
            res = (int) res / 8;
        }
        return val;
    } else if(ligne[0] == 'b'){
        if(res < 10){
            return 0;
        } else {
            return (int)res / 10;
        }
    } else if(ligne[0] == '*'){
        return res * atoi(ligne+1);
    } else if(ligne[0] == '/'){
        return ((int)res / atoi(ligne+1));
    } else if(ligne[1] == '-'){
        int prev = ligne[0] - '0';
        int dix = 1;
        int val = 0;
        int next = ligne[3] - '0';
        if (res == 0) return (prev == 0) ? next : 0;
        while(res > 0){
            if((res%10)==prev){
                val+= next*dix;
                res = (int)res/10;
                dix*= 10;
            } else{
                val+= (res%10)*dix;
                dix*=10;
                res /= 10;
            }
        }
        return val;
    } 
    int dix = 1;
    int val = 0;
    for(int i = 0; ligne[i] != '\0'; i++){
        val = val * 10 + (ligne[i] - '0');
        dix *= 10;
    }
    return res*dix+val;
}

void dfs(Args *args, int profondeur, int v){
    bool est_dans_vu = false;
    for(int i = 0; i < args->cur; i++){
        if(args->vus[i] == v) est_dans_vu = true;
    }
    if(!est_dans_vu) args->vus[(args->cur)++] = v;
    int cur = v;
    if (profondeur == 3) return;
    for(int i = 0; i < args->nb_lignes; i++) {
        stack_push(args->s, i);
        int prochaine_val = appliquer_ligne(cur, args->mat[i]);
        dfs(args, profondeur + 1, prochaine_val);
        stack_pop(args->s); 
    }
}

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage : %s input\n", argv[0]);
    }
    FILE * f = fopen(argv[1], "r");
    if(!f) erreur("Erreur : Ouverture fichier");
    char ch;
    int cpt = 0;
    while((ch = fgetc(f)) != EOF){
        if(ch == '[') cpt++;
    }
    rewind(f);
    char ** l = malloc(sizeof(char *) * cpt);
    if(!l){
        erreur("Erreur : malloc");
        fclose(f);
    }
    for(int i = 0; i < cpt; i++){
        l[i] = calloc(5, sizeof(char));
        if(!l[i]){
            erreur("Erreur : malloc");
            fclose(f);
        }
    }
    int cpt_char = 0;
    while((ch = fgetc(f)) != EOF){
        if(ch == ' '){
            continue;
        } else if(ch == '['){
            char str[5];
            int len = 0;
            while((ch = fgetc(f)) !=']'){
                str[len] = ch;
                len++;
                str[len] = '\0';
            }
            for(int j = 0; j < len; j++){
                l[cpt_char][j] = str[j];
            }
            cpt_char++;
        }
    }
    fclose(f);/*
    for(int i = 0; i < cpt; i++){
        for(int j = 0; j < 5; j++){
            printf("%c ", l[i][j]);
        }
        printf("\n");
    }*/
    Stack * pile = create_stack();
    int * donnee = malloc((1 + cpt + cpt*cpt + cpt*cpt*cpt) * sizeof(int));
    if(!donnee){
        erreur("Erreur : malloc");
        for(int i = 0; i < cpt; i++) free(l[i]);
        free(l);
        delete_stack(&pile);
    }
    Args arg;
    arg.vus = donnee;
    arg.cur = 0;
    arg.mat = l;
    arg.nb_lignes = cpt;
    arg.s = pile;
    dfs(&arg, 0, 0);
    int resultat = 0;
    for(int i = 0; i < arg.cur; i++){
        resultat += arg.vus[i];
    }
    printf("Resultat : %d\n", resultat);
    delete_stack(&pile);
    free(donnee);
    for(int i = 0; i < cpt; i++) free(l[i]);
    free(l);
    return EXIT_SUCCESS;
}