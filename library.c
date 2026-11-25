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

        printf("end: %d\n", tail->id);

}

void nmb_nodes(FILE * file) {

        char buffer[256];
        int value_nmb = 0;

        rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {

                if (buffer[0] != '#') {
                        value_nmb += 1;
                }

		if (buffer[1] == 'l') {
			break;
		}

        }

        printf("nodes: %d\n", value_nmb);

}

void nmb_links(FILE * file) {

        char buffer[256];
        int value_nmb = 0;

        rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {

                if (buffer[1] == 'l') {

			while (fgets(buffer, sizeof(buffer), file) != NULL) {
				value_nmb += 1;
			}

                }

        }

        printf("links: %d\n", value_nmb);

}
