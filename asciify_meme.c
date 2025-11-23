
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
int main(int argc, char **argv)
{

    if (argc < 2)
    {
        printf("Too few arguments specified. Please provide a ppm file path.");
        return 1;
    }

    char *inputPPMPath = argv[1];
    FILE *ppmFile = fopen(inputPPMPath, "r");

    if (ppmFile == NULL)
    {
        perror("opening file failed: ");
        return 2;
    }


    char p3[3];
    if (fscanf(ppmFile, "%s", p3) != 1 || p3[0] != 'P' || p3[1] != '3' || p3[2] != '\0')
    {
        printf("invalid file: expextin p3 but getting %s", p3);
        fclose(ppmFile);
        return 3;
    }

    int width = 0;
    int height = 0;

    if (fscanf(ppmFile, "%d %d", &width, &height) != 2 || width <= 0 || height <= 0)
    {
        fprintf(stderr, "could not read img dimensions\n");
        fclose(ppmFile);
        return 3;
    }

    printf("widtth: %d, height: %d\n", width, height);

    int valueRange;

    if (fscanf(ppmFile, "%d", &valueRange) != 1)
    {
        fprintf(stderr, "could not read val range\n");
        fclose(ppmFile);
        return 3;
    }

    if (valueRange != 255)
    {
        fprintf(stderr, "Unexpected value range: %d (expected 255)\n", valueRange);
        fclose(ppmFile);
        return 4;
    }


    int totalPixels = width * height;
    unsigned char *pixels = malloc(totalPixels * 3 * sizeof(unsigned char));

    if (pixels == NULL)
    {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(ppmFile);
        return 5;
    }

    for (int i = 0; i < totalPixels; i++)
    {
        int red, green, blue;

        if (fscanf(ppmFile, "%d %d %d", &red, &green, &blue) != 3)
        {
            fprintf(stderr, "unexpected end of file @ pixel %d\n", i);
            free(pixels);
            fclose(ppmFile);
            return 5;
        }

        pixels[i * 3] = (unsigned char)red;
        pixels[i * 3 + 1] = (unsigned char)green;
        pixels[i * 3 + 2] = (unsigned char)blue;
    }

    fclose(ppmFile);

    FILE *outputFile = fopen("ascii_meme.txt", "w");

    if (outputFile == NULL)
    {
        perror("opening output file failed: ");
        free(pixels);
        return 6;
    }

    char asciiMap[10] = "@%#ox;:,. ";

    for (int row = 0; row < height; row++)
    {
        for (int col = 0; col < width; col++)
        {
            int pixelIndex = (row * width + col) * 3;
            unsigned char red = pixels[pixelIndex];
            unsigned char green = pixels[pixelIndex + 1];
            unsigned char blue = pixels[pixelIndex + 2];

            int brightness = (red + green + blue) / 3;

            int charIndex = (brightness * 10) / 256;

            fputc(asciiMap[charIndex], outputFile);
        }
        fputc('\n', outputFile);
    }

    free(pixels);

    fclose(outputFile);

    printf("tschüssi\n");
    return 0;
}
