#include "library.h"

#include <stdio.h>
#include <stdlib.h>

void get_start(FILE * file) {

        char buffer[256];
        int value_start;

	Nodes *head = malloc(sizeof(Nodes));

	rewind(file);

	while (fgets(buffer, sizeof(buffer), file) != NULL) {

		if (buffer[1] == 's') {

			fgets(buffer, sizeof(buffer), file);
			sscanf(buffer, "%d", &value_start);

        		head->id = value_start;
	        	head->links = NULL;

        	}

	}

	printf("start: %d\n", head->id);

}

void get_end(FILE * file) {

        char buffer[256];
        int value_end;

        Nodes *tail = malloc(sizeof(Nodes));

	rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {

                if (buffer[1] == 'e') {

                        fgets(buffer, sizeof(buffer), file);
                        sscanf(buffer, "%d", &value_end);

                        tail->id = value_end;
                        tail->links = NULL;

                }

        }

        printf("end: %d\n", value_end);

}
