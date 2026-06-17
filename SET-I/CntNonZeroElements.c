#include <stdio.h>
#include <stdlib.h>

#define MAX 100000

// Structure to represent a non-zero element in the sparse matrix
typedef struct
{
    int row;
    int col;
    int value;
} matrix;

// Function to read the sparse matrix from the user
void readSparse(matrix mat[])
{
    int rows, cols, n;

    printf("Enter total rows, total columns and total number of inputs: ");
    scanf("%d %d %d", &rows, &cols, &n);

    mat[0].row = rows;
    mat[0].col = cols;
    mat[0].value = 0; // actual non-zero count

    for (int i = 0; i < n; i++)
    {
        int r, c, v;
        scanf("%d %d %d", &r, &c, &v);

        int found = -1;

        // Check whether this (row,col) already exists
        for (int j = 1; j <= mat[0].value; j++)
        {
            if (mat[j].row == r && mat[j].col == c)
            {
                found = j;
                break;
            }
        }

        if (found != -1)
        {
            // Position already exists

            if (v == 0)
            {
                // Remove the entry completely
                for (int k = found; k < mat[0].value; k++)
                    mat[k] = mat[k + 1];

                mat[0].value--;
            }
            else
            {
                // Override old value
                mat[found].value = v;
            }
        }
        else
        {
            // New position

            if (v != 0)
            {
                mat[0].value++;
                mat[mat[0].value].row = r;
                mat[mat[0].value].col = c;
                mat[mat[0].value].value = v;
            }
        }
    }

    if (mat[0].value >= rows * cols / 2)
    {
        printf("This is not a sparse matrix\n");
        exit(1);
    }
}

// Function to count and print the number of non-zero elements in each row
void countNonZeroPerRow(matrix mat[])
{
    int totalRows = mat[0].row;
    int totalNonZero = mat[0].value;

    // Array to store the frequency of non-zero elements per row.
    // Initialized to 0. We assume the number of rows won't exceed MAX.
    int rowCount[MAX] = {0};

    // Iterate exclusively through the non-zero elements
    for (int i = 1; i <= totalNonZero; i++)
    {
        int currentRow = mat[i].row;

        // Safety check to prevent out-of-bounds memory access
        // in case of invalid user input
        if (currentRow >= 0 && currentRow < totalRows)
        {
            rowCount[currentRow]++;
        }
        else
        {
            printf("Warning: Element at index %d has an invalid row %d.\n", i, currentRow);
        }
    }

    // Print the final counts for each row
    printf("\nRow Index\tNon-Zero Elements\n");
    printf("---------------------------------\n");
    for (int r = 0; r < totalRows; r++)
    {
        printf("%d\t\t%d\n", r, rowCount[r]);
    }
}

int main()
{
    matrix mat[MAX];

    printf("=== Count Non-Zero Elements Per Row ===\n");

    // Read the sparse matrix
    readSparse(mat);

    // Calculate and display the row-wise counts
    countNonZeroPerRow(mat);

    return 0;
}