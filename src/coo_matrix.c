#include <coo_matrix.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

COO_Matrix * create_COO_Matrix(int rows, int columns, int number_of_values) {
    COO_Matrix *matrix = (COO_Matrix *)malloc(sizeof(COO_Matrix));
    if(!matrix) return NULL;

    matrix->rows = rows;
    matrix->row_indices = (int*)malloc(rows * sizeof(int));
    matrix->columns = columns;
    matrix->column_indices = (int*)malloc(columns * sizeof(int));
    matrix->number_of_values = number_of_values;
    matrix->values = (int*)malloc(number_of_values * sizeof(int));

    if(!(matrix->row_indices) || !(matrix->column_indices) || !(matrix->values)) {
        free(matrix->row_indices);
        free(matrix->column_indices);
        free(matrix->values);
        free(matrix);
        return NULL;
    }

    return matrix;
}