#include <stdio.h>
#define MAX 50

struct Sparse
{
    int row;
    int col;
    int value;
};

void readSparse(struct Sparse a[], int *n, int *rows, int *cols)
{
    int i, j, x;

    printf("Enter number of rows and columns: ");
    scanf("%d %d", rows, cols);

    printf("Enter matrix elements:\n");
    *n = 0;
    for (i = 0; i < *rows; i++)
    {
        for (j = 0; j < *cols; j++)
        {
            scanf("%d", &x);
            if (x != 0)
            {
                a[*n].row = i;
                a[*n].col = j;
                a[*n].value = x;
                (*n)++;
            }
        }
    }
}

void display(struct Sparse a[], int n)
{
    int i;
    if (n == 0)
    {
        printf("\nAll elements are zero.\n");
        return;
    }

    printf("\nRow\tColumn\tValue\n");
    for (i = 0; i < n; i++)
        printf("%d\t%d\t%d\n", a[i].row, a[i].col, a[i].value);
}

void add(struct Sparse a[], int n1, int r1, int c1,
         struct Sparse b[], int n2, int r2, int c2)
{
    struct Sparse c[MAX];
    int i = 0, j = 0, k = 0;

    if (r1 != r2 || c1 != c2)
    {
        printf("\nAddition not possible: Matrix dimensions do not match.\n");
        return;
    }

    while (i < n1 && j < n2)
    {
        if (a[i].row == b[j].row && a[i].col == b[j].col)
        {
            int sum = a[i].value + b[j].value;
            if (sum != 0)
            {
                c[k].row = a[i].row;
                c[k].col = a[i].col;
                c[k].value = sum;
                k++;
            }
            i++;
            j++;
        }
        else if (a[i].row < b[j].row ||
                (a[i].row == b[j].row && a[i].col < b[j].col))
        {
            c[k++] = a[i++];
        }
        else
        {
            c[k++] = b[j++];
        }
    }

    while (i < n1)
        c[k++] = a[i++];

    while (j < n2)
        c[k++] = b[j++];

    printf("\nAddition of Sparse Matrices:");
    display(c, k);
}

void transpose(struct Sparse a[], int n, int cols)
{
    struct Sparse t[MAX];
    int i, j, k = 0;

    for (i = 0; i < cols; i++)
    {
        for (j = 0; j < n; j++)
        {
            if (a[j].col == i)
            {
                t[k].row = a[j].col;
                t[k].col = a[j].row;
                t[k].value = a[j].value;
                k++;
            }
        }
    }

    printf("\nTranspose of First Sparse Matrix:");
    display(t, k);
}

int main()
{
    struct Sparse a[MAX], b[MAX];
    int n1, n2, r1, c1, r2, c2;

    printf("Enter first sparse matrix\n");
    readSparse(a, &n1, &r1, &c1);

    printf("\nEnter second sparse matrix\n");
    readSparse(b, &n2, &r2, &c2);

    printf("\nFirst Sparse Matrix:");
    display(a, n1);

    printf("\nSecond Sparse Matrix:");
    display(b, n2);

    add(a, n1, r1, c1, b, n2, r2, c2);
    transpose(a, n1, c1);

    return 0;
}