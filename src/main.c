#include <stdio.h>
#include <stdlib.h>

int main(int argc, char** argv) {
    nodes = dll_init(match_pointer, true);

    const char* regex = "abc()[0-9]";
    Frag* graph = parse_regex(regex);

    if (!graph) {
        printf("[ERR]  -.- Failed to parse graph\n");
    } else {
        printf("match: %d\n", match(graph, "abc"));
        free(graph);
    }

    dll_free(nodes);

    return 0;
}

