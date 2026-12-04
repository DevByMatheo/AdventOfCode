#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

void erreur(char * text){
    perror(text);
    exit(EXIT_FAILURE);
}

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage %s CARTE\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE * fd = fopen(argv[1], "r");
    if(fd == NULL) erreur("Erreur : ouverture fichier");
    int nb_elt = 0;
    char ch;
    while((ch = fgetc(fd)) != EOF){
        if(ch != '\n') nb_elt++;
    }
    char * liste = malloc(nb_elt*sizeof(char));
    if(!liste){
        fclose(fd);
        erreur("Erreur : malloc");
    }
    rewind(fd);
    int cpt = 0;
    while((ch = fgetc(fd)) != EOF){
        if(ch != '\n'){
            liste[cpt] = ch;
            cpt++;
        }
    }
    fclose(fd);
    /*
    for(int i =0; i < nb_elt; i++) printf("%c ", liste[i]);
    printf("\n");
    */
    int resultat = 0;
    char dessin[nb_elt];
    bool est_fini = false;
    int *a_change = malloc(nb_elt * sizeof(int));
    for(int j = 0; j < nb_elt; j++){
        if(est_fini) break;
        int cpt_changer = 0;
        dessin[j] = liste[j];
        for(int k = 0; k < nb_elt; k++){
            if(k == nb_elt-1){
                resultat = j+1;
                est_fini = true;
                break;
            }
            if(liste[k] == '?') continue;
            if(dessin[k%(j+1)] == '?'){
                dessin[k%(j+1)] = liste[k];
                a_change[cpt_changer] = k%(j+1);
                cpt_changer++;
            } else if(dessin[k%(j+1)] != liste[k]){
                break;
            } else if(dessin[k%(j+1)] != liste[k]){
                break;
            } else {
                continue;
            }
        }
        for(int k = 0; k < cpt_changer; k++) {
            int elt = a_change[k];
            dessin[elt] = '?';
        }
        
    }
    printf("Resulat : %d\n", resultat);
    free(a_change);
    free(liste);
    return EXIT_SUCCESS;

}