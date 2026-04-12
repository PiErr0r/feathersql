#include <stdbool.h>
#include <stdio.h>
#include <unistd.h>

#include <stdio.h>
#include <readline/readline.h>
#include <readline/history.h>

static int up_arrow_function(int count, int key) {
   printf("up pressed\n");
   return 0;
}
static int down_arrow_function(int count, int key) {
   printf("down pressed\n");
   return 0;
}
static int right_arrow_function(int count, int key) {
   printf("right pressed\n");
   return 0;
}
static int left_arrow_function(int count, int key) {
   printf("left pressed %d %d\n", count, key);
   return 0;
}

int main(void)
{
    char *c;
    rl_bind_keyseq("\\e[A", up_arrow_function);
    rl_bind_keyseq("\\e[B", down_arrow_function);
    rl_bind_keyseq("\\e[C", right_arrow_function);
    rl_bind_keyseq("\\e[D", left_arrow_function);
    do {
        c = readline ("hullo> ");
        printf(":: %s ::\n", c);
    } while (true);
    return 0;
}
