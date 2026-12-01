#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage : %s path\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE *fd = fopen(argv[1], "r");
    if(fd == NULL){
        perror("Erreur : ouverture fichier");
        return EXIT_FAILURE;
    }
    int l = 0, col = 2, ch, v;
    while (fscanf(fd, "%d", &v) == 1) {
        l++;
    }
    rewind(fd);
    int (*buf)[2] = calloc(l, sizeof(*buf));
    if(!buf){
        perror("Erreur : init buf");
        fclose(fd);
        return EXIT_FAILURE;
    }
    int cpt = 0;
    while(fscanf(fd, "%d", &v) == 1){
        bool est_dans_buf = false;
        for(int i =0; i < cpt; i++){
            if(buf[i][0] == v){
                buf[i][1]++;
                est_dans_buf++;
                break;
            }
        }
        if(!est_dans_buf){
            buf[cpt][0] = v;
            buf[cpt][1] = 1;
            cpt++;
        }
    }
    if(fclose(fd) == EOF){
        perror("Erreur : fermeture fichier");
        return EXIT_FAILURE;
    }
    int l_val[3] = {0};
    int l_occ[3] = {INT_MAX, INT_MAX, INT_MAX};
    for(int i = 0; i < cpt; i++){
        int val = buf[i][0];
        int occ = buf[i][1];
        if(occ < l_occ[0]){
            l_occ[2] = l_occ[1];
            l_val[2] = l_val[1];
            l_occ[1] = l_occ[0];
            l_val[1] = l_val[0];
            l_occ[0] = occ;
            l_val[0] = val;
        } else if(occ < l_occ[1]){
            l_occ[2] = l_occ[1];
            l_val[2] = l_val[1];
            l_occ[1] = occ;
            l_val[1] = val;
        } else if(occ < l_occ[2]){
            l_occ[2] = occ;
            l_val[2] = val;
        }
    }
    int produit = 1;
    for(int i =0; i < 3; i++){
        produit*= l_val[i];
    }

    printf("Le produit est : %d\n", produit);
    free(buf);
    return produit;
}