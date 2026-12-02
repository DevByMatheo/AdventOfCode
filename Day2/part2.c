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
    char ordre[6] = {'r', 'v', 'b', 'g', 'y', 'o'};
    int occ[6] = {0};
    int distance = 0;
    char ch = fgetc(fd);
    while(ch != EOF){
        for(int i =0; i <6; i++){
            if(ch == ordre[i]){
                occ[i]++;
            }
        }
        ch = fgetc(fd);
    }
    fclose(fd);
    for(int i =0; i < 6; i++){
        int saut = (i==0)? 0 : 1;
        distance += occ[i]*6 - saut;
    }
    printf("Distance : %d\n", distance);
    return distance;
}