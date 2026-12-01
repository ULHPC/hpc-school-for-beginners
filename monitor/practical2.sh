#!/bin/bash -l
#SBATCH -J practical2
#SBATCH -c 6
#SBATCH --time=0-00:05:00
#SBATCH -p batch
#SBATCH --reservation=school-batch

# The program itself only uses 4 cores and ~1 gig, but we request 6.
# Submit from the directory that contains the practical2 binary:
#   sbatch practical2.sh
./practical2
