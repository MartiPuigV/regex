compile () {
    gcc -Iinclude -Wall -Werror -Wpedantic -g -O0 src/"$1".c -o ./output/"$1" && ./output/"$1"
}

compile "test"
compile "main"

