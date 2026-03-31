//-------------------------------------------------------------------
//	File:		SolveHanoi.cpp
//	Author:		Edan Choi
//	Date:		2014.11.26.
//	Contact:	http://sdev.tistory.com
//	Update:
//
//-------------------------------------------------------------------
#include "SolveHanoi.h"
#include "PQueue.h"

#define	HASHSIZE	31

class HanoiNode : public PQueue::Node
{
public:
	HanoiNode(char *cdisks, int cvalue) : value(cvalue), visited(false)
	{
		disks = new char[numDisks];
		memcpy(disks, cdisks, numDisks*sizeof(char));
		est = 0;
		if( method == 0 )
		{
			for( int i = 0 ; i < numDisks ; i++ ) est += disks[i] != 1;
		}
		else if( method == 1 )
		{
			int i;
			int k = 0;
			est = 0;
			for( i = numDisks-1 ; disks[i] == 1 && i >= 0 ; i-- ) ;
			for( ; i >= 0 ; i-- ) est+=2, k |= 1<<disks[i];
			for( i = 0 ; i < numPegs ; i++ )
			{
				if( i != 1 && (k & (1<<i)) ) est--;
			}
		}
	}

	virtual ~HanoiNode()
	{
		if( disks ) delete[] disks;
	}

	virtual bool Compare(const Node *node)
	{
		const HanoiNode *cnode = (const HanoiNode *)node;
		return( value+est <= cnode->value+cnode->est );
	}

	static void SetHanoi(int np, int nd, int m)
	{
		numPegs = np;
		numDisks = nd;
		method = m;
	}

public:
	static int numPegs, numDisks, method;
	char *disks;
	int value, est;
	HanoiNode *from;
	int cmd[2];
	bool visited;
	HanoiNode *next;
};

int HanoiNode::numPegs = 3;
int HanoiNode::numDisks = 5;
int HanoiNode::method = 0;

unsigned int GetHash(char *disks)
{
	unsigned int h = 0xc7423d43;
	for( int i = 0 ; i < HanoiNode::numDisks ; i++ )
	{
		h |= disks[i];
		h = h<<11 | h>>21;
	}
	h %= HASHSIZE;
	return h;
}

void AddHash(HanoiNode *hash[], HanoiNode *node)
{
	unsigned int h = GetHash(node->disks);
	node->next = hash[h];
	hash[h] = node;
}

HanoiNode *FindHash(HanoiNode *hash[], char *disks)
{
	unsigned int h = GetHash(disks);
	for( HanoiNode *tmp = hash[h] ; tmp ; tmp = tmp->next )
	{
		if( memcmp(tmp->disks, disks, HanoiNode::numDisks*sizeof(char)) == 0 ) return tmp;
	}
	return (HanoiNode *)0;
}

void SolveHanoi(void *args)
{
	HanoiParams *param = (HanoiParams *)args;
	param->numNodes = 0;
	param->numResult = 0;

	PQueue queue;
	HanoiNode *hash[HASHSIZE];

	HanoiNode::SetHanoi(param->numPegs, param->numDisks, param->method);

	memset(hash, 0, sizeof(hash));

	char *disks = new char[param->numDisks];
	memset(disks, 0, param->numDisks*sizeof(char));

	HanoiNode *node = new HanoiNode(disks, 0);
	param->numNodes++;
	queue.Add(node);
	AddHash(hash, node);
	node->from = (HanoiNode *)0;

	while( queue.IsEmpty() == false )
	{
		node = (HanoiNode *)queue.GetTop();
		node->visited = true;

		if( node->est == 0 ) break;

		for( int i = 0 ; i < param->numPegs ; i++ )
		{
			int c;
			for( c = 0 ; node->disks[c] != i && c < param->numDisks ; c++ ) ;
			if( c == param->numDisks ) continue;

			for( int j = 0 ; j < param->numPegs ; j++ )
			{
				if( i == j ) continue;

				int d;
				for( d = 0 ; node->disks[d] != j && d < c ; d++ ) ;
				if( d < c ) continue;

				memcpy(disks, node->disks, param->numDisks*sizeof(char));
				disks[c] = j;
				HanoiNode *t = FindHash(hash, disks);
				if( !t )
				{
					t = new HanoiNode(disks, node->value+1);
					param->numNodes++;
					queue.Add(t);
					AddHash(hash, t);
					t->cmd[0] = i;
					t->cmd[1] = j;
					t->from = node;
				}
				else if( t->visited == false && node->value + 1 < t->value )
				{
					t->value = node->value+1;
					queue.Add(t);
					t->cmd[0] = i;
					t->cmd[1] = j;
					t->from = node;
				}
			}
		}
	}

	int resultNum = 0;
	param->result = new int[node->value*2];
	for( HanoiNode *t = node ; t->from ; t = t->from, resultNum++ )
	{
		param->result[resultNum*2+0] = t->cmd[0];
		param->result[resultNum*2+1] = t->cmd[1];
	}
	param->numResult = resultNum;

	delete[] disks;

	for( int i = 0 ; i < HASHSIZE ; i++ )
	{
		while( hash[i] )
		{
			HanoiNode *t = hash[i];
			hash[i] = t->next;
			delete t;
		}
	}
}
