#include "matrix.h"


void Complement( double** pTabO, double** pTabI, int nRow, int nCol, int nDim );
void ComplMatrix( double** pTabD, double** pTab, int nDim );

int CreateMatrix( double*** pTab, int nDim )
{
    if( nDim <=0 ) return 0;
    *pTab = (double**)calloc( nDim, sizeof(double*) );
    if( !*pTab ) return 0;
    for( int i = 0; i < nDim; i++ )
    {
        (*pTab)[i] = (double*)calloc( nDim, sizeof(double) );
        if( !(*pTab)[i] ) return 0;
    }
    return 1;
}

void DeleteMatrix( double*** pTab, int nDim )
{
    if( !pTab || !(*pTab) || nDim < 1 )
    {
        printf("Deletion ERROR\n");
        return;
    }
    for( int i= 0; i < nDim; i++ )
        free( (*pTab)[i] );
    free( *pTab );
    *pTab = NULL;
}

void TransMatrix( double** pTab, int nDim )
{
    if( !pTab || !*pTab || nDim < 2 )
    {
        printf("Transpositioning ERROR\n");
        return;
    }
    for( int i = 0; i < nDim - 1; i++ )
        for( int j = i+1; j < nDim; j++ )
        {
            double temp = pTab[i][j];
            pTab[i][j] = pTab[j][i];
            pTab[j][i] = temp;
        }
} 

void InverseMatrix( double** pInv, double** pTab, int nDim, double det )
{
    if( !pTab || !*pTab || !pInv || !*pInv || nDim < 2 ) //nie mozna doubla porownywanc do 0// done
    {
        printf("Inversion ERROR\n");
        return;
    }
    ComplMatrix( pInv, pTab, nDim );
    TransMatrix( pInv, nDim );
    for( int i = 0; i < nDim; i++ )
    {
        double* v = *pInv++;
        for( int j = 0; j < nDim; j++ )
            *v++ = *v / det;
    }
}

double Det( double** pTab, int nDim )
{
    if( !pTab || nDim<1 )
        return 0;
    if( nDim == 1 )
        return **pTab;
    if( nDim == 2 )
        return **pTab*pTab[1][1]-pTab[1][0]*pTab[0][1];
    double** temp = NULL;
    if( !CreateMatrix(&temp, nDim - 1) )
    {
        printf( "Matrix creation ERROR\n" );
        return 0;
    }
    // nie spraqwdzone  - komunik i ret 0

    double det = 0;
    int sgn = -1;

    for( int j = 0; j < nDim; j++ )
    {
        Complement( temp, pTab, 1, j, nDim );
        det +=pTab[1][j]*sgn*Det( temp, nDim-1 );
        sgn = -sgn;
    }
    DeleteMatrix( &temp, nDim-1 );
    return det;
}

void PrintMatrix( double** pTab, int nDim )
{
    if( !pTab || nDim < 1 )
    {
        printf("Printing ERROR\n");
        return;
    }
    for( int i = 0; i < nDim; i++ )
    {
        double* v = *pTab++;
        for( int j = 0; j < nDim; j++ )
        {
            if( *v > -10e-10 && *v < 10e-10 )
                *v = 0;
            printf("%5.1lf  ", *v++);
            if( j == nDim - 1 )
                printf("\n");
        }
    }
    printf("\n");
}

void Complement( double** pTabO, double** pTabI, int nRow, int nCol, int nDim )
{
    if( !pTabO || !pTabI || nDim<=1 || nRow <0 || nRow>nDim || nCol<0 || nCol>nDim )
    {
        printf("Complementation ERROR\n");
        return;
    }
    int row=0;
    for( int i = 0; i < nDim; i++ )
    {
        int col=0;
        if( i == nRow )
            continue;
        for( int j = 0; j < nDim; j++ )
        {
            if( j == nCol )
                continue;
            pTabO[row][col] = pTabI[i][j];
            col++;
        }
        row++;
    }
}

void ComplMatrix( double** pTabD, double** pTab, int nDim )
{
    if( !pTab || !*pTab || !pTabD || !*pTabD || nDim < 2 )
    {
        printf( "Complement Matrix ERROR\n" );
        return;
    }
    double** temp = NULL;
    ;
    if( !CreateMatrix(&temp, nDim - 1) )
    {
        printf( "Matrix creation ERROR\n" );
        return;
    }

    for( int i = 0; i < nDim; i++ )
    {
        int sgn = ( i%2 )? -1:1;
        for( int j = 0; j < nDim; j++ )
        {
            Complement( temp, pTab, i, j, nDim );
            pTabD[i][j] = sgn*Det( temp, nDim-1 );
            sgn=-sgn;
        }
    }
    DeleteMatrix( &temp, nDim-1 );
}