#include "matrix.h"
#include <math.h>

#define PARAMNO 3
#define DEBUG
#define ZERO 10e-10
void ReadData( FILE* fin, double** pTab, int nDim );

int main( int argc, char* argv[] )
{
    if( argc != PARAMNO )
    {
        printf( "Usage: %s <input_file>\n", argv[0] );///!!!!
        return 1;
    }
    FILE* fin = NULL;
    if( (fin = fopen(argv[2], "r") ) == NULL)
    {
        printf("Error open input file %s\n", argv[2] );
        return 2;
    }
    int nDim = 0;
    fscanf( fin, "%d", &nDim );
#ifdef DEBUG
    printf("Wczytany wymiar macierzy: %d\n", nDim );
#endif
    double** pTab = NULL;
    if( !CreateMatrix( &pTab, nDim ) )
    {
        printf("\nMatrix creation ERROR\n");
        return 3;
    }
    ReadData( fin, pTab, nDim );
#ifdef DEBUG
    printf("\nWczytana macierz:\n");
    PrintMatrix( pTab, nDim );
#endif
    //??????????det
    double det = Det( pTab, nDim );
    if( fabs(det) <= ZERO )
    {
        printf( "Macierz jest osobliwa\n" );
        return 4;
    }
#ifdef DEBUG
    printf("Wyznacznik macierzy:%.1lf\n", det );
#endif
    double** pTab2 = NULL;
    if( !CreateMatrix( &pTab2, nDim ) )
    {
        printf("\nMatrix creation ERROR\n");
        return 5;
    }
    InverseMatrix( pTab2, pTab, nDim, det );
    printf("\nMacierz odwrotna:\n");
    PrintMatrix( pTab2, nDim );
    DeleteMatrix( &pTab, nDim );
    DeleteMatrix( &pTab2, nDim );
    fclose( fin );
    fin = NULL;
    return 0;
}
void ReadData( FILE* fin, double** pTab, int nDim ) 
{
    for( int i = 0; i < nDim; i++ )
    {
        double* v = *pTab++;
        for( int j = 0; j < nDim; j++ )
            fscanf( fin, "%lf", v++ );
    }
}