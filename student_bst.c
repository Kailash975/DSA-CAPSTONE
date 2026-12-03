/*
 * DSA CAPSTONE PROJECT
 * Title   : Student Records by USN
 * Dataset : Binary Search Tree (BST), keyed on USN
 * USN fmt : 1DS25AI043  ->  1 | DS | 25 | AI | 043
 *
 * Menu: 1 Add   2 Search   3 Delete   4 Display all   5 Exit
 *   Add     -> BST insert
 *   Search  -> BST search
 *   Delete  -> BST delete (0, 1 or 2 children)
 *   Display -> inorder traversal (gives USN-sorted order)
 * Records are loaded from students.txt at start and saved automatically
 * after every add/delete (written in preorder, so the tree shape is kept).
 *
 * Compile: gcc -Wall -o student_bst student_bst.c
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define USN_LEN   10
#define NAME_LEN  50
#define FILE_NAME "students.txt"

typedef struct Student {
    char usn[USN_LEN + 1];
    char name[NAME_LEN];
    float cgpa;
    struct Student *left, *right;
} Student;

/* ---------------- input helpers ---------------- */

/* Reads one line; returns 0 on end of input. */
static int read_line(const char *prompt, char *buf, int size)
{
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, size, stdin)) return 0;
    buf[strcspn(buf, "\r\n")] = '\0';
    return 1;
}

/* Keeps asking until a number is typed; a blank Enter just asks again. */
static int read_choice(void)
{
    char b[32], *end;
    long v;
    for (;;) {
        if (!read_line("Enter your choice: ", b, sizeof b)) return 5;   /* EOF -> exit */
        if (b[0] == '\0') continue;                                      /* Enter alone: ask again */
        v = strtol(b, &end, 10);
        while (*end == ' ') end++;
        if (*end == '\0') return (int)v;
        printf("  Please type a number from 1 to 5.\n");
    }
}

static float read_cgpa(void)
{
    char b[32];
    float v;
    for (;;) {
        read_line("CGPA (0-10)           : ", b, sizeof b);
        if (sscanf(b, "%f", &v) == 1 && v >= 0 && v <= 10) return v;
        printf("  Invalid CGPA, try again.\n");
    }
}

/* Validates 1DS25AI043: digit, 2 letters, 2 digits, 2 letters, 3 digits.
 * Upper-cases the text and turns a letter O typed in a digit position into 0
 * (so 1DS25AIO43 becomes 1DS25AI043). */
static int normalize_usn(char *s)
{
    int i;
    if (strlen(s) != USN_LEN) return 0;
    for (i = 0; i < USN_LEN; i++) s[i] = (char)toupper((unsigned char)s[i]);
    for (i = 0; i < USN_LEN; i++)
        if ((i == 0 || i == 3 || i == 4 || i >= 7) && s[i] == 'O') s[i] = '0';
    if (!isdigit((unsigned char)s[0])) return 0;
    if (!isalpha((unsigned char)s[1]) || !isalpha((unsigned char)s[2])) return 0;
    if (!isdigit((unsigned char)s[3]) || !isdigit((unsigned char)s[4])) return 0;
    if (!isalpha((unsigned char)s[5]) || !isalpha((unsigned char)s[6])) return 0;
    if (!isdigit((unsigned char)s[7]) || !isdigit((unsigned char)s[8]) ||
        !isdigit((unsigned char)s[9])) return 0;
    return 1;
}

static void read_usn(const char *prompt, char *usn)
{
    char tmp[64];
    for (;;) {
        if (!read_line(prompt, tmp, sizeof tmp)) { usn[0] = '\0'; return; }
        if (strlen(tmp) == USN_LEN) {
            strcpy(usn, tmp);
            if (normalize_usn(usn)) return;
        }
        printf("  Invalid USN. Format example: 1DS25AI043\n");
    }
}

/* ---------------- BST core ---------------- */

static Student *new_node(const char *usn, const char *name, float cgpa)
{
    Student *n = (Student *)malloc(sizeof(Student));
    if (!n) { fprintf(stderr, "Out of memory\n"); exit(1); }
    strcpy(n->usn, usn);
    strncpy(n->name, name, NAME_LEN - 1);
    n->name[NAME_LEN - 1] = '\0';
    n->cgpa = cgpa;
    n->left = n->right = NULL;
    return n;
}

static Student *insert(Student *root, const char *usn, const char *name,
                       float cgpa, int *dup)
{
    int c;
    if (!root) return new_node(usn, name, cgpa);
    c = strcmp(usn, root->usn);
    if (c < 0)      root->left  = insert(root->left,  usn, name, cgpa, dup);
    else if (c > 0) root->right = insert(root->right, usn, name, cgpa, dup);
    else            *dup = 1;
    return root;
}

static Student *search(Student *root, const char *usn, int *steps)
{
    while (root) {
        int c = strcmp(usn, root->usn);
        (*steps)++;
        if (c == 0) return root;
        root = (c < 0) ? root->left : root->right;
    }
    return NULL;
}

static Student *find_min(Student *r) { while (r && r->left) r = r->left; return r; }

