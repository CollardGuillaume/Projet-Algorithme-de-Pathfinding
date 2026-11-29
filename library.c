#include "library.h"

/************ Define what makes file format valid ************/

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


/************ Check if file can be read then integrate format filter ************/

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

/************ Define the start of the node list ************/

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

/************ Define the end of the node list ************/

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

/************ Count the number of nodes ************/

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
        return value_nmb; 

}

/************ Count the number of links ************/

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

/************ Create dynamic table for nodes ************/

Node *collect_current_node(int id)
{
    Node *new_node = (Node *)malloc(sizeof(Node));

    if (new_node == NULL)
        return NULL;
    new_node->id = id;
    new_node->links = NULL;
    new_node->link_count = 0;
    new_node->visited = 0;
    new_node->origin = NULL;
    return new_node;
}

/************ Insert collected nodes in the dynamic table ************/

void attribute_nodes_address(FILE *file, Node **nodes) {

    rewind(file);

        char buffer[256];
        int nodes_detect = 0;
        int id;
        int i = 0;

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            buffer[strcspn(buffer, "\r\n")] = '\0';

            if (strcmp(buffer, "#nodes") == 0) {
                nodes_detect = 1;
            }
            if (strcmp(buffer, "#links") == 0) {
            break;
            }
            if (nodes_detect == 1 && sscanf(buffer, "%d", &id) == 1) {
                nodes[i] = collect_current_node(id);
                i++;
            }
        }
        nodes[i] = NULL;
}

/************ Gather functions to establish the graph initalizer ************/

Node **init_node(char *filename)
{
    FILE *file = fopen(filename, "r");
    int count;
    Node **nodes;

    if (file == NULL) 
        return NULL;
    count = nmb_nodes(file);
    nodes = (Node **)malloc(sizeof(Node *) * (count + 1));
    attribute_nodes_address(file, nodes);
    fclose(file);
    return nodes;
}




