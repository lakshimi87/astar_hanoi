//-------------------------------------------------------------------
//	File:		main.cpp
//	Description:	Cross-platform CLI for A* Hanoi solver
//-------------------------------------------------------------------
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "SolveHanoi.h"

int main(int argc, char *argv[])
{
	if( argc < 3 )
	{
		printf("Usage: hanoi_cli <numPegs> <numDisks> [method]\n");
		printf("  numPegs:  number of pegs (3+)\n");
		printf("  numDisks: number of disks (1+)\n");
		printf("  method:   0 = Simple heuristic (default)\n");
		printf("            1 = Complex heuristic\n");
		return 1;
	}

	HanoiParams param;
	memset(&param, 0, sizeof(param));
	param.numPegs = atoi(argv[1]);
	param.numDisks = atoi(argv[2]);
	param.method = (argc >= 4) ? atoi(argv[3]) : 0;

	if( param.numPegs < 3 || param.numDisks < 1 )
	{
		printf("Error: numPegs >= 3, numDisks >= 1\n");
		return 1;
	}

	printf("Solving Tower of Hanoi: %d disks, %d pegs, method=%s\n",
		param.numDisks, param.numPegs,
		param.method == 0 ? "simple" : "complex");

	SolveHanoi(&param);

	printf("Solution found: %d moves, %d nodes explored\n",
		param.numResult, param.numNodes);

	// Result is stored in reverse order (goal->start), print forward
	for( int i = param.numResult - 1 ; i >= 0 ; i-- )
	{
		printf("Step %d: Peg %d -> Peg %d\n",
			param.numResult - i,
			param.result[i*2],
			param.result[i*2+1]);
	}

	if( param.result ) delete[] param.result;

	return 0;
}
