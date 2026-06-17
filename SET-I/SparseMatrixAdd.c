#include <stdio.h>
#include <stdlib.h>

typedef struct
{
    int row;
    int col;
    int value;
} matrix;

// Function to read the sparse matrix from the user
void readSparse(matrix mat[], int matrixNumber)
{
    printf("\n--- Matrix %d ---\n", matrixNumber);
    printf("Enter total rows, total columns and total number of non-zero elements: ");
    scanf("%d %d %d", &mat[0].row, &mat[0].col, &mat[0].value);

    if (mat[0].value >= mat[0].row * mat[0].col / 2)
    {
        printf("Matrix %d is not a sparse matrix", matrixNumber);
        exit(1);
    }

    int nonZero = mat[0].value;

    if (nonZero > 0)
    {
        printf("Enter the %d elements in (Row Column Value) fashion :\n", nonZero);
        for (int i = 1; i <= nonZero; i++)
        {
            scanf("%d %d %d", &mat[i].row, &mat[i].col, &mat[i].value);
        }
    }
}

// Function to print the sparse matrix in triplet format
void printSparse(matrix mat[])
{
    int nonZero = mat[0].value;
    printf("Row\tCol\tValue\n");
    printf("---------------------\n");
    for (int i = 1; i <= nonZero; i++)
    {
        printf("%d\t%d\t%d\n", mat[i].row, mat[i].col, mat[i].value);
    }
    printf("\n");
}

// Function to add two sparse matrices
void addSparse(matrix mat1[], matrix mat2[], matrix result[])
{
    // Check if dimensions of the two matrices match
    if (mat1[0].row != mat2[0].row || mat1[0].col != mat2[0].col)
    {
        printf("\nError: Matrix dimensions must match for addition. Addition aborted.\n");
        result[0].value = 0; // Set result to empty
        return;
    }
    // Set the dimensions for the result matrix
    result[0].row = mat1[0].row;
    result[0].col = mat1[0].col;

    int i = 1, j = 1, k = 1;
    int nonZero1 = mat1[0].value;
    int nonZero2 = mat2[0].value;
    // Traverse both matrices
    while (i <= nonZero1 && j <= nonZero2)
    {
        if (mat1[i].row < mat2[j].row || (mat1[i].row == mat2[j].row && mat1[i].col < mat2[j].col))
        {
            result[k++] = mat1[i++];
        }
        else if (mat1[i].row > mat2[j].row || (mat1[i].row == mat2[j].row && mat1[i].col > mat2[j].col))
        {
            result[k++] = mat2[j++];
        }
        else
        {
            int sum = mat1[i].value + mat2[j].value;
            if (sum != 0)
            {
                result[k].row = mat1[i].row;
                result[k].col = mat1[i].col;
                result[k].value = sum;
                k++;
            }
            i++;
            j++;
        }
    }
    // Copy remaining elements
    while (i <= nonZero1)
    {
        result[k++] = mat1[i++];
    }
    while (j <= nonZero2)
    {
        result[k++] = mat2[j++];
    }

    // Update total non-zero elements in the result matrix
    result[0].value = k - 1;
}

// Function to print the sparse matrix as a normal 2D matrix
void printAsNormalMatrix(matrix mat[])
{
    int totalRows = mat[0].row;
    int totalCols = mat[0].col;
    int totalNonZero = mat[0].value;

    int k = 1; // Index to track the non-zero elements in the triplet array

    for (int r = 0; r < totalRows; r++)
    {
        for (int c = 0; c < totalCols; c++)
        {
            // If the current grid position matches the triplet's row and column
            if (k <= totalNonZero && mat[k].row == r && mat[k].col == c)
            {
                printf("%d\t", mat[k].value);
                k++; // Move to the next non-zero element
            }
            else
            {
                // Otherwise, it's a zero
                printf("0\t");
            }
        }
        printf("\n"); // New line after each row
    }
}

int main()
{
    matrix mat1[10000], mat2[10000], result[100000];

    printf("=== Sparse Matrix Addition ===\n");

    // Read the two matrices
    readSparse(mat1, 1);
    readSparse(mat2, 2);

    printf("\n--- Sparse Matrix 1 ---\n");
    printSparse(mat1);

    printf("--- Sparse Matrix 2 ---\n");
    printSparse(mat2);

    // Add them and store in result
    addSparse(mat1, mat2, result);

    // Only print the result if the addition was successful (dimensions matched)
    if (result[0].value >= 0 && mat1[0].row == mat2[0].row && mat1[0].col == mat2[0].col)
    {
        printf("--- Resultant Matrix ---\n");
        printSparse(result);
    }

    return 0;
}