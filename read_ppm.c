#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>

int main(void)
{   
    /*
    Dieser Programmrahmen ist nur zur Hilfe gedacht, er kann gerne geändert werden.
    */

    char inputPPMPath[] = "beispiel.ppm";
    FILE *ppmFile = fopen(inputPPMPath, "r");

    if (ppmFile == NULL)
    {
        perror("Opening file failed: ");
        return 2;
    }

    /*
    You can read data from a file using fscanf.
    https://cplusplus.com/reference/cstdio/fscanf/

    Hint: fscanf can ignore whitespace characters like '\n' or ' ' if you specify a whitespace character in the format string.
    e.g. fscanf(file, "%d %d", ...) will read two integers separated by ANY whitespace character. Leading whitespace is ignored.
    */

    // Example: Read P3 magic string
    char p3[3];
    fscanf(ppmFile, "%s", p3);
    if (p3[0] != 'P' || p3[1] != '3' || p3[2] != '\0')
    {
        printf("Invalid file format. Expected P3, got %s", p3);
        return 3;
    }

    int width = 0;
    int height = 0;
    // TODO: Read width and height from file

    int valueRange;
    // TODO: Read value range from file. Optional: Make sure it is 255, abort and return 4 otherwise.

    /*
    TODO: Read pixel data
    */

    // Don't forget to close the file
    fclose(ppmFile);

    /*
    TODO: Print pixel data in specified format
    */

    return 0;
}