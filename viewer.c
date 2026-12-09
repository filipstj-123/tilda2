/*
 * viewer.c
 * Läser en RLE-komprimerad pgm-fil, skalar ner bilden och skriver ut den som ASCII-bild.
 * Användning: ./viewer filnamn.zip skalfaktor
 */
#include <stdio.h>
#include <stdlib.h>
#include "viewer.h"

int main(int argc, char *argv[])
{
    // kontrollerar kommandoradsargumenten
    if (argc != 3) {
        printf("Problem opening file! Correct usage: viewer filename scale\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Problem opening file! Correct usage: viewer filename scale\n");
        return 1;
    }
    printf("Opened %s successfully.\n", argv[1]);

    int scale = atoi(argv[2]);
    if (scale < 1) {
        printf("Error: scale must be a positive integer. Correct usage: viewer filename scale\n");
        fclose(fp);
        return 1;
    }
    printf("Scaling factor: %d\n", scale);

    // läser bredd, höjd och antal sekvenser
    int width, height, tuples;
    if (fscanf(fp, "%d %d %d", &width, &height, &tuples) != 3 || width < 1 || height < 1) {
        printf("Error: Invalid compressed file\n");
        fclose(fp);
        return 1;
    }
    printf("Image width: %d\n", width);
    printf("Image height: %d\n", height);

    // skalade bilden måste ha minst en rad och kolumn
    int sheight = height / scale;
    int swidth = width / scale;
    if (sheight < 1 || swidth < 1) {
        printf("Error: scale factor %d is too large for a %dx%d image\n", scale, width, height);
        fclose(fp);
        return 1;
    }

    // allokerar originalbilden och den nedskalade bilden
    printf("Allocating memory for a %dx%d array.\n", height, width);
    int **grey_value = arraycreate(height, width);
    printf("Allocating memory for a %dx%d array.\n", sheight, swidth);
    int **scaled_grey_value = arraycreate(sheight, swidth);

    // avkodar, skalar ner och skriver ut som ASCII
    decode(grey_value, height, width, tuples, fp);
    fclose(fp);
    scaleimage(grey_value, scaled_grey_value, height, width, scale);

    char ascii_set[11] = {' ', '.', ':', '-', '=', '+', '*', '#', '&', '%', '@'};
    printascii(scaled_grey_value, sheight, swidth, scale, ascii_set);

    // städar upp
    printf("Freeing memory\n");
    arrayfree(grey_value, height);
    grey_value = NULL;
    printf("Freeing memory\n");
    arrayfree(scaled_grey_value, sheight);
    scaled_grey_value = NULL;

    return 0;
}

// allokerar en height x width matris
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

// frigör matrisen: raderna först, sedan pekar-arrayen
void arrayfree(int **array, int height)
{
    for (int i = 0; i < height; i++) {
        free(array[i]);
        array[i] = NULL;
    }
    free(array);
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

// avkodar RLE-datan: varje tupel är (antal repetitioner, värde)
void decode(int **grey_value, int height, int width, int tuples, FILE *fp)
{
    int pos = 0;               // löpande pixelposition i bilden
    int total = height * width;

    for (int t = 0; t < tuples; t++) {
        int repetitions, value;
        if (fscanf(fp, "%d %d", &repetitions, &value) != 2) break;

        for (int k = 0; k < repetitions && pos < total; k++) {
            // omvandlar positionen till rad och kolumn
            grey_value[pos / width][pos % width] = value;
            pos++;
        }
    }
}

// skalar ner bilden genom att ta var scaling_factor:e pixel
void scaleimage(int **grey_value, int **scaled_grey_value, int height, int width, int scaling_factor)
{
    for (int i = 0; i < height / scaling_factor; i++) {
        for (int j = 0; j < width / scaling_factor; j++) {
            scaled_grey_value[i][j] = grey_value[i * scaling_factor][j * scaling_factor];
        }
    }
}

// skriver ut den skalade bilden som ASCII-tecken (11 klasser, 25 gråvärden per klass)
void printascii(int **scaled_grey_value, int height, int width, int scale, char ascii_set[])
{
    (void)scale; // skalfaktorn behövs inte här eftersom bilden redan är nedskalad
    for (int i = 0; i < height; i++) {
        for (int j = 0; j < width; j++) {
            int index = scaled_grey_value[i][j] / 25;
            if (index > 10) index = 10;
            if (index < 0) index = 0;
            printf("%c", ascii_set[index]);
        }
        printf("\n");
    }
}
