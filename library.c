#include "library.h"



int check_file_format(FILE* file) {

    char line[256];
    int nodes = 0;
    int links = 0;
    int start = 0;
    int end = 0;

        while (fgets(line, sizeof(line), file) != NULL) {
            line[strcspn(line, "\r\n")] = '\0';
            if (strcmp(line, "#nodes") == 0) {
                nodes = 1;
            }
            if (strcmp(line, "#links") == 0) {
                links = 1;
            }
            if (strcmp(line, "#start") == 0) {
                start = 1;
            }
            if (strcmp(line, "#end") == 0) {
                end = 1;
            }
        }
            
        if (!nodes || !links) {
            return BAD_FILE_FORMAT;
        }
        if (!start) {
            return NO_START_NODE;
        }
        if (!end) {
            return NO_END_NODE;
        }
        return 0;
}


// Define function to return errors

int check_file_errors(char *filename) {

    FILE* file;

    file = fopen(filename, "r");

    if (file == NULL) {
        return FILE_NOT_FOUND;
    }

    check_file_format(file);
    fclose(file);

    return 0;

}

int get_start(FILE * file) {

        char buffer[256];
        int value_start = -1;

	rewind(file);

	while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

		if (strcmp(buffer, "#start") == 0) {
            fgets(buffer, sizeof(buffer), file);
			sscanf(buffer, "%d", &value_start);
        }
	}
	printf("start: %d\n", value_start);
    return value_start;
}

int get_end(FILE * file) {

        char buffer[256];
        int value_end;

	rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            buffer[strcspn(buffer, "\r\n")] = '\0';

            if (strcmp(buffer, "#end") == 0) {
                fgets(buffer, sizeof(buffer), file);
                sscanf(buffer, "%d", &value_end);
            }

        }
    printf("end: %d\n", value_end);
    return value_end;
}

int nmb_nodes(FILE * file) {

        char buffer[256];
        int value_nmb = 0;
        int nodes_detect = 0;
        int id;

        rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
             buffer[strcspn(buffer, "\r\n")] = '\0';

                if (strcmp(buffer, "#nodes") == 0) {
                    nodes_detect += 1;
                }
                 if (strcmp(buffer, "#links") == 0)  {
			    break;
		        }
                if (nodes_detect == 1 && sscanf(buffer,"%d", &id) == 1) {
                    value_nmb += 1;
                }
        }
        printf("nodes: %d\n", value_nmb);
        return value_nmb; 

}

int nmb_links(FILE * file) {

        char buffer[256];
        int value_nmb = 0;
        int links_detect = 0;
        int id1; 
        int id2;

        rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            buffer[strcspn(buffer, "\r\n")] = '\0';

                if (strcmp(buffer, "#links") == 0) {
                    links_detect += 1;
		        }
                if (links_detect == 1 && sscanf(buffer,"%d-%d", &id1, &id2) == 2) {
                    value_nmb += 1;
                }
		}
    printf("links: %d\n", value_nmb);
    return value_nmb; 
}

        

        



