/*
 * viewer.h
 */
#ifndef VIEWER_H
#define VIEWER_H

#include <stdio.h>

// funktionsprototyper
int** arraycreate(int height, int width);
void arrayfree(int **array, int height);
void arraydisplay(int **grey_value, int height, int width);
void decode(int **grey_value, int height, int width, int tuples, FILE *fp);
void scaleimage(int **grey_value, int **scaled_grey_value, int height, int width, int scaling_factor);
void printascii(int **scaled_grey_value, int height, int width, int scale, char ascii_set[]);

#endif
