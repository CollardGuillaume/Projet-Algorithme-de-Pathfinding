#include "library.h"


/************ Validate required sections in file ************/


int validate_sections(int nodes, int links, int start, int end) {
    
    if (!nodes || !links)
        return BAD_FILE_FORMAT;
    if (!start)
        return NO_START_NODE;
    if (!end)
        return NO_END_NODE;
    return 0;
}


/************ Check if file structure is valid ************/


int check_file_format(FILE *file) {

    char buffer[256];
    int nodes = 0, links = 0, start = 0, end = 0;

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strcmp(buffer, "#nodes") == 0) {
            nodes = 1; }
        if (strcmp(buffer, "#links") == 0) {
            links = 1; }
        if (strcmp(buffer, "#start") == 0) {
            start = 1; }
        if (strcmp(buffer, "#end") == 0) {
            end = 1;
        }
    }
    return validate_sections(nodes, links, start, end);
}


/************ Check file access and format filter for errors ************/


int check_file_errors(char *filename) {
 
    FILE* file = fopen(filename, "r");
    int result;

    if (file == NULL) {
        return FILE_NOT_FOUND;
    }
    result = check_file_format(file);
    fclose(file);
    return result;
}


/************ Retrieve start node id from file ************/


int get_start(FILE * file) {

    char buffer[256];
    int value_start = -1;

	rewind(file);

	while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';
        if (strcmp(buffer, "#start") == 0) {
            if (fgets(buffer, sizeof(buffer), file) != NULL) {
			    sscanf(buffer, "%d", &value_start);
                break;
            }
        }
	}
    return value_start;
}


/************ Retrieve end node id from file ************/


int get_end(FILE * file) {

    char buffer[256];
    int value_end = -1;

	rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            buffer[strcspn(buffer, "\r\n")] = '\0';
            if (strcmp(buffer, "#end") == 0) {
                if (fgets(buffer, sizeof(buffer), file) != NULL) {
                    sscanf(buffer, "%d", &value_end);
                    break;
                }
            }
        }
    return value_end;
}


/************ Count total number of nodes in file ************/


int nmb_nodes(FILE * file) {

        char buffer[256];
        int value_nmb = 0;
        int nodes_detect = 0;
        int id;

        rewind(file);

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
             buffer[strcspn(buffer, "\r\n")] = '\0';
                if (strcmp(buffer, "#nodes") == 0) {
                    nodes_detect += 1; }
                if (strcmp(buffer, "#links") == 0)  {
			        break; }
                if (nodes_detect == 1 && sscanf(buffer,"%d", &id) == 1) {
                    value_nmb += 1;
                }
        }
        return value_nmb; 
}


/************ Count total number of links in file ************/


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
            links_detect += 1; }
            if (links_detect == 1 && sscanf(buffer,"%d-%d", &id1, &id2) == 2) {
                value_nmb += 1;
            }
		}
    return value_nmb; 
}


/************ Allocate and initialize current node  ************/


Node *collect_current_node(int id)
{
    Node *new_node = (Node *)malloc(sizeof(Node));

    if (new_node == NULL) {
        return NULL; }
        
    new_node->id = id;
    new_node->links = NULL;
    new_node->link_count = 0;
    new_node->visited = 0;
    new_node->parent = NULL;
    return new_node;
}


/************ Insert collected nodes and ids in the dynamic table ************/


void attribute_nodes_address(FILE *file, Node **nodes) {

    rewind(file);
        char buffer[256];
        int nodes_detect = 0;
        int id;
        int i = 0;

        while (fgets(buffer, sizeof(buffer), file) != NULL) {
            buffer[strcspn(buffer, "\r\n")] = '\0';
            if (strcmp(buffer, "#nodes") == 0) {
                nodes_detect = 1; }
            if (strcmp(buffer, "#links") == 0) {
                break; }
            if (nodes_detect == 1 && sscanf(buffer, "%d", &id) == 1) {
                nodes[i] = collect_current_node(id);
                i++;
            }
        }
        nodes[i] = NULL;
}


/********** Gather nodes and links to establish the graph initalizer **********/


Node **init_node(char *filename)
{
    FILE *file = fopen(filename, "r");
    int count;
    Node **nodes;

    if (file == NULL) { 
        return NULL; }

    count = nmb_nodes(file);
    nodes = (Node **)malloc(sizeof(Node *) * (count + 1));

    attribute_nodes_address(file, nodes);
    parse_links(file, nodes);
    fclose(file);
    return nodes;
}


/*********** Get node's id back from its pointer ***********/


Node *retrieve_node_from_id(Node **nodes, int id) {

    int i = 0;
    while (nodes[i] != NULL) {

        if (nodes[i]->id == id) {
            return nodes[i]; }
        i++;
    }
    return NULL;
}


/*********** Add an adjacent node to a node's links ***********/


