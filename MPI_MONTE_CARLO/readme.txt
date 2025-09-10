To build the project using mpicc,
run the command 'bash build.sh'.

Then run the program with this command, 'bash run.sh' on the Centarus cluster.

This will run a Monte Carlo estimation of pi with 1,000,000,000 "dart tosses".
You can change the number of tosses by editing 'run.sh' and changing the number
in the line 'srun --mpi=pmix mpi_mc 1000000000' to what ever integer yourheart
desires.

When testing this, I got an estimation of <> for pi.