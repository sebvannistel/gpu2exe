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
/* Any value other than 0 is 1 in a _Bool, also if its lowest bit is 0. */
struct Flags { char c; _Bool t : 1; int i : 6; int pad[40]; _Bool w : 1, z : 1; };
struct Flags few = { 1, 2, -3, {1}, {6}, 0 };
struct Flags lots = { 1, 2, -3, {1,2,3,4,5,6,7,8,9,10,11,12,13,14,15,16,17,18,19,20,21,22,23,24,25,26,27,28,29,30,31,32,33,34,35,36,37,38,39,40}, 4, 0 };
struct Flags named = { .c = 1, .t = {256}, .i = -3, .w = 4 };
static int bad;
static void check_flags(const char *name, const struct Flags *f) {
    if (f->c == 1 && f->t == 1 && f->i == -3 && f->w == 1 && f->z == 0) return;
    bad++; printf("%s: %d %d %d %d %d\n", name, f->c, f->t, f->i, f->w, f->z);
}
static void check(const struct Big *b, int c, int b12, int u3, int u5, int after) {
    if (b->c == c && b->b12 == b12 && b->u3 == (unsigned)u3 && b->u5 == (unsigned)u5 && b->after == after && b->in[3].t[1].h == 4 && b->in[1].a[3][1] == 16) return;
    bad++; printf("%s: %d %d %d %d %d\n", b->name, b->c, b->b12, b->u3, b->u5, b->after);
}
int main(void) {
    check_flags("few", &few); check_flags("lots", &lots); check_flags("named", &named);
    check(&one, 98, 672, 5, 21, -7); check(&two, 98, -672, 6, 9, 77); check(&many[0], 11, 1, 1, 2, 3); check(&many[1], 12, -5, 7, 31, 4);
    puts(bad ? "FAILED" : "ok"); return bad != 0;
}
