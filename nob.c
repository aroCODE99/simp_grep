#define NOB_IMPLEMENTATION
#define NOB_EXPERIMENTAL_DELETE_OLD
#define NOB_BUILD_INTO
#include "nob.h"

#define BUILD_FOLDER "build/"
#define SRC_FOLDER "src/"

// so this only rebuilds when this is modified
int main(int argc, char **argv) {
    NOB_GO_REBUILD_URSELF(argc, argv);

    if (!nob_mkdir_if_not_exists(BUILD_FOLDER)) return 1;
    
    Cmd cmd = { 0 }; // this is also The Dynamic Array
    nob_cmd_append(&cmd, "gcc", "-Wall", "-Wextra", "-ggdb", "-o", BUILD_FOLDER"grep", SRC_FOLDER"grep.c");
    if (!nob_cmd_run(&cmd)) return 1;
    /* Cmd run_cmd = { 0 }; */
    /* nob_cmd_append(&run_cmd, "./grep", "Hello", "test_file"); */
    /* if (!nob_cmd_run(&run_cmd)) return 1; */
    return 0;
}
