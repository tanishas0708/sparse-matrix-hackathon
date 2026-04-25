#include <stdio.h>
#include <string.h>

#define N 10
#define MAXW 100
#define MAXE 1000

char lines[N][200] = {
"machine learning models require clean and structured data",
"artificial intelligence is transforming modern technology",
"data analysis helps uncover hidden trends and insights",
"algorithms play a key role in solving complex problems",
"practice improves coding skills and logical thinking",
"efficient systems depend on well designed data structures",
"patterns in data help in making accurate predictions",
"problem solving requires patience and consistency",
"organized data leads to better performance in applications",
"algorithms and logic are fundamental to computer science"
};

char words[MAXW][20];
int wc = 0;

int vals[MAXE];
int cols[MAXE];
int rptr[N + 1];

int countNZ = 0;

int find(char *w) {
for (int i = 0; i < wc; i++) {
if (strcmp(words[i], w) == 0)
return i;
}
return -1;
}

int add(char *w) {
int p = find(w);
if (p != -1) return p;

strcpy(words[wc], w);
wc++;
return wc - 1;
}

void makeMatrix() {
char temp[200];
char *tok;

for (int i = 0; i < N; i++) {
rptr[i] = countNZ;
strcpy(temp, lines[i]);
tok = strtok(temp, " ");
while (tok != NULL) {
int c = add(tok);
int flag = 0;

for (int j = rptr[i]; j < countNZ; j++) {
if (cols[j] == c) {
vals[j]++;
flag = 1;
break;
}
}
if (!flag) {
vals[countNZ] = 1;
cols[countNZ] = c;
countNZ++;
}

tok = strtok(NULL, " ");
}
}

rptr[N] = countNZ;
}

void printData() {
printf("vals: ");
for (int i = 0; i < countNZ; i++)
printf("%d ", vals[i]);

printf("\ncols: ");
for (int i = 0; i < countNZ; i++)
printf("%d ", cols[i]);
printf("\nrptr: ");
for (int i = 0; i <= N; i++)
printf("%d ", rptr[i]);

printf("\nwords:\n");
for (int i = 0; i < wc; i++)
printf("%d %s\n", i, words[i]);
}

int main() {
makeMatrix();
printData();
return 0;
}