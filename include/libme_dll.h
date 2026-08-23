#include <stdio.h>
#include <stdlib.h>

#ifndef LIBME_DLL_H
#define LIBME_DLL_H

/*
* Type agnostic Dynamic Linked List
* Copied (and modified) on August 20, 2026
*/

typedef struct DLLNodeT {
    void* value;
    struct DLLNodeT* prev;
    struct DLLNodeT* next;
} DLLNode;

typedef struct {
    size_t nodes;
    bool free_value;

    bool (*match)(void* const, void* const);

    DLLNode* front;
    DLLNode* back;
} DLL;

typedef struct {
    DLL* keys;
    DLL* values;
} HashMap;

bool _match_int(void* const a, void* const b) {
    return *(int*)a == *(int*)b;
}

bool match_pointer(void* const a, void* const b) {
    return a == b;
}

// Write your own _match_struct functions for your datatype

DLL* dll_init(bool (*match)(void* const, void* const), bool free_value);

static void __remove_node(DLLNode* node);

void dll_clear(DLL* dll);

void dll_free(DLL* dll);

void* dll_pop(DLL* dll);

void dll_push(DLL* dll, void* value);

void* dll_peek_front(DLL* dll);

void* dll_peek_back(DLL* dll);

void dll_insert_back(DLL* dll, size_t index, void* value);

void dll_insert_front(DLL* dll, size_t index, void* value);

void dll_rotate(DLL* dll, size_t n);

void dll_extend(DLL* left, DLL* right);

void dll_merge(DLL* left, DLL* right);

int dll_indexof(DLL* dll, void* value);

size_t dll_countof(DLL* dll, void* value);

void dll_remove(DLL* dll, void* value);

void dll_erase(DLL* dll, size_t index);

void* dll_peek(DLL* dll, size_t index);

void dll_reverse(DLL* dll);

DLL* dll_copy(DLL* dll);

HashMap* hashmap_init(
    bool (*match_keys)(void* const, void* const),
    bool (*match_values)(void* const, void* const)
);

void hashmap_clear(HashMap* map);

void hashmap_free(HashMap* map);

bool hashmap_contains_key(HashMap* map, void* key);

bool hashmap_contains_value(HashMap* map, void* value);

bool hashmap_set(HashMap* map, void* key, void* value);

void* hashmap_lookup(HashMap* map, void* key);

bool hashmap_erase(HashMap* map, void* key);

bool hashmap_is_empty(HashMap* map);

void* hashmap_pop_key(HashMap* map);

void* hashmap_pop_value(HashMap* map);

#ifdef LIBME_DLL_IMPLEMENTATION

DLL* dll_init(bool (*match)(void* const, void* const), bool free_value) {
    // Allocates memory for a new DLL object
    // You must specify the size of the datatype
    // as well as an equality verifying function

    DLL* dll = malloc(sizeof(DLL));

    dll->nodes = 0;
    dll->free_value = free_value;
    dll->match = match;
    dll->front = NULL;
    dll->back = NULL;

    return dll;
}

static void __remove_node(DLLNode* node) {
    // Internal function, user should not call this

    if (node == NULL) return;
    if (node->prev) node->prev->next = node->next;
    if (node->next) node->next->prev = node->prev;
    free(node);
}

void dll_clear(DLL* dll) {
    // Clears all of the nodes in the DLL

    if (!dll->nodes) return;

    DLLNode* back = dll->back;

    while (back) {
        DLLNode* buffer = back;
        back = back->next;
        if (dll->free_value) free(buffer->value);
        free(buffer);
    }

    dll->nodes = 0;
}

void dll_free(DLL* dll) {
    // Call this after you're done with your DLL

    dll_clear(dll);
    free(dll);
}

void* dll_pop(DLL* dll) {
    // Removes the front node and returns its value

    if (!dll->nodes) return NULL;

    void* value = dll->front->value;
    DLLNode* buffer = dll->front;
    dll->front = dll->front->prev;
    free(buffer);

    if (dll->front) dll->front->next = NULL;
    if (!--dll->nodes) dll->back = NULL;
    return value;
}

