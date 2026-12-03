#include <stdio.h>
#include <stdlib.h>

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage %s CARTE\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE * fd = fopen(argv[1], "r");
    if(fd == NULL){
        perror("Erreur : ouverture fichier");
        return EXIT_FAILURE;
    }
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

    char (*mat)[c] = malloc(l * sizeof(*mat));
    if(!mat){
        perror("Erreur : malloc");
        return EXIT_FAILURE;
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
    int cpt = 0;
    for(int i = 0; i < l; i++){
        for(int j = 0; j < c; j++){
            //printf("%c", mat[i][j]);
            if(mat[i][j] == '#'){
                int prochain = 1;
                while(i + prochain < l && j + prochain < c){
                    if(mat[i+prochain][j] == '#' && mat[i][j+prochain] == '#' && mat[i+prochain][j+prochain] == '#') cpt++;
                    prochain++;
                }
            }
        }
        //printf("\n");
    }
    printf("Nb carre : %d\n", cpt);
    free(mat);
    return cpt;
}