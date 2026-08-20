#include <stdio.h>
#include <stdlib.h>

typedef unsigned char u8;

typedef struct NodeT {
    struct NodeT* left;
    struct NodeT* right;
    char c;
    // For ranges
    char lbound;
    char rbound;
} Node;

typedef struct {
    Node* back;
    Node* front;
} Frag;

const char ANY = '\0';
const char BLANK = '\1';
const char RANGE = '\254';
const char END = '\255';

constexpr u8 MAX_NODES = 255;

static Node* nodes[MAX_NODES];
static u8 node_count = 0;

/* ----- Functions ----- */

Node* init_node(char c) {
    if (node_count == MAX_NODES) {
        printf("[ERR]  -.- Max nodes reached\n");
        return nullptr;
    }

    Node* node = malloc(sizeof(Node));
    node->left = node->right = nullptr;
    node->c = c;
    nodes[ node_count++ ] = node;
    return node;
}

Frag* parse_range(const char* begin) {
    // Segment of regex just after '['

    Node* base = init_node(BLANK);
    Node* front = base;
    Node* end = init_node(BLANK);
    Node* node;

    char lbound, rbound;

    while (*begin != ']') {
        lbound = *begin++;

        if (*begin++ != '-') {
            printf("[ERR]  -.- Invalid syntax, expected '-', got '%c'\n", *(begin-1));
            return nullptr;
        }

        rbound = *begin++;

        node = init_node(RANGE);
        node->lbound = lbound;
        node->rbound = rbound;
        if (front->right) front = front->right;
        front->left = node;
        front->right = init_node(BLANK);
        node->left = end;
    }

    front->right = nullptr;

    Frag* frag = malloc(sizeof(Frag));
    frag->back = base;
    frag->front = end;

    return frag;
}

Frag* patch_stack(Frag* stack[], u8 elements, bool final) {
    if (!elements) printf("[WARN] -.- No elements ?\n");

    Node* back = stack[0]->back;
    Node* front = stack[0]->front;

    free(stack[0]);

    for (u8 i = 1; i < elements; ++i) {
        front->left = stack[i]->back;
        front = stack[i]->front;
        if (final) free(stack[i]); // The Frag
    }

    if (final) {
        front->left = init_node(END);
        front = front->left;
    }

    Frag* frag = malloc(sizeof(Frag));

    frag->back = back;
    frag->front = front;

    return frag;
}

Frag* parse_regex(const char* regex) {
    Frag* stack[MAX_NODES];
    u8 i = 0;

    #define PUSH(stack, i, frag) ((stack)[(i)++] = (frag))
    #define POP(stack, i, frag) ((frag) = (stack)[--(i)])

    Frag* frag;
    Node* blank;

    bool escape = false;
    bool or = false;

    while (*regex) {
        char c = *regex++;

        if (escape) {
            escape = false;
            goto literal;
        }

        switch (c) {
            case '|':
                if (or) {
                    printf("[ERR]  -.- Sequential | operators. What are you doing...\n");
                    return nullptr;
                }

                if (i == 0) {
                    printf("[ERR]  -.- Need left argument for | operator\n");
                    return nullptr;
                }

                or = true;
                continue;

            case '\\':
                escape = true;
                continue;

            case '(':
                frag = parse_regex(regex);
                u8 nests = 1;

                while (nests) {
                    char chr = *regex++;
                    if (chr == '(') ++nests;
                    if (chr == ')') --nests;
                }

                break;

            case ')':
                // PUSH(stack, i, frag);
                return patch_stack(stack, i, false);

            case '[':
                frag = parse_range(regex);
                while (*regex++ != ']');
                break;

            case '?':
                blank = init_node(BLANK);
                POP(stack, i, frag);
                blank->left = frag->back;
                blank->right = init_node(BLANK);
                frag->back = blank;
                frag->front->left = blank->right;
                frag->front = frag->front->left;
                break;

            case '+':
                POP(stack, i, frag);
                frag->front->left = frag->back;
                frag->front->right = init_node(BLANK);
                frag->front = frag->front->right;
                break;

            case '*':
                blank = init_node(BLANK);
                POP(stack, i, frag);
                blank->left = frag->back;
                blank->right = init_node(BLANK);
                frag->back->right = frag->back;
                frag->back = blank;
                frag->front->left = blank->right;
                frag->front = frag->front->left;
                break;

            case '.':
                c = ANY;
                // Fall down to default

            literal:

            default:
                frag = malloc(sizeof(Frag));
                frag->back = init_node(c);
                frag->front = frag->back;
        }

        if (or) {
            or = false;
            Frag* larg;
            POP(stack, i, larg);
            blank = init_node(BLANK);
            blank->left = larg->back;
            blank->right = frag->back;
            frag->back = blank;
            blank = init_node(BLANK);
            larg->front->left = blank;
            frag->front->left = blank;
            frag->front = blank;
        }

        PUSH(stack, i, frag);
    }

    return patch_stack(stack, i, true);
}

void debug_node(const Node* node) {
    printf("[INFO] -.- Node has char %c %d\n", node->c, (int)node->c);

    if (node->left && node->left != node) {
        printf("[INFO] -.- has left\n");
        debug_node(node->left);
    }

    if (node->right && node->right != node) {
        printf("[INFO] -.- has right\n");
        debug_node(node->right);
    }
}

bool match(const Node* graph, const char* string) {
    if (graph == NULL) return false;
    if (graph->c == END) return *string == '\0';

    const char c = *string++;
    const char gc = graph->c;

    bool in_range = false;

    if (gc == RANGE) {
        in_range = graph->lbound <= c && c <= graph->rbound;
    }

    if (gc == BLANK || gc == c || gc == ANY || in_range) {
        if (gc == BLANK) --string; // Don't consume
        return match(graph->left, string) || match(graph->right, string);
    }

    return false;
}

int main(int argc, char** argv) {
    const char* regex = "a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?a?aaaaaaaaaaaaaaaaaaaaaaaaaaaaa";
    Frag* graph = parse_regex(regex);

    printf("match: %d\n", match(graph->back, "aaaaaaaaaaaaaaaaaaaaaaaaaaaaa"));

    while (node_count) free(nodes[ node_count-- ]);
    free(*nodes);

    free(graph);

    return 0;
}

