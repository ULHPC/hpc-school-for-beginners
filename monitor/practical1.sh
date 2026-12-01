#!/bin/bash -l
#SBATCH -J practical1
#SBATCH -c 6
#SBATCH --time=0-00:05:00
#SBATCH -p batch
#SBATCH --reservation=school-batch

# The program itself only uses 1 core and ~5 gigs, but we request 6.
# Submit from the directory that contains the practical1 binary:
#   sbatch practical1.sh
./practical1