void dll_push(DLL* dll, void* value) {
    // Appends a new node with a given value to the back of the DLL

    DLLNode* node = malloc(sizeof(DLLNode));
    node->value = value;
    node->next = dll->back;
    node->prev = NULL;

    if (dll->back) dll->back->prev = node;
    dll->back = node;

    if (!dll->nodes) dll->front = node;
    ++dll->nodes;
}

void* dll_peek_front(DLL* dll) {
    // Returns the value of the front node

    if (dll->front) return dll->front->value;
    return NULL;
}

void* dll_peek_back(DLL* dll) {
    // Returns the value of the back node

    if (dll->back) return dll->back->value;
    return NULL;
}

// void dll_insert_back(DLL* dll, size_t index, void* value);

void dll_insert_front(DLL* dll, size_t index, void* value) {
    // Insert a node with a given value at a
    // given index, counting from the front

    if (index > dll->nodes) return;

    if (index == dll->nodes) {
        dll_insert_back(dll, 0, value);
        return;
    }

    DLLNode* new_node = malloc(sizeof(DLLNode));
    new_node->value = value;

    DLLNode* node = dll->front;
    while (index--) node = node->prev;
    if (node->next) node->next->prev = new_node;
    else dll->front = new_node;

    new_node->next = node->next;
    node->next = new_node;
    new_node->prev = node;

    ++dll->nodes;
}

void dll_insert_back(DLL* dll, size_t index, void* value) {
    // Insert a node with a given value at a
    // given index, counting from the back

    if (index > dll->nodes) return;

    if (index == dll->nodes) {
        dll_insert_front(dll, 0, value);
        return;
    }

    DLLNode* new_node = malloc(sizeof(DLLNode));
    new_node->value = value;

    DLLNode* node = dll->back;
    while (index--) node = node->next;
    if (node->prev) node->prev->next = new_node;
    else dll->back = new_node;

    new_node->prev = node->prev;
    node->prev = new_node;
    new_node->next = node;

    ++dll->nodes;
}

void dll_rotate(DLL* dll, size_t n) {
    // Rotates the nodes of the DLL from
    // back to front, n times. ( 1 < 2 < 3 )
    // shifted once becomes ( 2 < 3 < 1 )

    if (dll->nodes < 2 || !n) return;
    n %= dll->nodes;
    if (!n) return;

    DLLNode* new_front = dll->front;
    while (n--) new_front = new_front->prev;
    DLLNode* new_back = new_front->next;

    dll->back->prev = dll->front;
    dll->front->next = dll->back;
    new_front->next = NULL;
    new_back->prev = NULL;
    dll->front = new_front;
    dll->back = new_back;
}

void dll_extend(DLL* left, DLL* right) {
    // Appends all nodes of 'right' to 'left'
    // Keeps right intact (effectively copies its nodes)

    DLLNode* rnode = right->front;

    for (size_t i = 0; i < right->nodes; ++i) {
        dll_push(left, rnode->value);
        rnode = rnode->prev;
    }

    left->nodes += right->nodes;
}

void dll_merge(DLL* left, DLL* right) {
    // Moves all nodes from 'right' to 'left'
    // 'right' is no longer valid and doesn't exist

    if (!right || !right->front || !left || !left->front) return;

    left->back->prev = right->front;
    right->front->next = left->back;
    left->back = right->back;
    left->nodes += right->nodes;

    free(right);
}

int dll_indexof(DLL* dll, void* value) {
    // Returns the index of the first node with
    // a given value, or -1 if no such node exists

    int i = 0;
    DLLNode* node = dll->front;

    while (node) {
        if (dll->match(node->value, value)) return i;
        node = node->prev;
        ++i;
    }

    return -1;
}

size_t dll_countof(DLL* dll, void* value) {
    // Returns the number of nodes with a given value

    size_t count = 0;
    DLLNode* node = dll->front;

    while (node) {
        count += dll->match(node->value, value);
        node = node->prev;
    }

    return count;
}


void dll_remove(DLL* dll, void* value) {
    // Remove the first occurence of a node with a given value

    DLLNode* node = dll->front;
    while (node && !dll->match(node->value, value)) node = node->prev;
    if (!node) return;
    if (node == dll->front) dll->front = node->prev;
    if (node == dll->back) dll->back = node->next;
    __remove_node(node);
    --dll->nodes;
}

