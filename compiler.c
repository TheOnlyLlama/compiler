#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>
#include <sys/stat.h>

void file_validate(FILE *input_file, FILE *output_file);
void file_copy(FILE *input_file, FILE *output_file, char *contents, char *buffer);

typedef enum {
    TK_IDENT, TK_INT, TK_FLOAT, TK_CHAR, TK_STRING,
    TK_FSTR_START, TK_FSTR_TEXT, TK_FSTR_END,

    TK_IF, TK_ELSE, TK_WHILE, TK_FOR, TK_IN, TK_BREAK, TK_CONTINUE, TK_RETURN,
    TK_FUNC, TK_STRUCT, TK_PACKED,
    TK_CONST, TK_VOLATILE, TK_ATOMIC, TK_ALIGN, TK_NAKED, TK_IMPORT,
    TK_EXTERN, TK_ASM, TK_UNCHECKED,
    TK_ERROR, TK_CATCH,
    TK_TRUE, TK_FALSE, TK_AS,

    TK_PLUS, TK_MINUS, TK_STAR, TK_SLASH, TK_PERCENT,           // + - * / %
    TK_PLUS_WRAP, TK_MINUS_WRAP, TK_STAR_WRAP,                  // +% -% *%
    TK_EQ, TK_NE, TK_LT, TK_LE, TK_GT, TK_GE,                   // == != < <= > >=
    TK_ANDAND, TK_OROR, TK_BANG,                                // && || !
    TK_AMP, TK_PIPE, TK_CARET, TK_TILDE, TK_SHL, TK_SHR,        // & | ^ ~ << >>

    TK_LPAREN, TK_RPAREN, TK_LBRACE, TK_RBRACE, TK_LBRACKET, TK_RBRACKET,  // ( ) { } [ ]
    TK_COMMA, TK_SEMI, TK_COLON, TK_DOT, TK_DOTDOT, TK_ASSIGN, TK_QUESTION, TK_AT, // , ; : . .. = ? @

    TK_DIRECTIVE, TK_EOF,
    TK_COUNT
} TokKind;


typedef struct {
    TokKind kind;
    const char *start;
    size_t length;
} Token;

int main(int argc, char *argv[]) {
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <input_file>\n", argv[0]);
        exit(1);
    }


    // Variable Declarations 
    char contents[1000] = "";
    char buffer[100];
    FILE *input_file = fopen(argv[1], "r");
    FILE *output_file = fopen("output.txt", "w");        

    //
    file_validate(input_file, output_file);

    // Get the input file's size
    struct stat st;
    if (fstat(fileno(input_file), &st) != 0) {
        perror("fstat");
        exit(1);
    }

    // Fetch the contents of the input file and write to the output file
    file_copy(input_file, output_file, contents, buffer);

    fclose(input_file);
    fclose(output_file);
    return 0;   
}

void file_validate(FILE *input_file, FILE *output_file) {
    if (input_file == NULL) {
        fprintf(stderr, "Error: Could not open file %s\n", input_file);
        exit(1);
    }
    
    printf("Successfully opened file: %s\n", input_file);
    
    if (output_file == NULL) {
        fprintf(stderr, "Error: Could not create output file\n");
        fclose(input_file);
        exit(1);
    }

    printf("Successfully created output file: output.txt\n");
}

void file_copy(FILE *input_file, FILE *output_file, char *contents, char *buffer) {
    while (fgets(buffer, 100, input_file) != NULL) {
        strcat(contents, buffer);
    }

    // Validate that the contents were written to the output file
    if (fputs(contents, output_file) == EOF) {
        fprintf(stderr, "Error: Could not write to output file\n");
        fclose(input_file);
        fclose(output_file);
        exit(1);
    }
}

Token *tokenize(const char *source) {
    // Tokenization logic 
    for (int i = 0; source[i] != '\0'; i++) {
        if (isalpha(source[i])) {
            // Handle identifiers
            if (source[i] == 'r' && source[i + 1] == 'e' && source[i + 2] == 't' && source[i + 3] == 'u' && source[i + 4] == 'r' && source[i + 5] == 'n') {
                // Create and return a token for the return keyword
            } else if (source[i] == 'i' && source[i + 1] == 'f') {
                // Create and return a token for the if keyword
            } else if (source[i] == 'e' && source[i + 1] == 'l' && source[i + 2] == 's' && source[i + 3] == 'e') {
                // Create and return a token for the else keyword
            } else if (source[i] == 'w' && source[i + 1] == 'h' && source[i + 2] == 'i' && source[i + 3] == 'l' && source[i + 4] == 'e') {
                // Create and return a token for the while keyword  
            } else if (source[i] == 'f' && source[i + 1] == 'o' && source[i + 2] == 'r') {
                // Create and return a token for the for keyword
            } else if (source[i] == 'b' && source[i + 1] == 'r' && source[i + 2] == 'e' && source[i + 3] == 'a' && source[i + 4] == 'k') {
                // Create and return a token for the break keyword
            } else if (source[i] == 'c' && source[i + 1] == 'o' && source[i + 2] == 'n' && source[i + 3] == 't' && source[i + 4] == 'i' && source[i + 5] == 'n' && source[i + 6] == 'u' && source[i + 7] == 'e') {
                // Create and return a token for the continue keyword
            } else if (source[i] == 't' && source[i + 1] == 'r' && source[i + 2] == 'u' && source[i + 3] == 'e') {
                // Create and return a token for the true keyword
            } else if (source[i] == 'f' && source[i + 1] == 'a' && source[i + 2] == 'l' && source[i + 3] == 's' && source[i + 4] == 'e') {
                // Create and return a token for the false keyword
            } else {
                // Handle other identifiers
            }
        } else if (isdigit(source[i])) {
            // Handle numbers
        } else if (isspace(source[i])) {
            // Skip whitespace
        } else {
            // Handle other characters
        }
    }
    
    return NULL;
}