/*
Name: Hong Kien Pham
Project 6: A command line text file splitter

*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE_FILENAME 64
#define READ_CHUNK_SIZE 30

int main(int argc, char *argv[]) {
    // Error 1: Incorrect number of arguments provided
    if (argc != 3) {
        printf("Usage: ./a.out <input filename> <output file size>\n");
        return 1;
    }

    // Error 2: The 2nd argument (number of lines) is not a positive integer
    int max_lines_per_chunk = atoi(argv[2]);
    if (max_lines_per_chunk <= 0) {
        printf("Error: 2nd argument must be a positive integer.\n");
        return 2;
    }

    FILE *input_fileP = fopen(argv[1], "r"); // input_file: Pointer to the original large file we want to read from.

    // Error 3: Unable to open the input file
    if (input_fileP == NULL) {
        printf("Error opening input file '%s'\n", argv[1]);
        return 3;
    }

    char buffer[READ_CHUNK_SIZE];
    char output_filename[MAX_SIZE_FILENAME]; // A string array to store the name of the current file being created
    FILE *output_fileP = NULL; // output_file: Pointer to the current smaller file we are writing data into. (NULL = not created yet)
    
    int chunk_index = 1; // Index for the name in smaller files
    int current_line_count = 0;

    // Read continuously until the end of the original file (EOF)
    while (fgets(buffer, READ_CHUNK_SIZE, input_fileP) != NULL) {
        
        // If the output file is not yet open, proceed to create a new file
        if (output_fileP == NULL) {
            sprintf(output_filename, "%d.chunk.txt", chunk_index);
            output_fileP = fopen(output_filename, "w"); // Open the file, and create the name for the file
            
            // Error 4: Unable to create the output file
            if (output_fileP == NULL) {
                printf("Error creating output file: %s\n", output_filename);
                fclose(input_fileP); // Close the original file before exiting
                return 4;
            }
        }

        // Write the newly read segment in the buffer to the output file
        fputs(buffer, output_fileP);

        // Search and check if the newly read segment contains a newline character '\n'
        if (strchr(buffer, '\n') != NULL) {
            current_line_count++; // Increment the line count when a line has ended
        }

        // If the current output file has reached the specified number of lines
        if (current_line_count == max_lines_per_chunk) {
            fclose(output_fileP);       // Close the current output file
            output_fileP = NULL;        // Set to NULL so the next loop iteration creates a new file
            current_line_count = 0;    // Reset the line counter to use again for the new file upcoming
            chunk_index++;        // Increment the file name index for the next time
        }
    }

    // After the loop finishes, close the last output file if it is still open
    if (output_fileP != NULL) {
        fclose(output_fileP);
    }

    // Close the original file
    fclose(input_fileP);

    return 0;
}