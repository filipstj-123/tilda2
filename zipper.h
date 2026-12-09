/*
 * zipper.h
 */
#ifndef ZIPPER_H
#define ZIPPER_H

#include <stdio.h>

// funktionsprototyper
int** arraycreate(int height, int width);
void arrayfree(int **array, int height);
void arrayfill(int **grey_value, int height, int width, FILE *fp);
void arraydisplay(int **grey_value, int height, int width);
int readheader(FILE *fp, int *width, int *height);
int countsequences(int **grey_value, int height, int width);
void compress(int **grey_value, FILE *fout, int height, int width);

#endif
