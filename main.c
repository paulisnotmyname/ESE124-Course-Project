#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_NUMBER_OF_STEPS 100

#define EMPTY '.'
#define WALL '#'
#define BOOK 'B'
#define PUZZLE 'P' 
#define MARKED 'm' 

typedef struct { 
    int x, y; 
} Position;

typedef struct {
    Position items[MAX_SIZE];
    int top;
} Stack;

typedef struct {
    int x, y;
    int itchDir; // 0:NONE, 1:FRONT, 2:BACK, 3:LEFT, 4:RIGHT
    int itchDist;
    int books, points, steps;
    Stack memory;
    char map[1000][1000];
} VirtualAnt;

FILE *out;

void log_action(const char *action) {
    if (out) fprintf(out, "Action: %s\n", action);
}

void clear(Stack *s) { 
    s->top = -1; 
}
int isEmpty(Stack *s) { 
    return s->top == -1; 
}
int isFull(Stack *s) { 
    return s->top == MAX_SIZE - 1; 
}
void push(Stack *s, int x, int y) {
    if (!isFull(s)) { s->top++; s->items[s->top].x = x; s->items[s->top].y = y; }
}
Position pop(Stack *s) {
    if (!isEmpty(s)) return s->items[s->top--];
    return (Position){-1, -1};
}
Position peek(Stack *s) {
    if (!isEmpty(s)) return s->items[s->top];
    return (Position){-1, -1};
}

void check_tile(VirtualAnt *m) {
    if (m->map[m->x][m->y] == BOOK) {
        m->books++;
        m->map[m->x][m->y] = EMPTY;
        fprintf(out, "Michael found a book! (Total: %d)\n", m->books);
    } else if (m->map[m->x][m->y] == PUZZLE) {
        if (m->books > 0) {
            int earned = 1;
            m->points += earned;
            m->books--;
            m->map[m->x][m->y] = EMPTY;
            fprintf(out, "Solved puzzle for %d points! (Total: %d, Books left: %d)\n", earned, m->points, m->books);
        } else {
            fprintf(out, "Found a puzzle but need a book to solve it!\n");
        }
    }
}

void backtrack(VirtualAnt *m) {
    Position p = pop(&m->memory);
    if (p.x != -1) { m->x = p.x; m->y = p.y; 
        fprintf(out, "Backtracked to (%d, %d)\n", m->x, m->y); 
    }
}

void mark(VirtualAnt *m) { 
    m->map[m->x][m->y] = MARKED; 
}
void move_f(VirtualAnt *m) { 
    if (m->x + 1 < 1000 && m->map[m->x+1][m->y] != WALL) { 
        m->x++; m->steps++; check_tile(m); 
    } 
}
void move_b(VirtualAnt *m) { 
    if (m->x - 1 >= 0 && m->map[m->x-1][m->y] != WALL) { 
        m->x--; m->steps++; check_tile(m); 
    } 
}
void move_l(VirtualAnt *m) { 
    if (m->y - 1 >= 0 && m->map[m->x][m->y-1] != WALL) { 
        m->y--; m->steps++; check_tile(m); 
    } 
}
void move_r(VirtualAnt *m) { 
    if (m->y + 1 < 1000 && m->map[m->x][m->y+1] != WALL) { 
        m->y++; m->steps++; check_tile(m); 
    } 
}


void cwf(VirtualAnt *m) {
    int c = 0, x = m->x + 1;
    while (x < 1000 && m->map[x][m->y] != WALL) { 
        c++; 
        x++; 
    }
    if (c > 0) { 
        m->itchDir = 1; 
        m->itchDist = c; 
    }
}
void cwb(VirtualAnt *m) {
    int c = 0, x = m->x - 1;
    while (x >= 0 && m->map[x][m->y] != WALL) { 
        c++; 
        x--; 
    }
    if (c > 0) { 
        m->itchDir = 2; 
        m->itchDist = c; 
    }
}
void cwl(VirtualAnt *m) {
    int c = 0, y = m->y - 1;
    while (y >= 0 && m->map[m->x][y] != WALL) { 
        c++; 
        y--; 
    }
    if (c > 0) { 
        m->itchDir = 3; 
        m->itchDist = c; 
    }
}
void cwr(VirtualAnt *m) {
    int c = 0, y = m->y + 1;
    while (y < 1000 && m->map[m->x][y] != WALL) { 
        c++; 
        y++; 
    }
    if (c > 0) { 
        m->itchDir = 4; 
        m->itchDist = c; 
    }
}

