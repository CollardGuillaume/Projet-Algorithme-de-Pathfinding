#include <stdio.h>
#include <string.h>
#include <stdlib.h>

int main(int argc, char * argv[]) {

        FILE * file;
        char buffer[256];

        file = fopen("Chemin.txt", "r");

        if (file == NULL) {
                printf("Le fichier est vide");
                return -1;
        }

        else {
                while (fgets(buffer, sizeof(buffer), file) != NULL) {

                        printf("%s %ld\n", buffer, sizeof(buffer));

                }
        }
        fclose(file);

        return 0;

}
