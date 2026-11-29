#include "library.h"



int main(int argc, char **argv) {

    int error;

    if (argc != 2) {
        return FILE_NOT_FOUND; }

        error = check_file_errors(argv[1]);
    
        if (error !=0) {
        return error;
    }

    FILE *file = fopen(argv[1], "r");
        if (file == NULL) {
            return FILE_NOT_FOUND;
        }
        
        nmb_nodes(file);
        printf("nodes: %d\n", nmb_nodes(file));
        nmb_links(file);
        get_start(file);
        get_end(file);
    
        fclose(file);

    return 0;
}

