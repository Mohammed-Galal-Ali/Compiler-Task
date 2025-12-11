#include <stdio.h>
#include <ctype.h>
#include <string.h>

void print_token(const char* type, const char* lexeme) {
    printf("<%s, %s>\n", type, lexeme);
}

int is_keyword(const char* s) {
    return (
        strcmp(s, "int") == 0 ||
        strcmp(s, "if") == 0 ||
        strcmp(s, "else") == 0 ||
        strcmp(s, "return") == 0 ||
        strcmp(s, "main") == 0
    );
}

int main() {
    char c;
    char buffer[256];
    int idx = 0;

    while ((c = getchar()) != EOF) {

        // Skip whitespace
        if (isspace(c)) continue;

        // Single-line comment //
        if (c == '/') {
            char next = getchar();
            if (next == '/') {
                while ((c = getchar()) != '\n' && c != EOF);
                continue;
            }
            // Multi-line comment /* */
            if (next == '*') {
                char prev = 0;
                while ((c = getchar()) != EOF) {
                    if (prev == '*' && c == '/') break;
                    prev = c;
                }
                continue;
            }
            ungetc(next, stdin);
        }

        // IDENTIFIER or KEYWORD
        if (isalpha(c) || c == '_') {
            idx = 0;
            buffer[idx++] = c;
            while (isalnum(c = getchar()) || c == '_') {
                buffer[idx++] = c;
            }
            buffer[idx] = '\0';
            ungetc(c, stdin);

            if (is_keyword(buffer))
                print_token("KEYWORD", buffer);
            else
                print_token("IDENTIFIER", buffer);

            continue;
        }

        // NUMBER
        if (isdigit(c)) {
            idx = 0;
            buffer[idx++] = c;
            int dot = 0;

            while (isdigit(c = getchar()) || (!dot && c == '.')) {
                if (c == '.') dot = 1;
                buffer[idx++] = c;
            }
            buffer[idx] = '\0';
            ungetc(c, stdin);

            print_token("NUMBER", buffer);
            continue;
        }

        // ==
        if (c == '=') {
            char next = getchar();
            if (next == '=') {
                print_token("SPECIAL CHARACTER", "==");
            } else {
                ungetc(next, stdin);
                print_token("SPECIAL CHARACTER", "=");
            }
            continue;
        }

        // Special symbol (one char)
        char lex[3] = {c, '\0', '\0'};
        print_token("SPECIAL CHARACTER", lex);
    }

    return 0;
}
