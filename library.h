#ifndef LIBRARY_H
#define LIBRARY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/************ Error codes & Structures ************/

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
    struct n *parent;
} Node;

/************ File validation & error handling ************/

int validate_sections(int nodes, int links, int start, int end);
int check_file_format(FILE *file);
int check_file_errors(char *filename);

/************ File parsing & metadata extraction ************/

int nmb_nodes(FILE *file);
int nmb_links(FILE *file);
int get_start(FILE *file);
int get_end(FILE *file);

/************ Graph initialization & memory cleanup ************/

Node *collect_current_node(int id);
void attribute_nodes_address(FILE *file, Node **nodes);
Node *retrieve_node_from_id(Node **nodes, int id);
void implement_links(Node *node, Node *adjacent);
void parse_links(FILE *file, Node **nodes);
Node **init_node(char *filename);
void free_nodes(Node **nodes);

/************ Graph traversal & pathfinding ************/

Node **add_adjacent_node(Node **nodes_list, Node *current, int *total);
void display_nodes(Node *start);
void sort_connected(Node *head);
void reset_visited(Node **nodes, int size);
Node **get_unconnected_nodes(Node **nodes, int size, Node *head);
int find_path(Node **nodes, int size, Node *start, Node *end);
void print_path(Node *end, int size);

#endif
