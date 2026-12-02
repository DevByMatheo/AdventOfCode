#include <stdio.h>
#include <stdlib.h>

int main(int argc, char * argv[]){
    if(argc < 2){
        fprintf(stderr, "Usage : %s FILE\n", argv[0]);
        return EXIT_FAILURE;
    }
    FILE * fd = fopen(argv[1], "r");
    if(fd == NULL){
        perror("Erreur : ouverture fichier");
        return EXIT_FAILURE;
    }
    char ordre[6] = {'r', 'o', 'y', 'g', 'b', 'v'};
    int distance = 0;
    
    char ch = fgetc(fd);
    int cpt = 0;

    while(ch != EOF){
        do{
            cpt = (cpt + 1) % 6;
            distance++;
        }while(ordre[cpt] != ch);
        ch = fgetc(fd);
    }
    fclose(fd);
    printf("Distance : %d\n", distance);
    return distance;
}