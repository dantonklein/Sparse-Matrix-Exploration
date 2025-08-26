
typedef struct {
    int rows;
    int * row_indices;
    int columns;
    int * column_indices;
    int number_of_values;
    float * values;
} COO_Matrix;

COO_Matrix * create_COO_Matrix(int rows, int columns, int number_of_values);
void free_COO_Matrix(COO_Matrix *matrix);
void print_COO_Matrix(COO_Matrix *matrix, int matrix_num);
int read_Coo_Matrices_File(const char *filename, COO_Matrix **matrix1, COO_Matrix **matrix2);

