#include "library.h"


/************ Print isolated nodes if any exist ************/

void display_unconnected(Node **unconnected) {

    int i = 0;

    if (unconnected == NULL || unconnected[0] == NULL) {
        return;
    }

    printf("unconnected nodes:\n");

    while (unconnected[i] != NULL) {

        if (i > 0) {
            printf(" ");
	}

        printf("%d", unconnected[i]->id);
        i++;
    }

    printf("\n");
}


/************ Free graph memory and return exit code ************/


int exit_graph(Node **nodes, int code) {
    free_nodes(nodes);
    return code;
}


/************ Build graph, display isolated nodes and path ************/


int run_graph(char *filename, int size, int start_id, int end_id) {

    Node **nodes = init_node(filename);
    Node *start = retrieve_node_from_id(nodes, start_id);
    Node *end = retrieve_node_from_id(nodes, end_id);
    Node **unconnected;

    if (start == NULL) {
        return exit_graph(nodes, NO_START_NODE);
    }

    if (end == NULL) {
        return exit_graph(nodes, NO_END_NODE);
    }

    unconnected = get_unconnected_nodes(nodes, size, start);
    display_unconnected(unconnected);
    free(unconnected);

    if (find_path(nodes, size, start, end) == 0) {
        return exit_graph(nodes, BAD_FILE_FORMAT);
    }

    print_path(end, size);

    return exit_graph(nodes, 0);
}


/************ Extract metadata and launch pathfinding ************/


int process_file(FILE *file, char *filename) {

    int size = nmb_nodes(file);
    int links = nmb_links(file);
    int start_id = get_start(file);
    int end_id = get_end(file);

    fclose(file);

    if (start_id == -1) {
        return NO_START_NODE;
    }

    if (end_id == -1) {
        return NO_END_NODE;
    }

    printf("nodes: %d\nlinks: %d\n", size, links);
    printf("start: %d\nend: %d\n", start_id, end_id);

    return run_graph(filename, size, start_id, end_id);
}


/************ Entry point and argument validation ************/


int main(int argc, char **argv) {

    int error;
    FILE *file;

    if (argc != 2) {
        return FILE_NOT_FOUND;
    }

    error = check_file_errors(argv[1]);

    if (error != 0) {
        return error;
    }

    file = fopen(argv[1], "r");

    if (file == NULL) {
        return FILE_NOT_FOUND;
    }

    return process_file(file, argv[1]);
}
