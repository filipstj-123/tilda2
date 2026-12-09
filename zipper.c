/*
 * zipper.c
 * Komprimerar en pgm-bild (P2) med run-length encoding (RLE).
 * Användning: ./zipper bildfil.pgm
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "zipper.h"

int main(int argc, char *argv[])
{
    // kontrollerar att användaren angett ett filnamn
    if (argc != 2) {
        printf("Problem opening file! Correct usage: zipper filename\n");
        return 1;
    }

    // öppnar pgm-filen för läsning
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Problem opening file! Correct usage: zipper filename\n");
        return 1;
    }
    printf("Opened %s successfully.\n", argv[1]);

    // bygger namnet på den komprimerade filen: originalnamn + ".zip"
    char *outname = malloc(strlen(argv[1]) + strlen(".zip") + 1);
    if (outname == NULL) {
        fclose(fp);
        return 1;
    }
    strcpy(outname, argv[1]);
    strcat(outname, ".zip");

    FILE *fout = fopen(outname, "w");
    if (fout == NULL) {
        printf("Error: Could not create %s\n", outname);
        free(outname);
        fclose(fp);
        return 1;
    }
    printf("Created %s successfully.\n", outname);

    // läser bredd och höjd ur headern
    int width, height;
    if (!readheader(fp, &width, &height)) {
        printf("Error: Invalid pgm header\n");
        fclose(fp);
        fclose(fout);
        free(outname);
        return 1;
    }

    // allokerar och fyller arrayen med gråvärden
    printf("Allocating memory for a %dx%d array.\n", height, width);
    int **grey_value = arraycreate(height, width);
    arrayfill(grey_value, height, width, fp);
    fclose(fp);

    // komprimerar och skriver till filen (arraydisplay används bara vid felsökning)
    compress(grey_value, fout, height, width);
    fclose(fout);

    // städar upp
    printf("Freeing memory\n");
    arrayfree(grey_value, height);
    grey_value = NULL;
    free(outname);
    outname = NULL;

    return 0;
}

// läser headern: hoppar över magic number, kommentarer och maxvärde, returnerar 1 om det gick bra
int readheader(FILE *fp, int *width, int *height)
{
    char magic[3];
    int maxval;

    if (fscanf(fp, "%2s", magic) != 1 || strcmp(magic, "P2") != 0) {
        return 0;
    }

    // hoppar över eventuella kommentarsrader (börjar med #)
    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '#') {
            while ((c = fgetc(fp)) != EOF && c != '\n') { }
        } else if (c != ' ' && c != '\n' && c != '\r' && c != '\t') {
            ungetc(c, fp);
            break;
        }
    }

    if (fscanf(fp, "%d %d", width, height) != 2) return 0;
    if (fscanf(fp, "%d", &maxval) != 1) return 0;
    return (*width > 0 && *height > 0);
}

// allokerar en height x width matris: först pekar-arrayen, sedan varje rad
int** arraycreate(int height, int width)
{
    int **arr = malloc(height * sizeof(int *));
    if (arr == NULL) exit(1);
    for (int i = 0; i < height; i++) {
        arr[i] = malloc(width * sizeof(int));
        if (arr[i] == NULL) exit(1);
    }
    return arr;
}

// frigör matrisen i omvänd ordning: raderna först, sedan pekar-arrayen
void arrayfree(int **array, int height)
{
    for (int i = 0; i < height; i++) {
        free(array[i]);
        array[i] = NULL;
    }
    free(array);
}

// fyller matrisen med gråvärden från filen
void arrayfill(int **grey_value, int height, int width, FILE *fp)
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (fscanf(fp, "%d", &grey_value[i][j]) != 1) {
                grey_value[i][j] = 0; // saknas data fylls resten med 0
            }
        }
    }
}

// skriver ut matrisen (endast för felsökning)
void arraydisplay(int **grey_value, int height, int width)
{
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            printf("%d ", grey_value[i][j]);
        }
        printf("\n");
    }
}

// räknar antalet RLE-sekvenser (första körningen, bara räkning)
int countsequences(int **grey_value, int height, int width)
{
    int value = grey_value[0][0];
    int total = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (grey_value[i][j] != value) {
                total++;
                value = grey_value[i][j];
            }
        }
    }
    return total + 1; // den sista sekvensen avslutas aldrig av ett värdebyte
}

// komprimerar matrisen med RLE och skriver till fout
void compress(int **grey_value, FILE *fout, int height, int width)
{
    // header: bredd, höjd och antal sekvenser
    int total = countsequences(grey_value, height, width);
    fprintf(fout, "%d\n%d\n%d\n", width, height, total);

    int value = grey_value[0][0];
    int counter = 0;

    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            if (grey_value[i][j] == value) {
                counter++;
            } else {
                fprintf(fout, "%d %d ", counter, value);
                counter = 1;
                value = grey_value[i][j];
            }
        }
    }
    // skriver den sista sekvensen
    fprintf(fout, "%d %d\n", counter, value);
}