void dll_erase(DLL* dll, size_t index) {
    // Remove the node at a given index

    if (index >= dll->nodes) return;
    DLLNode* node = dll->front;
    while (index--) node = node->prev;
    __remove_node(node);
    --dll->nodes;
}

void* dll_peek(DLL* dll, size_t index) {
    // Returns the value of the node at a given index

    if (index >= dll->nodes || !dll->nodes) return nullptr;
    DLLNode* node = dll->front;
    while (index--) node = node->prev;
    return node->value;
}

void dll_reverse(DLL* dll) {
    // Reverse the DLLs nodes. ( 1 < 2 < 3 ) becomes ( 3 < 2 < 1 )

    if (!dll->nodes) return;
    for (size_t i = 0; i < dll->nodes - 1; ++i) {
        dll_insert_back(dll, i, dll_pop(dll));
    }
}

DLL* dll_copy(DLL* dll)  {
    // Generates a fresh new copy of a given DLL and returns it

    DLL* copy = dll_init(dll->match, dll->free_value);
    copy->nodes = dll->nodes;
    DLLNode* node = dll->front;

    for (size_t i = 0; i < dll->nodes; ++i) {
        dll_push(copy, node->value);
        node = node->prev;
    }

    return copy;
}

bool dll_set_index(DLL* dll, size_t index, void* value) {
    // Set the value of the node at a given index
    // Returns wether the given index got modified
    // (aka actually exists as well)

    if (index >= dll->nodes) return false;

    DLLNode* node = dll->front;
    while (index--) node = node->prev;
    node->value = value;

    return true;
}

HashMap* hashmap_init(
    bool (*match_keys)(void* const, void* const),
    bool (*match_values)(void* const, void* const)
) {
    // Returns a new HashMap, given the key and values comparison functions

    HashMap* map = malloc(sizeof(HashMap));

    map->keys = dll_init(match_keys, false);
    map->values = dll_init(match_values, false);

    return map;
}

void hashmap_clear(HashMap* map) {
    // Clears all key-value pairs

    dll_clear(map->keys);
    dll_clear(map->values);
}

void hashmap_free(HashMap* map) {
    // Nullifies the map :shock:
    // Doesn't free any DLL values

    dll_free(map->keys);
    dll_free(map->values);

    free(map);
}

bool hashmap_contains_key(HashMap* map, void* key) {
    return dll_indexof(map->keys, key) != -1;
}

bool hashmap_contains_value(HashMap* map, void* value) {
    return dll_indexof(map->values, value) != -1;
}

bool hashmap_set(HashMap* map, void* key, void* value) {
    // Adds a key-value pair to the map
    // Returns wether the key was overwritten
    // (aka already existed in the map)

    int index = dll_indexof(map->keys, key);

    if (index != -1) {
        dll_set_index(map->values, index, value);

        return true;
    } else {
        dll_push(map->keys, key);
        dll_push(map->values, value);

        return false;
    }
}

void* hashmap_lookup(HashMap* map, void* key) {
    // Returns the value associated with the key
    // If the key does not exist, returns a null pointer

    int index = dll_indexof(map->keys, key);

    if (index == -1) return nullptr;

    return dll_peek(map->values, index);
}

bool hashmap_erase(HashMap* map, void* key) {
    // Erases a key along with its value
    // Returns wether it succeeded
    // (aka the key existed)

    int index = dll_indexof(map->keys, key);

    if (index == -1) return false;

    dll_erase(map->keys, index);
    dll_erase(map->values, index);

    return true;
}

bool hashmap_is_empty(HashMap* map) {
    return map->keys->nodes == 0;
}

void* hashmap_pop_key(HashMap* map) {
    // Removes last key and returns it
    // Return nullptr on empty
    // Use with _pop_value to iterate over pairs

    if (hashmap_is_empty(map)) return nullptr;

    return dll_pop(map->keys);
}

void* hashmap_pop_value(HashMap* map) {
    // Removes last value and returns it
    // Return nullptr on empty
    // Use with _pop_key to iterate over pairs

    if (hashmap_is_empty(map)) return nullptr;

    return dll_pop(map->values);
}

#endif // LIBME_DLL_IMPLEMENTATION

#endif // LIBME_DLL_H

