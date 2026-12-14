/* Line Editor: the text is kept in a doubly linked list, one node per line. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAXLEN 1024

typedef struct Line {
    char *text;
    struct Line *prev, *next;
} Line;

static Line *head = NULL, *tail = NULL;
static int count = 0;
static int dirty = 0;   /* 1 when there are unsaved changes */

static char *copy(const char *s) {
    char *p = malloc(strlen(s) + 1);
    if (!p) { printf("Out of memory\n"); exit(1); }
    return strcpy(p, s);
}

static int readLine(const char *prompt, char *buf, int size) {
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, size, stdin)) return 0;
    if (!strchr(buf, '\n')) {            /* line too long: drop the rest */
        int c;
        while ((c = getchar()) != '\n' && c != EOF) {}
    }
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

static Line *getLine(int n) {
    Line *p = head;
    if (n < 1 || n > count) return NULL;
    while (--n) p = p->next;
    return p;
}

/* Insert text so that it becomes line number n (1 .. count+1). */
static int insertAt(int n, const char *text) {
    if (n < 1 || n > count + 1) return 0;
    Line *node = malloc(sizeof *node);
    if (!node) { printf("Out of memory\n"); exit(1); }
    Line *after = getLine(n);            /* NULL means add at the end */
    node->text = copy(text);
    node->next = after;
    node->prev = after ? after->prev : tail;
    if (node->prev) node->prev->next = node; else head = node;
    if (after) after->prev = node; else tail = node;
    count++;
    dirty = 1;
    return 1;
}

static int deleteAt(int n) {
    Line *p = getLine(n);
    if (!p) return 0;
    if (p->prev) p->prev->next = p->next; else head = p->next;
    if (p->next) p->next->prev = p->prev; else tail = p->prev;
    free(p->text);
    free(p);
    count--;
    dirty = 1;
    return 1;
}

static void clearAll(void) {
    while (head) deleteAt(1);
    dirty = 0;
}

static void printAll(void) {
    int n = 1;
    if (!head) { printf("(empty)\n"); return; }
    for (Line *p = head; p; p = p->next) printf("%3d | %s\n", n++, p->text);
}

static void find(const char *word) {
    int n = 1, found = 0;
    for (Line *p = head; p; p = p->next, n++)
        if (strstr(p->text, word)) { printf("%3d | %s\n", n, p->text); found = 1; }
    if (!found) printf("Not found\n");
}

/* Replace the first occurrence of old with new on line n. */
static void substitute(int n, const char *old, const char *new) {
    Line *p = getLine(n);
    if (!p) { printf("No such line\n"); return; }
    char *at = strstr(p->text, old);
    if (!at) { printf("Word not found on that line\n"); return; }
    size_t before = (size_t)(at - p->text);
    char *result = malloc(strlen(p->text) - strlen(old) + strlen(new) + 1);
    if (!result) { printf("Out of memory\n"); exit(1); }
    memcpy(result, p->text, before);
    strcpy(result + before, new);
    strcat(result, at + strlen(old));
    free(p->text);
    p->text = result;
    dirty = 1;
}

static void saveFile(const char *name) {
    FILE *f = fopen(name, "w");
    if (!f) { printf("Cannot write %s\n", name); return; }
    for (Line *p = head; p; p = p->next) fprintf(f, "%s\n", p->text);
    if (fclose(f) != 0) { printf("Error while saving %s\n", name); return; }
    dirty = 0;
    printf("Saved %d line(s) to %s\n", count, name);
}

static void openFile(const char *name) {
    FILE *f = fopen(name, "r");
    if (!f) { printf("Cannot open %s\n", name); return; }
    char buf[MAXLEN];
    clearAll();
    while (fgets(buf, sizeof buf, f)) {
        buf[strcspn(buf, "\r\n")] = '\0';
        insertAt(count + 1, buf);
    }
    fclose(f);
    dirty = 0;
    printf("Opened %s (%d line(s))\n", name, count);
}

static void help(void) {
    printf("a            add lines at the end (end with a single .)\n"
           "i N          insert a line before line N\n"
           "r N          replace line N\n"
           "d N          delete line N\n"
           "p            print all lines\n"
           "f WORD       find WORD\n"
           "s N OLD NEW  change OLD to NEW on line N\n"
           "w FILE       save to FILE\n"
           "o FILE       open FILE\n"
           "h            help\n"
           "q            quit (q! quits without saving)\n");
}

int main(void) {
    char cmd[MAXLEN], text[MAXLEN], a[MAXLEN], b[MAXLEN];
    int n;
    printf("Line Editor. Type h for help.\n");
    while (readLine("> ", cmd, sizeof cmd)) {
        if (strcmp(cmd, "a") == 0) {
            while (readLine("", text, sizeof text) && strcmp(text, ".") != 0)
                insertAt(count + 1, text);
        } else if (sscanf(cmd, "i %d", &n) == 1) {
            if (n < 1 || n > count + 1) printf("No such line\n");
            else if (readLine("text: ", text, sizeof text)) insertAt(n, text);
        } else if (sscanf(cmd, "r %d", &n) == 1) {
            if (n < 1 || n > count) printf("No such line\n");
            else if (readLine("text: ", text, sizeof text)) { deleteAt(n); insertAt(n, text); }
        } else if (sscanf(cmd, "d %d", &n) == 1) {
            if (!deleteAt(n)) printf("No such line\n");
        } else if (strcmp(cmd, "p") == 0) {
            printAll();
        } else if (strncmp(cmd, "f ", 2) == 0 && cmd[2]) {
            find(cmd + 2);
        } else if (sscanf(cmd, "s %d %1023s %1023s", &n, a, b) == 3) {
            substitute(n, a, b);
        } else if (sscanf(cmd, "w %1023s", a) == 1) {
            saveFile(a);
        } else if (sscanf(cmd, "o %1023s", a) == 1) {
            if (dirty) printf("Save your changes first (w FILE)\n");
            else openFile(a);
        } else if (strcmp(cmd, "h") == 0) {
            help();
        } else if (strcmp(cmd, "q") == 0) {
            if (!dirty) break;
            printf("Unsaved changes. Use w FILE, or q! to quit anyway.\n");
        } else if (strcmp(cmd, "q!") == 0) {
            break;
        } else if (cmd[0]) {
            printf("Unknown command. Type h for help.\n");
        }
    }
    clearAll();
    return 0;
}
