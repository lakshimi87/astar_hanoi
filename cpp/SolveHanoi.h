//-------------------------------------------------------------------
//	File:		SolveHanoi.h
//	Author:		Edan Choi
//	Date:		2014.11.26.
//	Contact:	http://sdev.tistory.com
//	Update:
//
//-------------------------------------------------------------------
#pragma once

#ifndef _SOLVEHANOI_H_
#define	_SOLVEHANOI_H_

struct HanoiParams
{
	int numPegs;
	int numDisks;
	int method;
	int numResult;
	int *result;
	int numNodes;
};

extern "C" void SolveHanoi(void *param);

#endif
