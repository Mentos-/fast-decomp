/* A 16-byte string and a pair of them: pair_free passes its second string at +16 and its first at
 * +0 to str_free. An anchor typing str_free's parameter must not make the pair a string. */
#include <stdlib.h>

typedef struct Str { char *p; long long n; } Str;
typedef struct Pair { Str a; Str b; } Pair;

__attribute__((noinline)) void str_free(Str *s) {
    if (s->n > 15)
        free(s->p);
}

__attribute__((noinline)) void pair_free(Pair *q) {
    str_free(&q->b);
    str_free(&q->a);
}

int main(int argc, char **argv) {
    Pair *q = calloc(1, sizeof *q);
    q->a.n = argc;
    q->b.n = argc + 1;
    q->b.p = argv[0];
    pair_free(q);
    Str *s = calloc(1, sizeof *s);
    s->n = argc;
    str_free(s);
    return (int)(q->a.n + s->n);
}
