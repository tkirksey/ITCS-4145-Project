/*

    Monte Carlo Pi Estimate Formula:

    pi = 4 * (number in circle / number in square)


*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#include <mpi.h>

unsigned long int ulround(double d){

    return (unsigned long int)(0.5 + d);

}

int main(int argc, char* argv[]){

    if(argc != 2){
        printf("Usage: mpi_mc <number of tosses>");
        exit(EXIT_FAILURE);
    }

    srand(time(NULL));

    double pi_estimate = 0;
    int rank = 0, size = 0;
    unsigned long int total_throws = 0, total_in_circle = 0;
    unsigned long int my_first_i = 0, my_last_i = 0, my_in_circle = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(rank == 0){

        total_throws = strtoul(argv[1], NULL, 0);

        for(int i = 1; i < size; i++){
            MPI_Send(&total_throws, 1, MPI_UNSIGNED_LONG, i, 0, MPI_COMM_WORLD);
        }

    } else {
        MPI_Recv(&total_throws, 1, MPI_UNSIGNED_LONG, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    my_first_i = ulround(rank * (total_throws / (double) size));
    my_last_i = ulround((rank + 1) * (total_throws / (double) size)) - 1;

    for(int i = my_first_i; i <= my_last_i; i++){

        double x = ((2.0 * rand()) / RAND_MAX) - 1.0;
        double y = ((2.0 * rand()) / RAND_MAX) - 1.0;

        double distance = (x*x) + (y*y);

        if(distance <= 1){
            my_in_circle += 1;
        }

    }

    MPI_Reduce(&my_in_circle, &total_in_circle, 1, MPI_UNSIGNED_LONG, MPI_SUM, 0, MPI_COMM_WORLD);

    if(rank == 0){

        pi_estimate = 4.0 * (total_in_circle / (double) total_throws);
        printf("With %lu throws, pi was estimated to be %lf.\n", total_throws, pi_estimate);

    }

    MPI_Finalize();

    return 0;
}