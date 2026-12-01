#include <stdio.h>

int main(int argc, char *argv[]){
	if (argc <= 1 ){
		printf("should have more parameter");
		return (0);
	}
//	printf("%s\n",argv[1]);
	FILE *fptr;
	fptr = fopen(argv[1],"r");
	if (fptr == NULL){
		printf("Failed to open file %s",argv[1]);
		return(0);
	}

	int c;
	int floor = 0;
	int i = 1;
	for (; (c = fgetc(fptr)) != EOF ; i++){
		switch(c){
			case '(':
				floor++;
			break;
			case ')':
				floor--;
			break;
		}
		/*if (floor < 0){
			break;
		}*/

	}
	printf("floor: %d\n",floor);
	return(0);
}
