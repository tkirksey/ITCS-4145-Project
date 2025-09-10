#! /bin/bash
#SBATCH --job-name="MPI_Monte_Carlo"
#SBATCH --partition=Centaurus
#SBATCH --nodes=4
#SBATCH --ntasks-per-node=4
#SBATCH --time=00:01:00
module load openmpi
srun --mpi=pmix mpi_mc 1000000000