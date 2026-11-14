#include <stdio.h>
#include <stdlib.h>

#include "libme_regex.h"

int main(int argc, const char** argv) {
    if (argc < 3) {
        printf("Usage: ./bin [regex] [string]\n");
        exit(1);
    }

    nodes = dll_init(match_pointer, true);

    const char* regex = argv[1];
    Frag* graph = parse_regex(regex);

    if (match(graph, argv[2])) {
        printf("There was a match\n");
    } else {
        printf("There was no match\n");
    }

    free(graph);

    dll_free(nodes);

    return 0;
}

