#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main(int argc, char *argv[])
{
    int rank, num_procs;
    int N;
    int i;

    double numero;
    double suma_local = 0.0;
    double suma_total = 0.0;
    double promedio = 0.0;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    MPI_Comm_size(MPI_COMM_WORLD, &num_procs);

    if(rank == 0)
    {
        printf("Cantidad de numeros por proceso: ");
        scanf("%d",&N);
    }

    MPI_Bcast(&N,1,MPI_INT,0,MPI_COMM_WORLD);

    srand(time(NULL)+rank);

    for(i=0;i<N;i++)
    {
        numero = rand()%100;

        suma_local += numero;
    }

    printf("Proceso %d -> Suma local = %.2f\n",rank,suma_local);

    MPI_Reduce(&suma_local,
               &suma_total,
               1,
               MPI_DOUBLE,
               MPI_SUM,
               0,
               MPI_COMM_WORLD);

    if(rank==0)
    {
        promedio = suma_total/(N*num_procs);

        printf("\n");
        printf("===================================\n");
        printf("Suma Total = %.2f\n",suma_total);
        printf("Promedio = %.2f\n",promedio);
        printf("===================================\n\n");
    }

    MPI_Bcast(&promedio,
              1,
              MPI_DOUBLE,
              0,
              MPI_COMM_WORLD);

    printf("Proceso %d recibio el promedio %.2f\n",
            rank,
            promedio);

    MPI_Finalize();

    return 0;
}
