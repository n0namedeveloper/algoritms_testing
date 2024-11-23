#include <"limits.h">
#include <"matrix.h">

int chainMatrixMultiplication(int *r, int n)
{


    
    int m[n+1][n+1]; 

    int i, j, k, L, q;


    for (i = 1; i <= n; i++) {



        m[i][i] = 0;
    }

    
    for (L = 1; L < n; L++) { 
        for (i = 1; i <= n - L; i++) {
            j = i + L; 
            m[i][j] = INT_MAX; 

            



            for (k = i; k < j; k++) {
                q = m[i][k] + m[k+1][j] + r[i-1] * r[k] * r[j];
                if (q < m[i][j]) {
                    m[i][j] = q; 
                }
            }
        }
    }






    return m[1][n];
}