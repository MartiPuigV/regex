#include <stdio.h>
#include <stdlib.h>

#include "regex.h"

size_t run_tests(char* test_name, char* regex, char** strings, bool* asserts, size_t test_count) {
    Frag* graph = parse_regex(regex);

    if (!graph) {
        printf("[ERR]  -.- Failed to compile regex %s for test %s\n", regex, test_name);
        return 0;
    }

    printf("[INFO] -.- Compiled regex %s for test %s\n", regex, test_name);

    size_t passed = 0;

    for (size_t i = 0; i < test_count; ++i) {
        if ( match(graph, strings[i]) != asserts[i] ) {
            printf("[ERR]  -.- Failed to assert %s test n.%zu\n", test_name, i);
            printf("\t Conclusion %d for regex %s against string %s wasn't right\n", !asserts[i], regex, strings[i]);
        } else {
            printf("[INFO] -.- Passed test n. %zu of %s\n", i, test_name);
            ++passed;
        }
    }

    free(graph);

    printf("Passed %zu tests\n", passed);

    return passed;
}

int main(int argc, char** argv) {
    nodes = dll_init(match_pointer, true);

    char* literal_strings[] = {
        "abc123", "abc1234", "123abc", "aabc123", "bc123", ""
    };

    bool literal_asserts[] = {
        true, false, false, false, false, false
    };

    run_tests("literal chars", "abc123", literal_strings, literal_asserts, 6);

    char* range_strings[] = {
        "0aZ", "1az", "23aZ", "1AZ", "4a", ""
    };

    bool range_asserts[] = {
        true, false, false, false, false, false
    };

    run_tests("ranges", "[0-9][a-z][A-Z]", range_strings, range_asserts, 6);

    char* paren_strings[] = {
        "ab", "ac", "abac", "abacabac", "abc", ""
    };

    bool paren_asserts[] = {
        true, true, false, false, false, false
    };

    run_tests("parenthesis", "(ab)|(ac)", paren_strings, paren_asserts, 6);

    char* op_strings[] = {
        "ab", "ac", "aaaac", "bc", "abbc", ""
    };

    bool op_asserts[] = {
        true, true, true, false, false, false
    };

    run_tests("operators", "a+b?c*", op_strings, op_asserts, 6);

    char* multi_strings[] = {
        "a0a1a2b", "a9ABC", "a0aaa8aaABC", "aaaba", "a12a", ""
    };

    bool multi_asserts[] = {
        true, true, true, false, false, false
    };

    run_tests("multi", "(a[0-9]?)+([a-z]|([A-Z]+))", multi_strings, multi_asserts, 6);

    char* macro1_strings[] = {
        "ABc", "aBC", "1Bc", "Ab", "abc", ""
    };

    bool macro1_asserts[] = {
        true, false, true, false, false, false
    };

    run_tests("macro1", "\\a+\\U\\l", macro1_strings, macro1_asserts, 6);

    char* macro2_strings[] = {
        "123", "0", "a12", "12a", "1a2", ""
    };

    bool macro2_asserts[] = {
        true, true, false, false, false, false
    };

    run_tests("macro2", "\\n+", macro2_strings, macro2_asserts, 6);

    dll_free(nodes);

    return 0;
}

