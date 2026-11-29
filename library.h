#ifndef LIBRARY_H
#define LIBRARY_H
#include <stdio.h>
#include <stdlib.h>
#include <string.h>


/* Errors enum implementation */ 

typedef enum {
    FILE_NOT_FOUND = 1,
    NO_START_NODE = 2,
    NO_END_NODE = 3,
    BAD_FILE_FORMAT = 4
} Error;


typedef struct n {
    int id;
    struct n **links;
    int link_count;
    int visited;
    struct n *origin;
} Node;

Node **init_node(char *filename);
void display_nodes(Node *start);
Node **get_unconnected_nodes(Node **nodes, int size, Node *head);
int check_file_format(FILE* file);
int check_file_errors(char *filename);


int nmb_nodes(FILE *file);
int nmb_links(FILE *file);
int get_start(FILE *file);
int get_end(FILE *file);

Node *collect_current_node(int id);
void attribute_nodes_address(FILE *file, Node **nodes);

#endif