static Student *delete_node(Student *root, const char *usn, int *found)
{
    int c;
    if (!root) return NULL;
    c = strcmp(usn, root->usn);
    if (c < 0)      root->left  = delete_node(root->left,  usn, found);
    else if (c > 0) root->right = delete_node(root->right, usn, found);
    else {
        *found = 1;
        if (!root->left)  { Student *t = root->right; free(root); return t; }
        if (!root->right) { Student *t = root->left;  free(root); return t; }
        {   /* two children: copy inorder successor, then delete it */
            Student *s = find_min(root->right);
            int dummy = 0;
            strcpy(root->usn, s->usn);
            strcpy(root->name, s->name);
            root->cgpa = s->cgpa;
            root->right = delete_node(root->right, s->usn, &dummy);
        }
    }
    return root;
}

static void free_tree(Student *r)
{
    if (!r) return;
    free_tree(r->left);
    free_tree(r->right);
    free(r);
}

/* ---------------- display ---------------- */

static void print_header(void)
{
    printf("  %-12s %-28s %5s   %-6s %s\n", "USN", "Name", "CGPA", "Branch", "Batch");
    printf("  --------------------------------------------------------------\n");
}

static void print_row(const Student *s)
{
    printf("  %-12s %-28s %5.2f   %-6.2s 20%.2s\n",
           s->usn, s->name, s->cgpa, s->usn + 5, s->usn + 3);
}

static void inorder(Student *r, int *n)
{
    if (!r) return;
    inorder(r->left, n);
    print_row(r);
    (*n)++;
    inorder(r->right, n);
}

/* ---------------- file save / load ---------------- */

static void save_rec(Student *r, FILE *fp)
{
    if (!r) return;
    fprintf(fp, "%s|%s|%.2f\n", r->usn, r->name, r->cgpa);
    save_rec(r->left, fp);
    save_rec(r->right, fp);
}

static void save_file(Student *root)
{
    FILE *fp = fopen(FILE_NAME, "w");
    if (!fp) { printf("  (Could not save to %s)\n", FILE_NAME); return; }
    save_rec(root, fp);
    fclose(fp);
}

static Student *load_file(Student *root, int *loaded)
{
    FILE *fp = fopen(FILE_NAME, "r");
    char line[128];
    *loaded = 0;
    if (!fp) return root;
    while (fgets(line, sizeof line, fp)) {
        char *usn = strtok(line, "|");
        char *name = strtok(NULL, "|");
        char *cg = strtok(NULL, "\r\n");
        int dup = 0;
        if (usn && name && cg && normalize_usn(usn)) {
            root = insert(root, usn, name, (float)atof(cg), &dup);
            if (!dup) (*loaded)++;
        }
    }
    fclose(fp);
    return root;
}

/* ---------------- menu actions ---------------- */

static Student *add_student(Student *root)
{
    char usn[USN_LEN + 1], name[NAME_LEN];
    float cg;
    int dup = 0;

    read_usn("USN (e.g. 1DS25AI043): ", usn);
    if (!usn[0]) return root;
    do {
        if (!read_line("Name                  : ", name, sizeof name)) return root;
        if (!name[0]) printf("  Name cannot be empty.\n");
    } while (!name[0]);
    cg = read_cgpa();

    root = insert(root, usn, name, cg, &dup);
    if (dup) printf("  USN %s already exists. Not added.\n", usn);
    else { printf("  Student %s added.\n", usn); save_file(root); }
    return root;
}

static void search_student(Student *root)
{
    char usn[USN_LEN + 1];
    int steps = 0;
    Student *s;

    if (!root) { printf("  No records yet.\n"); return; }
    read_usn("USN to search: ", usn);
    if (!usn[0]) return;
    s = search(root, usn, &steps);
    if (s) {
        print_header();
        print_row(s);
        printf("  Found after %d comparison(s).\n", steps);
    } else {
        printf("  USN %s not found.\n", usn);
    }
}

static Student *delete_student(Student *root)
{
    char usn[USN_LEN + 1];
    int found = 0;

    if (!root) { printf("  No records yet.\n"); return root; }
    read_usn("USN to delete: ", usn);
    if (!usn[0]) return root;
    root = delete_node(root, usn, &found);
    if (found) { printf("  Record %s deleted.\n", usn); save_file(root); }
    else printf("  USN %s not found.\n", usn);
    return root;
}

static void display_all(Student *root)
{
    int n = 0;
    if (!root) { printf("  No records yet.\n"); return; }
    print_header();
    inorder(root, &n);
    printf("  Total students: %d (sorted by USN)\n", n);
}

static void menu(void)
{
    printf("\n====== STUDENT RECORDS (BST) ======\n");
    printf(" 1. Add student\n");
    printf(" 2. Search student\n");
    printf(" 3. Delete student\n");
    printf(" 4. Display all students\n");
    printf(" 5. Exit\n");
    printf("===================================\n");
}

int main(void)
{
    Student *root = NULL;
    int ch, n;

    root = load_file(root, &n);
    if (n) printf("Loaded %d record(s) from %s.\n", n, FILE_NAME);

    for (;;) {
        menu();
        ch = read_choice();
        switch (ch) {
        case 1: root = add_student(root);    break;
        case 2: search_student(root);        break;
        case 3: root = delete_student(root); break;
        case 4: display_all(root);           break;
        case 5: free_tree(root); printf("Goodbye.\n"); return 0;
        default: printf("  Invalid choice. Please enter 1 to 5.\n");
        }
    }
}