void bjpi(VirtualAnt *m) {
    if (m->itchDir == 0) return;
    for (int i = 0; i < m->itchDist; i++) {
        if (m->itchDir == 1) move_f(m); else if (m->itchDir == 2) move_b(m);
        else if (m->itchDir == 3) move_l(m); else if (m->itchDir == 4) move_r(m);
        if (m->steps >= MAX_NUMBER_OF_STEPS) break;
    }
    m->itchDir = 0;
}

void cjpi(VirtualAnt *m) {
    if (m->itchDir == 0) return;
    if (m->itchDir == 1) move_f(m); else if (m->itchDir == 2) move_b(m);
    else if (m->itchDir == 3) move_l(m); else if (m->itchDir == 4) move_r(m);
    m->itchDir = 0;
}

void execute_action(char *cmd, VirtualAnt *m) {
    log_action(cmd);
    if (strcmp(cmd, "MOVE_F") == 0) move_f(m);
    else if (strcmp(cmd, "MOVE_B") == 0) move_b(m);
    else if (strcmp(cmd, "MOVE_L") == 0) move_l(m);
    else if (strcmp(cmd, "MOVE_R") == 0) move_r(m);
    else if (strcmp(cmd, "CWF") == 0) cwf(m);
    else if (strcmp(cmd, "CWB") == 0) cwb(m);
    else if (strcmp(cmd, "CWL") == 0) cwl(m);
    else if (strcmp(cmd, "CWR") == 0) cwr(m);
    else if (strcmp(cmd, "BJPI") == 0) bjpi(m);
    else if (strcmp(cmd, "CJPI") == 0) cjpi(m);
    else if (strcmp(cmd, "MARK") == 0) mark(m);
    else if (strcmp(cmd, "PUSH") == 0) push(&m->memory, m->x, m->y);
    else if (strcmp(cmd, "POP") == 0) pop(&m->memory);
    else if (strcmp(cmd, "PEEK") == 0) peek(&m->memory);
    else if (strcmp(cmd, "CLEAR") == 0) clear(&m->memory);
    else if (strcmp(cmd, "BACKTRACK") == 0) backtrack(m);
    else fprintf(out, "Action: UNKNOWN (%s)\n", cmd);
}

int main() {
    VirtualAnt michael = { .x = 1, .y = 1, .itchDir = 0, .itchDist = 0, .books = 0, .points = 0, .steps = 0 };
    clear(&michael.memory);

    FILE *fm = fopen("../maze.txt", "r");

    for (int i = 0; i < 1000; i++){
        fscanf(fm, "%20s", michael.map[i]);
    }
    fclose(fm);


    FILE *fi = fopen("../input.txt", "r");
    out = fopen("../output.txt", "w");
    if (!out) {
        fprintf(stderr, "Unable to open output.txt for writing\n");
        return 1;
    }
    check_tile(&michael);
    
    char cmds[1000][20];
    int count = 0;
    while (count < 1000 && fscanf(fi, "%19s", cmds[count]) != EOF) count++;
    fclose(fi);

    for (int i = 0; i < count && michael.steps < MAX_NUMBER_OF_STEPS; i++) {
        if (strcmp(cmds[i], "RP") == 0) {
            int n = atoi(cmds[i+1]), t = atoi(cmds[i+2]), start = i + 3;
            fprintf(out, "Action: RP n=%d t=%d\n", n, t);
            for (int r = 0; r < t && michael.steps < MAX_NUMBER_OF_STEPS; r++) {
                for (int j = 0; j < n && michael.steps < MAX_NUMBER_OF_STEPS; j++) {
                    execute_action(cmds[start + j], &michael);
                    if (michael.steps >= MAX_NUMBER_OF_STEPS) goto done;
                }
            }
            i += (n + 2);
        } else {
            execute_action(cmds[i], &michael);
            if (michael.steps >= MAX_NUMBER_OF_STEPS) break;
        }
    }

done:

    fprintf(out, "\nSimulation Over. Steps: %d, Points: %d\n", michael.steps, michael.points);
    fclose(out);
    return 0;
}