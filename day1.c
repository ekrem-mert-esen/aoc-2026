#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>



int main(){
	FILE* fp = fopen("inputs/day1.txt", "r");
	char line[100];
	char **lines = NULL;
	int lineno = 0;
	if (fp == NULL) {
		printf("File I/O error.");
		return 1;
	}

	for (char c = getc(fp); c != EOF; c = getc(fp)){
		if (c=='\n'){
			lineno++;
		}
	}
	lines = (char**)realloc(lines, sizeof(char**)*(lineno));
	rewind(fp);
	lineno = 0;


	while (fgets(line,sizeof(line),fp)){
		line[strlen(line)-1] = '\0';
		lines[lineno] = (char*)calloc(100,sizeof(char));
		strcpy(lines[lineno],line);
		lineno++;
	}

	for (int i = 0; i < (lineno - 1); ++i){
		for (int j = 0; j < (lineno - i - 1); ++j) {
			if (strcmp(lines[j],lines[j+1]) > 0) {
				strcpy(line,lines[j]);
				strcpy(lines[j],lines[j+1]);
				strcpy(lines[j+1],line);
			}
		}
	}

	int things[1000] = {
		0
	};
	for (int i = 0; i < lineno; ++i){
		 char* t = lines[i];
		 if (t[0] == '\0') continue; // skip blank lines
		 char* endptr;
		 int j = strtol(t, &endptr, 10);
		 things[j]++;
	}

	int max1 = 0, max2 = 0, max3 = 0;
	int min1 = 1000, min2 = 1000, min3 = 1000;
	int thing1 = 0, thing2 = 0, thing3 = 0;
	int minthing1 = 0, minthing2 = 0, minthing3 = 0;
	for (int i = 0; i < 1000 ; i++ ){
		if (things[i] > max1){
			max3 = max2; thing3 = thing2;
			max2 = max1; thing2 = thing1;
			max1 = things[i]; thing1 = i;
		} else if (things[i] > max2){
			max3 = max2; thing3 = thing2;
			max2 = things[i]; thing2 = i;
		} else if (things[i] > max3){
			max3 = things[i]; thing3 = i;
		}

		if (things[i] < min1 && things[i] != 0){
			min3 = min2; minthing3 = minthing2;
			min2 = min1; minthing2 = minthing1;
			min1 = things[i]; minthing1 = i;
		} else if (things[i] < min2 && things[i] != 0){
			min3 = min2; minthing3 = minthing2;
			min2 = things[i]; minthing2 = i;
		} else if (things[i] < min3 && things[i] != 0){
			min3 = things[i]; minthing3 = i;
		}



	}

	printf("1 - %d = %d,\n2 - %d = %d,\n3 - %d = %d\n ",max1,thing1,max2,thing2,max3,thing3);
	printf("\n1 - %d = %d,\n2 - %d = %d,\n3 - %d = %d\n ",min1,minthing1,min2,minthing2,min3,minthing3);
	printf("part1 = %d\n", thing1*thing2*thing3);
	printf("part2 = %d\n", minthing1*minthing2*minthing3);




	return 0;
}
