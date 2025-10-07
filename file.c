#include <stdio.h>
#include <string.h>
#include <ctype.h>

void toLowerCase(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = tolower(str[i]);
    }
}

int main() {
    FILE *file;
    char question[200], correctAnswer[50], userAnswer[50];
    int score = 0, total = 0;

    file = fopen("questions.txt", "r"); // open file in read mode
    if (file == NULL) {
        printf("Error: Could not open questions.txt\n");
        return 1;
    }

    printf("Welcome to the Animal Quiz Game!\n");
    printf("----------------------------------\n\n");

    // Read question + answer pairs
    while (fgets(question, sizeof(question), file) != NULL) {
        // Remove newline from question
        question[strcspn(question, "\n")] = '\0';

        // Read correct answer
        if (fgets(correctAnswer, sizeof(correctAnswer), file) == NULL) break;
        correctAnswer[strcspn(correctAnswer, "\n")] = '\0';

        // Convert correct answer to lowercase for fair checking
        toLowerCase(correctAnswer);

        // Ask user
        printf("%s ", question);
        scanf("%49s", userAnswer);
        toLowerCase(userAnswer);

        if (strcmp(userAnswer, correctAnswer) == 0) {
            printf("Correct!\n\n");
            score++;
        } else {
            printf("Incorrect! The correct answer was '%s'.\n\n", correctAnswer);
        }

        total++;

        // Skip blank line (between questions)
        fgets(question, sizeof(question), file);
    }

    fclose(file);

    printf("----------------------------------\n");
    printf("You scored %d out of %d!\n", score, total);

    if (score == total)
        printf("Perfect! You’re an animal expert!\n");
    else if (score >= total / 2)
        printf("Good job! You know quite a bit.\n");
    else
        printf("Keep learning — you’ll get there!\n");

    return 0;
}
