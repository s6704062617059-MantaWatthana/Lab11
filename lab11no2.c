#include <stdio.h>
#include <stdlib.h>

#define N 10
#define EXAM 3

typedef struct {
    char name[100];
    float score[EXAM];
} Student;

int main() {

    FILE *fp;
    Student std[N];
    int i, j;
    float total, avg;

    fp = fopen("./lab11/no2/std10.dat", "wb");

    if(fp == NULL) {
        printf("Cannot create file.\n");
        return 1;
    }

    for(i = 0; i < N; i++) {

        printf("Student %d name: ", i+1);
        scanf("%s", std[i].name);

        for(j = 0; j < EXAM; j++) {
            printf("Exam %d score: ", j+1);
            scanf("%f", &std[i].score[j]);
        }
    }

    fwrite(std, sizeof(Student), N, fp);
    fclose(fp);

    fp = fopen("./lab11/no2/std10.dat", "rb");

    if(fp == NULL) {
        printf("Cannot read file.\n");
        return 1;
    }

    fread(std, sizeof(Student), N, fp);
    fclose(fp);

    printf("\n===== Result =====\n");

    for(i = 0; i < N; i++) {

        total = 0;

        for(j = 0; j < EXAM; j++) {
            total += std[i].score[j];
        }

        avg = total / EXAM;

        printf("\nName: %s\n", std[i].name);
        printf("Total Score: %.2f\n", total);
        printf("Average Score: %.2f\n", avg);

        for(j = 0; j < EXAM; j++) {
            if(std[i].score[j] < 10) {
                printf("Exam %d ต่ำกว่า 10 คะแนน ได้ %.2f\n", j+1, std[i].score[j]);
            }
        }
    }

    return 0;
}
