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

COO_Matrix * add_COO_Matrix(COO_Matrix *matrix1, COO_Matrix *matrix2) {
    //make sure matrices arent empty
    if(!matrix1) {
        printf("Error: Matrix 1 is Null\n");
        return NULL;
    }
    if(!matrix2) {
        printf("Error: Matrix 2 is Null\n");
        return NULL;
    }
    //make sure matrices share same dimensions
    if(matrix1->rows != matrix2->rows || matrix1->columns != matrix2->columns) {
        printf("Error: Matrix dimensions don't match, Matrix1: %d x %d, Matrix2: %d x %d\n", matrix1->rows, matrix1->columns, matrix2->rows, matrix2->columns);
        return NULL;
    }
    //create temp storage to encompass max possible size of addition, which is the worst case where no elements overlap
    temp_entry *temp_matrix = (temp_entry*)malloc((matrix1->number_of_values + matrix2->number_of_values) * sizeof(temp_entry));

    if(!temp_matrix) {
        printf("Error: Unable to allocate memory for temp matrix\n");
        return NULL;
    }

    int temp_matrix_count = 0;

    for(int i = 0; i < matrix1->number_of_values; i++) {
        temp_matrix[temp_matrix_count].row_index = matrix1->row_indices[i];
        temp_matrix[temp_matrix_count].column_index = matrix1->column_indices[i];
        temp_matrix[temp_matrix_count].value = matrix1->values[i];
    }
    for(int i = 0; i < matrix2->number_of_values; i++) {
        temp_matrix[temp_matrix_count].row_index = matrix2->row_indices[i];
        temp_matrix[temp_matrix_count].column_index = matrix2->column_indices[i];
        temp_matrix[temp_matrix_count].value = matrix2->values[i];
    }

    //group duplicates with sorting
    qsort(temp_matrix, temp_matrix_count, sizeof(temp_entry), compare);

    //start count/i at 1 since the first value will always be there
    int temp_merged_count = 1;
    for(int i = 1; i < temp_merged_count; i++) {
        if(temp_matrix[i].row_index != temp_matrix[temp_merged_count-1].row_index || temp_matrix[i].column_index != temp_matrix[temp_merged_count-1].column_index) {
            temp_matrix[temp_merged_count] = temp_matrix[i];
            temp_merged_count++;
        }
        else {
            //when the indices are the same
            temp_matrix[temp_matrix_count-1].value += temp_matrix[i].value;
        }
    }

    //remove zero values
    const double zero_threshold = 1e-12;
    int temp_final_count = 0;
    for(int i = 0; i < temp_merged_count; i++) {
        if(fabs(temp_matrix[i].value) > zero_threshold) {
            temp_matrix[temp_final_count] = temp_matrix[i];
            temp_final_count++;
        }
    }

    //create final matrix
    COO_Matrix *sum = create_COO_Matrix(matrix1->rows, matrix1->columns, temp_final_count);
    if(!sum) {
        printf("Error: Unable to allocate memory for sum matrix\n");
        free(temp_matrix);
        return NULL;
    }

    //fill sum matrix
    for(int i = 0; i< temp_final_count; i++) {
        sum->row_indices[i] = temp_matrix[i].row_index;
        sum->column_indices[i] = temp_matrix[i].column_index;
        sum->values[i] = temp_matrix[i].value;
    }

    free(temp_matrix);
    return sum;
}

int compare(const temp_entry *entry1, const temp_entry *entry2){
    if(entry1->row_index != entry2->row_index) {
        return entry1->row_index - entry2->row_index;
    }

    return entry1->column_index - entry2->column_index;
}

