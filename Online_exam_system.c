#include <stdio.h>
#include <string.h>
#include <stdlib.h>

struct Question {
    int id;
    char text[100];
    char optA[30], optB[30], optC[30], optD[30];
    char correct; 
};

void addQuestion() {
    FILE *f = fopen("quiz1.txt", "a");
    if (f == NULL) return;

    struct Question q;
    
    printf("\n--- Question Entry ---");
    printf("\nID: ");
    scanf("%d", &q.id);
    getchar(); 

    printf("Question: ");
    fgets(q.text, 100, stdin);
    q.text[strcspn(q.text, "\n")] = 0; 
    printf("A: "); scanf("%s", q.optA);
    printf("B: "); scanf("%s", q.optB);
    printf("C: "); scanf("%s", q.optC);
    printf("D: "); scanf("%s", q.optD);
    
    printf("Correct (A/B/C/D): ");
    scanf(" %c", &q.correct);

    fprintf(f, "%d|%s|%s|%s|%s|%s|%c\n", 
            q.id, q.text, q.optA, q.optB, q.optC, q.optD, q.correct);
    
    fclose(f);
    printf("\nData Saved.\n");
}

void takeTest() {
    FILE *f = fopen("quiz1.txt", "r");
    FILE *res = fopen("results.txt", "a");

    if (f == NULL) {
        printf("\nError: No questions found.\n");
        return;
    }

    struct Question q;
    char userAns, name[50];
    int finalScore = 0;

    printf("\nStudent Name: ");
    scanf("%s", name);

    while (fscanf(f, "%d|%[^|]|%[^|]|%[^|]|%[^|]|%[^|]| %c\n", 
           &q.id, q.text, q.optA, q.optB, q.optC, q.optD, &q.correct) != EOF) {
        
        printf("\nQ%d: %s", q.id, q.text);
        printf("\nA. %s  B. %s\nC. %s  D. %s\n", q.optA, q.optB, q.optC, q.optD);
        
        printf("Answer: ");
        scanf(" %c", &userAns);

        if (userAns == q.correct || userAns == (q.correct + 32)) {
            finalScore++;
        }
    }

    printf("\nResults for %s: %d\n", name, finalScore);

    fprintf(res, "User: %-15s | Marks: %d\n", name, finalScore);

    fclose(f);
    fclose(res);
}

int main() {
    int cmd;
    while(1) {
        printf("\n-----------------------");
        printf("\n  EXAM CONTROL PANEL");
        printf("\n-----------------------");
        printf("\n1. Add Question");
        printf("\n2. Launch Test");
        printf("\n3. Quit");
        printf("\nSelection: ");
        
        if (scanf("%d", &cmd) != 1) break;

        if (cmd == 1) {
            addQuestion();
        } else if (cmd == 2) {
            takeTest();
        } else if (cmd == 3) {
            break;
        } else {
            printf("Try again.\n");
        }
    }
    return 0;
}