#include <stdio.h>

typedef struct n{

	int id;
	struct n **links;

} Nodes;

void get_start(FILE *);

void get_end(FILE *);
