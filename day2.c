#include <stdio.h>
#include <malloc.h>
#include <string.h>


int main(){
	FILE* fp = fopen("inputs/day2.txt", "r");
	if (fp == NULL) {
		fprintf(stderr,"File I/O error.");
		
		return 1;
	}
	fseek (fp,0,SEEK_END);
	long fsize = ftell(fp);
	char input[fsize];
	rewind(fp);
	fgets(input, sizeof input, fp);

	static const char step[]['y'+1] = {
	    ['r'] = {['r']=6, ['o']=1, ['y']=2, ['g']=3, ['b']=4, ['v']=5},
	    ['o'] = {['r']=5, ['o']=6, ['y']=1, ['g']=2, ['b']=3, ['v']=4},
	    ['y'] = {['r']=4, ['o']=5, ['y']=6, ['g']=1, ['b']=2, ['v']=3},
	    ['g'] = {['r']=3, ['o']=4, ['y']=5, ['g']=6, ['b']=1, ['v']=2},
	    ['b'] = {['r']=2, ['o']=3, ['y']=4, ['g']=5, ['b']=6, ['v']=1},
	    ['v'] = {['r']=1, ['o']=2, ['y']=3, ['g']=4, ['b']=5, ['v']=6}
	};

	int result1 = 0;
	char pos = 'r';
	for ( int i  = 0; i < fsize; ++i) {
		char target = input[i];
		result1 += step[pos][target];
		pos = target;
	}

	printf("%d\n",result1);

	int result2 = (fsize-1)*6 - 5;
	printf("%d\n",result2);







	


	
	return 0;
}
