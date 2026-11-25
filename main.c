#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "library.h"

int main(int argc, char * argv[]) {

//	char * file_name = argv[0];

	FILE * file;

        file = fopen("Chemin.txt", "r");

        if (file == NULL) {
                printf("Le fichier est vide");
                return -1;
        }

	get_start(file);
	get_end(file);
	nmb_nodes(file);
	nmb_links(file);

        fclose(file);

        return 0;

}
