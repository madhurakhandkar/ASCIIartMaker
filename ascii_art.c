#include <stdio.h>
#include <string.h>
#include <ctype.h>

#define MAX_CHARS 128
#define MAX_HEIGHT 5
#define MAX_WIDTH 10

char font[26][MAX_HEIGHT][MAX_WIDTH];

void loadFont(const char *filename) {
    FILE *file = fopen(filename, "r");
    if (!file) {
        perror("Error opening font file");
        return;
    }

    char line[256];
    int chIndex = -1;
    int row = 0;

    while (fgets(line, sizeof(line), file)) {
        // Remove trailing \r or \n characters
        line[strcspn(line, "\r\n")] = '\0';

        // Skip lines that are fully empty
        if (strlen(line) == 0) {
            continue;
        }

        // If the line is a single letter (A–Z)
        if (strlen(line) == 1 && isalpha((unsigned char)line[0])) {
            chIndex = toupper((unsigned char)line[0]) - 'A';
            row = 0;
            continue;
        }

        // Store the font line
        if (chIndex >= 0 && row < MAX_HEIGHT) {
            snprintf(font[chIndex][row], MAX_WIDTH, "%s", line);
            row++;
        }
    }

    fclose(file);
}
int main() {
    loadFont("basic_font.txt");

    char text[100];
    printf("Enter text (A–Z): ");
    fgets(text, sizeof(text), stdin);
    text[strcspn(text, "\n")] = '\0';

    for (int line = 0; line < MAX_HEIGHT; line++) {
        for (int i = 0; i < strlen(text); i++) {
            char ch = toupper(text[i]);
            if (ch >= 'A' && ch <= 'Z') {
                printf("%s ", font[ch - 'A'][line]);
            } else {
                printf("       "); // space
            }
        }
        printf("\n");
    }

    return 0;
}
