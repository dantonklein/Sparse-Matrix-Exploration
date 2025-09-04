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
    matrix->values = (double*)malloc(number_of_values * sizeof(double));

    if(!(matrix->row_indices) || !(matrix->column_indices) || !(matrix->values)) {
        free(matrix->row_indices);
        free(matrix->column_indices);
        free(matrix->values);
        free(matrix);
        return NULL;
    }

    return matrix;
}

void free_COO_Matrix(COO_Matrix *matrix) {
    if(matrix) {
        free(matrix->row_indices);
        free(matrix->column_indices);
        free(matrix->values);
        free(matrix);
    }
}

void print_COO_Matrix(COO_Matrix *matrix, int matrix_num) {
    if(matrix == NULL) {
        printf("Matrix %d is NULL\n", matrix_num);
        return;
    }
    printf("Matrix %d:", matrix_num);
    printf("Rows: %d Columns: %d Non-Zero Elements: %d\n", matrix->rows, matrix->columns, matrix->number_of_values);
    for(int i = 0; i < matrix->number_of_values; i++) {
        printf("%d %d %.2f\n", matrix->row_indices[i], matrix->column_indices[i],  matrix->values[i]);
    }
    printf("\n");
}

int read_Coo_Matrices_File(const char *filename, COO_Matrix **matrix1, COO_Matrix **matrix2) {
    FILE *file = fopen(filename, "r");
    if(file == NULL) {
        printf("Error: Can't open file '%s'\n", filename);
        return -1;
    }
    int rows1, rows2, columns1, columns2, number_of_values1, number_of_values2;

    //read dimensions for matrix 1
    if(fscanf(file, "%d %d %d", &rows1, &columns1, &number_of_values1 ) != 3) {
        printf("Error: Incorrect format for first matrix information\n");
        fclose(file);
        return -1;
    }

    //create matrix 1
    *matrix1 = create_COO_Matrix(rows1, columns1, number_of_values1);
    if (*matrix1 == NULL){
        printf("Error: Unable to allocate memory for matrix 1\n");
        fclose(file);
        return -1;
    }

    //read values for matrix 1
    for(int i = 0; i < number_of_values1; i++) {
        if(fscanf(file, "%d %d %lf", &(*matrix1)->row_indices[i], &(*matrix1)->column_indices[i], &(*matrix1)->values[i])) {
            printf("Error: Incorrect format for first matrix data at line %d\n", i);
            free_COO_Matrix(*matrix1);
            fclose(file);
            return -1;
        }
    }

    //read dimensions for matrix 2
    if(fscanf(file, "%d %d %d", &rows2, &columns2, &number_of_values2 ) != 3) {
        printf("Error: Incorrect format for second matrix information\n");
        free_COO_Matrix(*matrix1);
        fclose(file);
        return -1;
    }
    //create matrix 2
    *matrix2 = create_COO_Matrix(rows2, columns2, number_of_values2);
    if (*matrix2 == NULL){
        printf("Error: Unable to allocate memory for matrix 2\n");
        free_COO_Matrix(*matrix1);
        fclose(file);
        return -1;
    }
    //read values for matrix 2
    for(int i = 0; i < number_of_values2; i++) {
        if(fscanf(file, "%d %d %lf", &(*matrix2)->row_indices[i], &(*matrix2)->column_indices[i], &(*matrix2)->values[i])) {
            printf("Error: Incorrect format for second matrix data at line %d\n", i);
            free_COO_Matrix(*matrix1);
            free_COO_Matrix(*matrix2);
            fclose(file);
            return -1;
        }
    }

    fclose(file);
    return 0;
}