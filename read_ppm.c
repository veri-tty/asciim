#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <assert.h>
// hat das problem, dass bei zu vielen werten im ppm raster einfach die hintteren ignoriert werden, ist wahrscheilich nicht optimal, aber habe kein error handling für zu viele werte reingemacht, weil es ja immernoch für die vorderen klappt.
int main(void)
{

    char inputPPMPath[] = "beispiel_tricky.ppm";

    FILE *ppmFile = fopen(inputPPMPath, "r");

    if (ppmFile == NULL)
    {
        perror("Opening file failed: ");
        return 2;
    }

    char p3[3];
    fscanf(ppmFile, "%2s", p3);
    if (p3[0] != 'P' || p3[1] != '3' || p3[2] != '\0')
    {
        printf("invalides dateiformat. erwarte P3, habe %s", p3);
        fclose(ppmFile);
        return 3;
    }

    int width = 0;
    int height = 0;

    if (fscanf(ppmFile, "%d %d", &width, &height) != 2 || width <= 0 || height <= 0)
    {
        fprintf(stderr, "bild dimensionen nicht lesbar\n");
        fclose(ppmFile);
        return 3;
    }

    int valueRange;

    if (fscanf(ppmFile, "%d", &valueRange) != 1)
    {
        fprintf(stderr, "value range nicht lesbar\n");
        fclose(ppmFile);
        return 3;
    }

    if (valueRange != 255)
    {
        fprintf(stderr, "unerwartete value range: %d (erwarte genau 255)\n", valueRange);
        fclose(ppmFile);
        return 4;
    }

    for (int row = 0; row < height; ++row)
    {
        for (int col = 0; col < width; ++col)
        {
            int red = 0;
            int green = 0;
            int blue = 0;

            
            if (fscanf(ppmFile, "%d %d %d", &red, &green, &blue) != 3)
            {
                fprintf(stderr, "unerwartetes datei-ende bei pixel (%d,%d).\n", row, col);
                fclose(ppmFile);
                return 5;
            }

            printf("(%d %d %d)", red, green, blue);
            if (col < width - 1)
            {
                putchar(' ');
            }
        }
        putchar('\n');
    }

    fclose(ppmFile);

    return 0;
}