void implement_links(Node *node, Node *adjacent) {

    Node **links = 
    realloc(node->links, (node->link_count + 1) * sizeof(Node *));

    if (links == NULL) {
        return; }

    node->links = links;
    node->links[node->link_count] = adjacent;
    node->link_count++;
    
}   


/********* Parse links section and make the connection bidirectional *********/


void parse_links(FILE *file, Node **nodes) {

    char buffer[256]; int links_detect = 0; int id1, id2;

    rewind(file);

    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        buffer[strcspn(buffer, "\r\n")] = '\0';

            if (strcmp(buffer, "#links") == 0) {
                links_detect += 1; }
            if (links_detect == 1 && sscanf(buffer,"%d-%d", &id1, &id2) == 2) {
                Node *n1 = retrieve_node_from_id(nodes, id1);
                Node *n2 = retrieve_node_from_id(nodes, id2);
                if (n1 != NULL && n2 != NULL) {
                    implement_links(n1, n2);
                    implement_links(n2, n1);
                } 
            } 
    }
}


/*********** Add unvisited adjacent nodes to BFS queue ***********/


Node **add_adjacent_node(Node **nodes_list, Node*current, int *total) {

    int count = *total;

    for (int i = 0; i < current->link_count; i++) {
        Node *adjacent = current->links[i];
        if (adjacent->visited == 0) {
            adjacent->visited = 1;
            adjacent-> parent = current;
            nodes_list = realloc(nodes_list, (count + 1) * sizeof(Node *));
            nodes_list[count] = adjacent;
            count++;
        }
    }
    *total = count;
    return nodes_list;
}


/*********** Display all connected nodes from start ***********/


void display_nodes(Node *start) {

    int head = 0; int tail = 1; 
    Node **nodes_list;

    if (start == NULL) {
        return; }
    nodes_list = malloc(sizeof(Node *));
    nodes_list[0] = start;
    start->visited = 1;
    while (head < tail) {
        Node *curr = nodes_list[head];
        if(head > 0) {
            printf(" ");
        }
        printf("%d", curr->id);
        nodes_list = add_adjacent_node(nodes_list, curr, &tail);
        head++; }
    printf("\n");
    free(nodes_list);
}


/*********** Mark all nodes connected to head as visited ***********/


void sort_connected(Node *head) {

    int total = 1;
    int index = 0;
    Node **unchecked;

    if (head == NULL) {
        return; }

    unchecked = malloc(sizeof(Node *));
    unchecked[0] = head;
    head->visited = 1;
    
    while (index < total) {
        Node *current = unchecked[index];
        unchecked = add_adjacent_node(unchecked, current, &total);
        index++;
    }
    free(unchecked);
}


/*********** Reset visitid flags and parent pointers ***********/


void reset_visited(Node **nodes, int size) {

    int index = 0;

    while (index < size) {
        nodes[index]->visited = 0;
        nodes[index]->parent = NULL;
        index++;
    }
}


/*********** Return array of nodes isolated from head ***********/


Node **get_unconnected_nodes(Node **nodes, int size, Node *head) {

    int isolated_count = 0;
    Node **isolated_list = malloc(sizeof(Node *) *(size + 1));

    reset_visited(nodes, size);
    sort_connected(head);
    for (int i = 0; i < size; i++) {
        if (nodes[i]->visited == 0) {
            isolated_list[isolated_count] = nodes[i];
            isolated_count++;
        }
    }
    isolated_list[isolated_count] = NULL;
    return isolated_list;
}


/*********** Find shortest path from start do end via BFS ***********/


int find_path(Node **nodes, int size, Node *start, Node *end) {

    int total = 1;
    int index = 0;
    Node **to_visit = malloc(sizeof(Node *));

    reset_visited(nodes, size);
    to_visit[0] = start;
    start->visited = 1;
    while (index < total && to_visit[index] != end) {
        to_visit = add_adjacent_node(to_visit, to_visit[index], &total);
        index++;
    }
    free(to_visit);
    return end->visited;
}


/*********** Print shortest path from start to end ***********/


void print_path(Node *end, int size) {

    int *path = malloc(sizeof(int) * size);
    int count = 0;
    Node *current = end;

    while (current != NULL) {
        path[count] = current->id;
        count++;
        current = current->parent;}
        printf("pathfinding:\n");

    for (int i = count - 1; i >= 0; i--) {
        printf("%d", path[i]);
        if (i > 0) {
            printf(" ");
        }
    }
    printf("\n");
    free(path);
}


/********** Free all allocated nodes and link array **********/


void free_nodes(Node **nodes) {

    int i = 0;

    if (nodes == NULL)
        return;
    while (nodes[i] != NULL) {
        free(nodes[i]->links);
        free(nodes[i]);
        i++;
    }
    free(nodes);
}

