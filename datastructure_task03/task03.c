#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAXN 8192
#define MAXSTACK 4096

static char T[MAXN]; // 배열 기반 이진트리

typedef struct { int idx; int stage; } Frame;
static Frame st[MAXSTACK];
static int top = -1;

static void push(int idx) { st[++top] = (Frame){ idx,0 }; }
static void pop() { if (top >= 0) --top; }
static int empty() { return top < 0; }
static Frame* peek() { return &st[top]; }

static void parse(const char* s) {
    int n = strlen(s), i = 0;
    int root_used = 0;
    int last = 0;
    while (i < n) {
        char c = s[i];
        if (isspace((unsigned char)c)) { i++; continue; }

        if (isupper((unsigned char)c)) {
            int idx_new;
            if (!root_used) { // root
                idx_new = 1; root_used = 1;
            }
            else {
                Frame* p = peek();
                if (p->stage == 0) { // 왼쪽 자식
                    idx_new = p->idx * 2;
                    p->stage = 1;
                }
                else { // 오른쪽 자식
                    idx_new = p->idx * 2 + 1;
                }
            }
            T[idx_new] = c;
            last = idx_new;
            i++;
        }
        else if (c == '(') {
            push(last);
            i++;
        }
        else if (c == ')') {
            pop();
            i++;
        }
        else i++;
    }
}

/* ---- Pre-order ---- */
static void preorder() {
    int stk[MAXSTACK], tp = 0, first = 1;
    if (T[1]) stk[tp++] = 1;
    while (tp) {
        int u = stk[--tp];
        if (!first) printf(" "); first = 0;
        printf("%c", T[u]);
        int r = u * 2 + 1, l = u * 2;
        if (r < MAXN && T[r]) stk[tp++] = r;
        if (l < MAXN && T[l]) stk[tp++] = l;
    }
    printf("\n");
}

/* ---- In-order ---- */
static void inorder() {
    int stk[MAXSTACK], tp = 0;
    int cur = 1, first = 1;
    while ((cur < MAXN && T[cur]) || tp) {
        while (cur < MAXN && T[cur]) {
            stk[tp++] = cur;
            cur = cur * 2;
        }
        int u = stk[--tp];
        if (!first) printf(" "); first = 0;
        printf("%c", T[u]);
        cur = u * 2 + 1;
    }
    printf("\n");
}

/* ---- Post-order ---- */
static void postorder() {
    int stk[MAXSTACK], tp = 0;
    int last = 0, cur = 1, first = 1;
    while ((cur < MAXN && T[cur]) || tp) {
        if (cur < MAXN && T[cur]) {
            stk[tp++] = cur;
            cur = cur * 2;
        }
        else {
            int u = stk[tp - 1];
            int r = u * 2 + 1;
            if (r < MAXN && T[r] && last != r) {
                cur = r;
            }
            else {
                if (!first) printf(" "); first = 0;
                printf("%c", T[u]);
                last = u;
                tp--;
            }
        }
    }
    printf("\n");
}

int main() {
    char buf[1 << 16];
    if (!fgets(buf, sizeof(buf), stdin)) return 0;
    memset(T, 0, sizeof(T));
    parse(buf);

    printf("pre-order: "); preorder();
    printf("in-order: "); inorder();
    printf("post-order: "); postorder();
}
