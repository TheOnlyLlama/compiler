#include <stdio.h>
#include <string.h>
#include <stdlib.h>

void file_validate(FILE *input_file, FILE *output_file);
void file_copy(FILE *input_file, FILE *output_file, char *contents, char *buffer);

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
    while (fgets(buffer, sizeof(buffer), input_file) != NULL) {
        strcat(contents, buffer);
    }

    fputs(contents, output_file);

    // Validate that the contents were written to the output file
    if (fputs(contents, output_file) == EOF) {
        fprintf(stderr, "Error: Could not write to output file\n");
        fclose(input_file);
        fclose(output_file);
        exit(1);
    }
}