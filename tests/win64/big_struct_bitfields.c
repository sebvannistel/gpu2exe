/* Bit-fields in global structs whose initial values are long enough for the separate step for large structs.
   That step used to write them as whole ints, over the members next to them. */
#include <stdio.h>
struct In { int a[4][2]; float f; const char *s; struct { const char *p; unsigned char c; short h; } t[2]; };
struct Big { const char *name; char c; int b12 : 12; struct In in[4]; unsigned u3 : 3, u5 : 5; short after; };
#define ROWS { {{{1,2},{3,4},{5,6},{7,8}}, 1.5f, "s", {{"p", 1, 2}, {"q", 3, 4}}}, {{{9,10},{11,12},{13,14},{15,16}}, 2.5f, "t", {{"r", 5, 6}, {"u", 7, 8}}}, \
               {{{1,2},{3,4},{5,6},{7,8}}, 3.5f, "v", {{"w", 1, 2}, {"x", 3, 4}}}, {{{1,2},{3,4},{5,6},{7,8}}, 4.5f, "y", {{"z", 1, 2}, {"a", 3, 4}}} }
struct Big one = { "one", 98, 672, ROWS, 5, 21, -7 };
static struct Big two = { .name = "two", .c = 98, .b12 = -672, .in = ROWS, .u3 = 6, .u5 = 9, .after = 77 };
struct Big many[2] = { { "m0", 11, 1, ROWS, 1, 2, 3 }, { "m1", 12, {-5}, ROWS, 7, 31, 4 } };
static int bad;
static void check(const struct Big *b, int c, int b12, int u3, int u5, int after) {
    if (b->c == c && b->b12 == b12 && b->u3 == (unsigned)u3 && b->u5 == (unsigned)u5 && b->after == after && b->in[3].t[1].h == 4 && b->in[1].a[3][1] == 16) return;
    bad++; printf("%s: %d %d %d %d %d\n", b->name, b->c, b->b12, b->u3, b->u5, b->after);
}
int main(void) {
    check(&one, 98, 672, 5, 21, -7); check(&two, 98, -672, 6, 9, 77); check(&many[0], 11, 1, 1, 2, 3); check(&many[1], 12, -5, 7, 31, 4);
    puts(bad ? "FAILED" : "ok"); return bad != 0;
}
